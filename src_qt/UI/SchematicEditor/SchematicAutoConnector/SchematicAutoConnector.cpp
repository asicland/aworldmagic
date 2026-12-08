#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include <UI/SchematicEditor/SchematicAutoConnector/SchematicAutoConnector.h>

#include <UI/SchematicEditor/SchematicComponentBlockItem.h>
#include <UI/SchematicEditor/SchematicEditorScene.h>
#include <UI/SchematicEditor/SchematicPortItem.h>
#include <UI/SchematicEditor/SchematicTopIoBlockItem.h>



namespace AL_UI
{
    namespace
    {
        constexpr int ConnectionStateRole = Qt::UserRole + 1;
        constexpr int InterfacePathRole = Qt::UserRole + 2;
    }

    SchematicAutoConnector::SchematicAutoConnector(SchematicEditorScene* scene, const SchematicAutoConnectorContext& context, QWidget* parent)
        : QDialog(parent)
        , scene_(scene)
        , context_(context)
        , workingIndicator_(nullptr)
        , autoConnectThread_(nullptr)
        , autoConnectWorker_(nullptr)
        , autoConnectRunning_(false)
        , buttonBox_(nullptr)
        , left_()
        , right_()
        , connectionTable_(nullptr)
        , connectButton_(nullptr)
        , autoConnectButton_(nullptr)
        , applyButton_(nullptr)
        , statusLabel_(nullptr)
        , connections_()
        , validator_()
    {
        setWindowTitle(QStringLiteral("Auto Connector"));

        resize(1100, 760);

        buildUi();
        initializeFromContext();
        updateButtonStates();
    }

    SchematicAutoConnector::~SchematicAutoConnector()
    {
        if (autoConnectThread_ != nullptr)
        {
            autoConnectThread_->quit();
            autoConnectThread_->wait();

            autoConnectThread_ = nullptr;
            autoConnectWorker_ = nullptr;
        }
    }

    void SchematicAutoConnector::buildUi()
    {
        QVBoxLayout* root = new QVBoxLayout(this);

        QHBoxLayout* targetLayout = new QHBoxLayout();

        targetLayout->addWidget(createTargetSelector(QStringLiteral("Instance A"), left_), 1);
        targetLayout->addWidget(createTargetSelector(QStringLiteral("Instance B"), right_), 1);

        root->addLayout(targetLayout);

        QHBoxLayout* interfaceLayout = new QHBoxLayout();
        interfaceLayout->addWidget(createInterfaceTable(QStringLiteral("I/O List"), left_.interfaceTable), 1);
        interfaceLayout->addWidget(createInterfaceTable(QStringLiteral("I/O List"), right_.interfaceTable), 1);

        root->addLayout(interfaceLayout, 1);

        QGroupBox* connectionGroup = new QGroupBox(QStringLiteral("Connected I/O List"), this);

        QVBoxLayout* connectionLayout = new QVBoxLayout(connectionGroup);

        connectionTable_ = new QTableWidget(connectionGroup);

        workingIndicator_ = new SchematicAutoConnectorWorkingIndicator(connectionTable_->viewport());
        workingIndicator_->hide();

        connectionTable_->setColumnCount(4);
        connectionTable_->setHorizontalHeaderLabels(
            {
                QStringLiteral(""),
                QStringLiteral("Instance 1"),
                QStringLiteral("Instance 2"),
                QStringLiteral("Status")
            });

        connectionTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
        connectionTable_->setSelectionMode(QAbstractItemView::ExtendedSelection);
        connectionTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
        
        connectionTable_->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
        connectionTable_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
        connectionTable_->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
        connectionTable_->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);

        connectionLayout->addWidget(connectionTable_);

        root->addWidget(connectionGroup, 1);

        QHBoxLayout* commandLayout = new QHBoxLayout();

        connectButton_ = new QPushButton(QStringLiteral("Connect"), this);
        autoConnectButton_ = new QPushButton(QStringLiteral("Auto Connect"), this);

        commandLayout->addWidget(connectButton_);
        commandLayout->addWidget(autoConnectButton_);
        commandLayout->addWidget(statusLabel_, 1);

        statusLabel_ = new QLabel(QStringLiteral(""), this);

        commandLayout->addWidget(autoConnectButton_);
        commandLayout->addWidget(statusLabel_, 1);

        root->addLayout(commandLayout);

        buttonBar_ = new QWidget(this);

        QHBoxLayout* buttonLayout = new QHBoxLayout(buttonBar_);
        buttonLayout->setContentsMargins(0, 0, 0, 0);

        okButton_ = new QPushButton(QStringLiteral("Ok"), buttonBar_);
        applyButton_ = new QPushButton(QStringLiteral("Apply"), buttonBar_);

        QPushButton* cancelButton = new QPushButton(QStringLiteral("Cancel"), buttonBar_);
        
        buttonLayout->addStretch();
        buttonLayout->addWidget(applyButton_);
        buttonLayout->addWidget(okButton_);
        buttonLayout->addWidget(cancelButton);

        root->addWidget(buttonBar_);

        connect(
            left_.typeCombo,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            &SchematicAutoConnector::onLeftTypeChanged);

        connect(
            right_.typeCombo,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            &SchematicAutoConnector::onRightTypeChanged);

        connect(
            left_.targetCombo,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            &SchematicAutoConnector::onLeftTargetChanged);

        connect(
            right_.targetCombo,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            &SchematicAutoConnector::onRightTargetChanged);

        connect(
            connectionTable_,
            &QTableWidget::itemChanged,
            this,
            [this](QTableWidgetItem* item)
            {
                if (item == nullptr)
                {
                    return;
                }

                if (item->column() != 0)
                {
                    return;
                }

                const int row = item->row();

                if (row < 0 || row >= connections_.size())
                {
                    return;
                }

                ConnectionCandidate& candidate = connections_[row];

                if (candidate.state != ConnectionState::Candidate)
                {
                    return;
                }

                if (!candidate.valid)
                {
                    return;
                }

                candidate.selected = item->checkState() == Qt::Checked;

                updateStatusLabel();
                updateButtonStates();
            });

        connect(
            connectButton_,
            &QPushButton::clicked,
            this,
            &SchematicAutoConnector::onConnectClicked);

        connect(
            autoConnectButton_,
            &QPushButton::clicked,
            this,
            &SchematicAutoConnector::onAutoConnectClicked);

        connect(
            applyButton_,
            &QPushButton::clicked,
            this,
            &SchematicAutoConnector::onApplyClicked);

        connect(
            okButton_,
            &QPushButton::clicked,
            this,
            &SchematicAutoConnector::onOkClicked);

        connect(
            cancelButton,
            &QPushButton::clicked,
            this,
            &SchematicAutoConnector::reject);
    }

    QWidget* SchematicAutoConnector::createTargetSelector(const QString& title, SideWidgets& side)
    {
        QGroupBox* group = new QGroupBox(title, this);

        QVBoxLayout* layout = new QVBoxLayout(group);
        layout->addWidget(new QLabel(QStringLiteral("Type:"), group));

        side.typeCombo = new QComboBox(group);
        side.typeCombo->addItem(QStringLiteral("IP"), static_cast<int>(TargetType::ComponentBlock));
        side.typeCombo->addItem(QStringLiteral("Top I/O"), static_cast<int>(TargetType::TopIo));

        layout->addWidget(side.typeCombo);
        layout->addWidget(new QLabel(QStringLiteral("Target:"), group));

        side.targetCombo = new QComboBox(group);

        layout->addWidget(side.targetCombo);

        return group;
    }

    QWidget* SchematicAutoConnector::createInterfaceTable(const QString& title, QTableWidget*& table)
    {
        QGroupBox* group = new QGroupBox(title, this);

        QVBoxLayout* layout = new QVBoxLayout(group);

        table = new QTableWidget(group);
        table->setColumnCount(4);
        table->setHorizontalHeaderLabels(
            {
                QStringLiteral("Name"),
                QStringLiteral("Role"),
                QStringLiteral("Mode"),
                QStringLiteral("Direction")
            });

        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setSelectionMode(QAbstractItemView::SingleSelection);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);

        table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
        table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
        table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
        table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);

        layout->addWidget(table);

        return group;
    }

    void SchematicAutoConnector::initializeFromContext()
    {
        if (context_.firstTarget.isValid())
        {
            setTargetFromSelection(left_, context_.firstTarget);
        }
        else
        {
            populateTargetCombo(left_);
        }

        if (context_.secondTarget.isValid())
        {
            setTargetFromSelection(right_, context_.secondTarget);
        }
        else
        {
            populateTargetCombo(right_);
        }

        populateInterfaceCandidates(left_);
        populateInterfaceCandidates(right_);

        loadExistingConnections();

        rebuildConnectionTable();

        updateButtonStates();
    }

    void SchematicAutoConnector::loadExistingConnections()
    {
        connections_.clear();

        if (scene_ == nullptr)
        {
            return;
        }

        const TargetInfo leftTarget = currentTarget(left_);
        const TargetInfo rightTarget = currentTarget(right_);

        if (!leftTarget.isValid() || !rightTarget.isValid())
        {
            return;
        }

        const QList<SchematicConnectionRecord> records = scene_->autoConnectorConnectionRecords();

        for (const SchematicConnectionRecord& record : records)
        {
            const bool leftToRight =
                endpointBelongsToTarget(record.sourceEndpoint, leftTarget) &&
                endpointBelongsToTarget(record.targetEndpoint, rightTarget);

            const bool rightToLeft =
                endpointBelongsToTarget(record.sourceEndpoint, rightTarget) &&
                endpointBelongsToTarget(record.targetEndpoint, leftTarget);

            if (!leftToRight && !rightToLeft)
            {
                continue;
            }

            ConnectionCandidate candidate;
            candidate.state = ConnectionState::Connected;
            candidate.connectionId = record.connectionId.trimmed();
            candidate.valid = true;
            candidate.selected = false;

            if (leftToRight)
            {
                candidate.left.displayName = record.sourceEndpoint.portId();
                candidate.right.displayName = record.targetEndpoint.portId();
                
                candidate.left.interfaceName = record.sourceEndpoint.portId();
                candidate.right.interfaceName = record.targetEndpoint.portId();
                
                candidate.left.interfacePath = record.sourceInterfacePath;
                candidate.right.interfacePath = record.targetInterfacePath;
                
                candidate.left.endpoint = record.sourceEndpoint;
                candidate.right.endpoint = record.targetEndpoint;

                candidate.left.endpointRef =
                    SchematicSelectionTargetRef::fromPort(
                        record.sourceEndpoint.ownerBlockId(),
                        record.sourceEndpoint.portId(),
                        record.sourceInterfacePath);

                candidate.right.endpointRef =
                    SchematicSelectionTargetRef::fromPort(
                        record.targetEndpoint.ownerBlockId(),
                        record.targetEndpoint.portId(),
                        record.targetInterfacePath);
            }
            else
            {
                candidate.left.displayName = record.targetEndpoint.portId();
                candidate.right.displayName = record.sourceEndpoint.portId();

                candidate.left.interfaceName = record.targetEndpoint.portId();
                candidate.right.interfaceName = record.sourceEndpoint.portId();

                candidate.left.interfacePath = record.targetInterfacePath;
                candidate.right.interfacePath = record.sourceInterfacePath;

                candidate.left.endpoint = record.targetEndpoint;
                candidate.right.endpoint = record.sourceEndpoint;

                candidate.left.endpointRef =
                    SchematicSelectionTargetRef::fromPort(
                        record.targetEndpoint.ownerBlockId(),
                        record.targetEndpoint.portId(),
                        record.targetInterfacePath);

                candidate.right.endpointRef =
                    SchematicSelectionTargetRef::fromPort(
                        record.sourceEndpoint.ownerBlockId(),
                        record.sourceEndpoint.portId(),
                        record.sourceInterfacePath);
            }

            if (!candidate.left.endpointRef.isValid() || !candidate.right.endpointRef.isValid())
            {
                //qWarning()
                //    << "[SCHEMATIC_AUTOCONNECTOR]"
                //    << "existingConnectionEndpointRefInvalid"
                //    << "connectionId="
                //    << record.connectionId;

                emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_AutoConnector, ELogType::Warning, QStringLiteral("Connection (%1) endpoint Referenece is not valid.").arg(record.connectionId));

                continue;
            }

            candidate.validationReason = QStringLiteral("Already connected.");

            connections_.append(candidate);
        }
    }

    void SchematicAutoConnector::populateTargetCombo(SideWidgets& side)
    {
        if (scene_ == nullptr)
        {
            return;
        }

        const TargetType type = targetTypeFromCombo(side.typeCombo);

        const QSignalBlocker blocker(side.targetCombo);

        side.targetCombo->clear();
        side.targetCombo->addItem(QStringLiteral("Select..."));

        const QList<TargetInfo> targets = availableTargets(type);

        for (const TargetInfo& target : targets)
        {
            side.targetCombo->addItem(target.displayName, target.id);
        }
    }

    SchematicAutoConnector::TargetType SchematicAutoConnector::targetTypeFromCombo(const QComboBox* combo) const
    {
        if (combo != nullptr && combo->currentData().toInt() == static_cast<int>(TargetType::TopIo))
        {
            return TargetType::TopIo;
        }

        return TargetType::ComponentBlock;
    }


    SchematicAutoConnector::TargetInfo SchematicAutoConnector::currentTarget(const SideWidgets& side) const
    {
        TargetInfo result;

        if (side.typeCombo == nullptr || side.targetCombo == nullptr)
        {
            return result;
        }

        const QString id = side.targetCombo->currentData().toString().trimmed();

        if (id.isEmpty())
        {
            return result;
        }

        result.type = targetTypeFromCombo(side.typeCombo);
        result.id = id;
        result.displayName = side.targetCombo->currentText();

        if (result.type == TargetType::TopIo)
        {
            result.targetRef = SchematicSelectionTargetRef::fromTopIoBlock(id);
        }
        else
        {
            result.targetRef = SchematicSelectionTargetRef::fromComponentBlock(id);
        }

        return result;
    }

    QList<SchematicAutoConnector::TargetInfo> SchematicAutoConnector::availableTargets(TargetType type) const
    {
        QList<TargetInfo> result;

        if (scene_ == nullptr)
        {
            return result;
        }

        if (type == TargetType::TopIo)
        {
            SchematicTopIoBlockItem* topIo = scene_->topIoBlockItem();

            if (topIo == nullptr)
            {
                return result;
            }

            const QString topIoIdentity = topIo->topIoIdentity().trimmed();

            if (topIoIdentity.isEmpty())
            {
                return result;
            }

            TargetInfo target;
            target.type = TargetType::TopIo;
            target.id = topIoIdentity;
            target.displayName = QStringLiteral("Top I/O");
            target.targetRef = SchematicSelectionTargetRef::fromTopIoBlock(topIoIdentity);

            if (target.isValid())
            {
                result.append(target);
            }

            return result;
        }

        const QList<QGraphicsItem*> sceneItems = scene_->items();

        QSet<QString> seen;

        for (QGraphicsItem* item : sceneItems)
        {
            SchematicComponentBlockItem* block = dynamic_cast<SchematicComponentBlockItem*>(item);

            if (block == nullptr)
            {
                continue;
            }

            if (dynamic_cast<SchematicTopIoBlockItem*>(block) != nullptr)
            {
                continue;
            }

            const QString id = block->componentInstanceId().trimmed();

            if (id.isEmpty() || seen.contains(id))
            {
                continue;
            }

            seen.insert(id);

            TargetInfo target;
            target.type = TargetType::ComponentBlock;
            target.id = id;
            target.displayName = block->title().trimmed().isEmpty() ? id : block->title();
            target.targetRef = SchematicSelectionTargetRef::fromComponentBlock(id);

            if (target.isValid())
            {
                result.append(target);
            }
        }

        return result;
    }

    QList<SchematicAutoConnector::InterfaceCandidate> SchematicAutoConnector::interfaceCandidatesForTarget(const TargetInfo& target) const
    {
        if (!target.isValid())
        {
            return {};
        }

        if (target.type == TargetType::TopIo)
        {
            return interfaceCandidatesForTopIo(target);
        }

        return interfaceCandidatesForComponent(target);
    }

    QList<SchematicAutoConnector::InterfaceCandidate> SchematicAutoConnector::interfaceCandidatesForComponent(const TargetInfo& target) const
    {
        QList<InterfaceCandidate> result;

        if (scene_ == nullptr || !target.isValid())
        {
            return result;
        }

        SchematicComponentBlockItem* block = scene_->componentBlockForAutoConnector(target.id);

        if (block == nullptr)
        {
            return result;
        }

        const QList<SchematicPortItem*> ports = block->portItems();

        for (SchematicPortItem* port : ports)
        {
            if (port == nullptr)
            {
                continue;
            }

            const QString interfacePath = port->interfacePath().trimmed();

            if (interfacePath.isEmpty())
            {
                continue;
            }

            if (!interfacePath.contains(QStringLiteral("/busInterface/")))
            {
                continue;
            }

            InterfaceCandidate candidate = candidateFromPort(port, target);

            if (candidate.isValid())
            {
                result.append(candidate);
            }
        }

        return result;
    }

    QList<SchematicAutoConnector::InterfaceCandidate> SchematicAutoConnector::interfaceCandidatesForTopIo(const TargetInfo& target) const
    {
        QList<InterfaceCandidate> result;

        if (scene_ == nullptr || !target.isValid())
        {
            return result;
        }

        SchematicTopIoBlockItem* topIo = scene_->topIoBlockItem();

        if (topIo == nullptr)
        {
            return result;
        }

        const QString topIoIdentity = topIo->topIoIdentity().trimmed();

        if (topIoIdentity.isEmpty() || target.id.trimmed() != topIoIdentity)
        {
            return result;
        }

        const QList<SchematicInterfaceDescriptor> descriptors = scene_->autoConnectorTopIoInterfaces();

        const QList<SchematicPortItem*> ports = topIo->portItems();

        for (const SchematicInterfaceDescriptor& descriptor : descriptors)
        {
            const QString interfaceName = descriptor.interfaceName.trimmed();

            if (interfaceName.isEmpty())
            {
                continue;
            }

            SchematicPortItem* matchedPort = nullptr;

            for (SchematicPortItem* port : ports)
            {
                if (port == nullptr)
                {
                    continue;
                }

                if (port->connectorId().trimmed() != interfaceName)
                {
                    continue;
                }

                if (!port->interfacePath().trimmed().startsWith(QStringLiteral("top-io/")))
                {
                    continue;
                }

                matchedPort = port;

                break;
            }

            if (matchedPort == nullptr)
            {
                continue;
            }

            InterfaceCandidate candidate;
            candidate.displayName = interfaceName;
            candidate.interfaceName = interfaceName;
            candidate.interfaceRole = descriptor.interfaceRole;
            candidate.interfaceMode = descriptor.interfaceMode;
            candidate.busDefVLNV = descriptor.busDefVLNV;
            candidate.interfacePath = matchedPort->interfacePath();
            candidate.endpoint = matchedPort->endpointIdentity();

            candidate.endpointRef =
                SchematicSelectionTargetRef::fromPort(
                    matchedPort->componentInstanceId(),
                    matchedPort->connectorId(),
                    matchedPort->interfacePath());

            if (!candidate.endpoint.isComplete())
            {
                continue;
            }

            if (!candidate.endpointRef.isValid())
            {
                continue;
            }

            if (!candidate.busDefVLNV.isValid())
            {
                continue;
            }

            result.append(candidate);
        }

        return result;
    }

    SchematicAutoConnector::InterfaceCandidate SchematicAutoConnector::candidateFromPort(SchematicPortItem* port, const TargetInfo& owner) const
    {
        InterfaceCandidate candidate;

        if (port == nullptr || !owner.isValid())
        {
            return candidate;
        }

        const QString connectorId = port->connectorId().trimmed();
        const QString interfacePath = port->interfacePath().trimmed();

        if (connectorId.isEmpty() || interfacePath.isEmpty())
        {
            return candidate;
        }

        candidate.displayName = connectorId;
        candidate.interfaceName = connectorId;
        candidate.interfacePath = interfacePath;
        candidate.endpoint = port->endpointIdentity();

        const QList<SchematicInterfaceDescriptor> descriptors = scene_->interfaceDescriptorsForAutoConnector(owner.id);

        for (const SchematicInterfaceDescriptor& descriptor : descriptors)
        {
            if (descriptor.interfacePath.trimmed() != interfacePath)
            {
                continue;
            }

            candidate.busDefVLNV = descriptor.busDefVLNV;
        
            break;
        }

        if (!candidate.busDefVLNV.isValid())
        {
            return InterfaceCandidate();
        }

        candidate.endpoint = port->endpointIdentity();

        candidate.endpointRef =
            SchematicSelectionTargetRef::fromPort(
                port->componentInstanceId(),
                port->connectorId(),
                port->interfacePath());

        if (!candidate.endpoint.isComplete())
        {
            return InterfaceCandidate();
        }

        if (!candidate.endpointRef.isValid())
        {
            return InterfaceCandidate();
        }

        switch (port->visualMode())
        {
        case SchematicPortItem::ModeMaster:
            candidate.interfaceMode = QStringLiteral("Master");
            break;

        case SchematicPortItem::ModeSlave:
            candidate.interfaceMode = QStringLiteral("Slave");
            break;

        case SchematicPortItem::ModeSystem:
            candidate.interfaceMode = QStringLiteral("System");
            break;

        default:
            candidate.interfaceMode.clear();
            break;
        }

        candidate.interfaceRole.clear();

        return candidate;
    }

    SchematicAutoConnector::InterfaceCandidate SchematicAutoConnector::interfaceCandidateFromTable(const SideWidgets& side) const
    {
        InterfaceCandidate result;

        if (side.interfaceTable == nullptr)
        {
            return result;
        }

        const int row = side.interfaceTable->currentRow();

        if (row < 0)
        {
            return result;
        }

        QTableWidgetItem* item = side.interfaceTable->item(row, 0);

        if (item == nullptr)
        {
            return result;
        }

        const QString interfacePath = item->data(InterfacePathRole).toString().trimmed();

        if (interfacePath.isEmpty())
        {
            return result;
        }

        const TargetInfo target = currentTarget(side);

        if (!target.isValid())
        {
            return result;
        }

        const QList<InterfaceCandidate> candidates = interfaceCandidatesForTarget(target);

        for (const InterfaceCandidate& candidate : candidates)
        {
            if (candidate.interfacePath.trimmed() == interfacePath)
            {
                return candidate;
            }
        }

        return result;
    }

    void SchematicAutoConnector::populateInterfaceCandidates(SideWidgets& side)
    {
        if (side.interfaceTable == nullptr)
        {
            return;
        }

        const TargetInfo target = currentTarget(side);
        const QList<InterfaceCandidate> candidates = interfaceCandidatesForTarget(target);
        const QSignalBlocker blocker( side.interfaceTable);

        side.interfaceTable->setRowCount(candidates.size());

        for (int row = 0; row < candidates.size(); ++row)
        {
            const InterfaceCandidate& candidate = candidates.at(row);

            QTableWidgetItem* nameItem = new QTableWidgetItem(candidate.displayName);
            nameItem->setData(InterfacePathRole, candidate.interfacePath);

            side.interfaceTable->setItem(row, 0, nameItem);
            //side.interfaceTable->setItem(row, 0, new QTableWidgetItem(candidate.displayName));
            side.interfaceTable->setItem(row, 1, new QTableWidgetItem(candidate.interfaceRole));
            side.interfaceTable->setItem(row, 2, new QTableWidgetItem(candidate.interfaceMode));

            QString direction;

            switch (candidate.endpoint.direction())
            {
            case SchematicEndpointIdentity::DirectionIn:
                direction = QStringLiteral("In");
                break;

            case SchematicEndpointIdentity::DirectionOut:
                direction = QStringLiteral("Out");
                break;

            case SchematicEndpointIdentity::DirectionInOut:
                direction = QStringLiteral("InOut");
                break;

            default:
                direction = QStringLiteral("Unknown");
                break;
            }
            side.interfaceTable->setItem(row, 3, new QTableWidgetItem(direction));
        }
    }

    bool SchematicAutoConnector::connectionAlreadyExists(const InterfaceCandidate& left, const InterfaceCandidate& right) const
    {
        for (const ConnectionCandidate& connection : connections_)
        {
            if (connection.state != ConnectionState::Connected)
            {
                continue;
            }

            const bool sameDirection =
                connection.left.endpoint.isSameEndpointAs(left.endpoint) &&
                connection.right.endpoint.isSameEndpointAs(right.endpoint);

            const bool reverseDirection =
                connection.left.endpoint.isSameEndpointAs(right.endpoint) &&
                connection.right.endpoint.isSameEndpointAs(left.endpoint);

            if (sameDirection || reverseDirection)
            {
                return true;
            }
        }

        return false;
    }
    
    bool SchematicAutoConnector::connectionCandidateAlreadyExists(const InterfaceCandidate& left, const InterfaceCandidate& right) const
    {
        for (const ConnectionCandidate& connection : connections_)
        {
            if (connection.state != ConnectionState::Candidate)
            {
                continue;
            }

            if (connection.left.endpoint.isSameEndpointAs(left.endpoint) &&
                connection.right.endpoint.isSameEndpointAs(right.endpoint))
            {
                return true;
            }

            if (connection.left.endpoint.isSameEndpointAs(right.endpoint) &&
                connection.right.endpoint.isSameEndpointAs(left.endpoint))
            {
                return true;
            }
        }

        return false;
    }

    SchematicAutoConnector::ConnectionCandidate SchematicAutoConnector::buildConnectionCandidate(
        const InterfaceCandidate& left,
        const InterfaceCandidate& right) const
    {
        ConnectionCandidate candidate;
        candidate.left = left;
        candidate.right = right;
        candidate.selected = false;

        SchematicConnectionPairValidator::ValidationContext context;
        context.endpointA = left.endpoint;
        context.endpointB = right.endpoint;
        context.busDefVLNVA = left.busDefVLNV;
        context.busDefVLNVB = right.busDefVLNV;

        const SchematicConnectionPairValidator::ValidationReason reason = validator_.validationReason(context);
        candidate.valid = reason == SchematicConnectionPairValidator::ReasonNone;
        candidate.validationReason = validator_.validationReasonText(reason);
        candidate.request = makeConnectionRequest(left, right, candidate.valid, candidate.validationReason);
        candidate.state = ConnectionState::Candidate;

        return candidate;
    }

    void SchematicAutoConnector::onConnectClicked()
    {
        const InterfaceCandidate left = interfaceCandidateFromTable(left_);
        const InterfaceCandidate right = interfaceCandidateFromTable(right_);

        if (!left.isValid() || !right.isValid())
        {
            return;
        }

        if (connectionAlreadyExists(left, right))
        {
            return;
        }

        if (connectionCandidateAlreadyExists(left, right))
        {
            return;
        }

        ConnectionCandidate candidate = buildConnectionCandidate(left, right);
        candidate.selected = candidate.valid;

        connections_.append(candidate);

        rebuildConnectionTable();
        updateButtonStates();
    }

    void SchematicAutoConnector::onAutoConnectClicked()
    {
        if (autoConnectRunning_)
        {
            return;
        }

        const TargetInfo leftTarget = currentTarget(left_);
        const TargetInfo rightTarget = currentTarget(right_);

        if (!leftTarget.isValid() || !rightTarget.isValid())
        {
            return;
        }

        setAutoConnectRunning(true);

        updateWorkingIndicatorPosition();

        workingIndicator_->start();

        QApplication::processEvents(QEventLoop::ExcludeUserInputEvents);

        const QList<InterfaceCandidate> leftCandidates = interfaceCandidatesForTarget(leftTarget);
        const QList<InterfaceCandidate> rightCandidates = interfaceCandidatesForTarget(rightTarget);

        if (leftCandidates.isEmpty() || rightCandidates.isEmpty())
        {
            workingIndicator_->stop();

            setAutoConnectRunning(false);

            updateButtonStates();

            return;
        }

        QSet<QString> connectedPairKeys;
        QSet<QString> candidatePairKeys;

        for (const ConnectionCandidate& connection : connections_)
        {
            const QString key = pairKey(connection.left.endpoint, connection.right.endpoint);

            if (connection.state == ConnectionState::Connected)
            {
                connectedPairKeys.insert(key);
            }
            else if (connection.state == ConnectionState::Candidate)
            {
                candidatePairKeys.insert(key);
            }
        }

        autoConnectThread_ = new QThread(this);

        autoConnectWorker_ =
            new SchematicAutoConnectorWorker(
                leftCandidates,
                rightCandidates,
                connectedPairKeys,
                candidatePairKeys);

        autoConnectWorker_->moveToThread(autoConnectThread_);

        connect(
            autoConnectThread_,
            &QThread::started,
            autoConnectWorker_,
            &SchematicAutoConnectorWorker::process);

        connect(
            autoConnectWorker_,
            &SchematicAutoConnectorWorker::finished,
            this,
            &SchematicAutoConnector::finishAutoConnectWorker,
            Qt::QueuedConnection);

        connect(
            autoConnectWorker_,
            &SchematicAutoConnectorWorker::finished,
            autoConnectWorker_,
            &QObject::deleteLater);

        connect(
            autoConnectThread_,
            &QThread::finished,
            autoConnectThread_,
            &QObject::deleteLater);

        connect(
            autoConnectThread_,
            &QThread::finished,
            this,
            [this]()
            {
                autoConnectThread_ = nullptr;
            });

        autoConnectThread_->start();
    }

    void SchematicAutoConnector::onApplyClicked()
    {
        const QVector<SchematicConnectionCreateRequest> requests = collectCandidateRequests();

        if (requests.isEmpty())
        {
            return;
        }

        emit connectionRequestsReady(requests);

        refreshAppliedConnectionStates();
    }

    void SchematicAutoConnector::onOkClicked()
    {
        const QVector<SchematicConnectionCreateRequest> requests = collectCandidateRequests();

        if (!requests.isEmpty())
        {
            emit connectionRequestsReady(requests);
        }

        accept();
    }

    void SchematicAutoConnector::resizeEvent(QResizeEvent* event)
    {
        QDialog::resizeEvent(event);

        updateWorkingIndicatorPosition();
    }

    void SchematicAutoConnector::rebuildConnectionTable()
    {
        if (connectionTable_ == nullptr)
        {
            return;
        }

        connectionTable_->blockSignals(true);
        connectionTable_->setUpdatesEnabled(false);
        connectionTable_->clearContents();
        connectionTable_->setRowCount(connections_.size());

        for (int row = 0; row < connections_.size(); ++row)
        {
            const ConnectionCandidate& connection = connections_.at(row);

            QTableWidgetItem* checkItem = new QTableWidgetItem();

            if (connection.state == ConnectionState::Candidate)
            {
                checkItem->setFlags(checkItem->flags() | Qt::ItemIsUserCheckable);

                checkItem->setCheckState(
                    connection.selected
                    ? Qt::Checked
                    : Qt::Unchecked);

                if (!connection.valid)
                {
                    checkItem->setFlags(checkItem->flags() & ~Qt::ItemIsEnabled);
                }
            }
            else
            {
                checkItem->setText(QStringLiteral("-"));
                checkItem->setTextAlignment(Qt::AlignCenter);
            }

            connectionTable_->setItem(row, 0, checkItem);

            QTableWidgetItem* leftItem = new QTableWidgetItem(connection.left.displayName);
            QTableWidgetItem* rightItem = new QTableWidgetItem(connection.right.displayName);

            QString statusText;

            switch (connection.state)
            {
            case ConnectionState::Connected:
                statusText = QStringLiteral("Connected");
                break;

            case ConnectionState::Candidate:
                statusText =
                    connection.valid
                    ? QStringLiteral("Valid")
                    : QStringLiteral("Invalid");
                break;

            case ConnectionState::WillBeDisconnected:
                statusText = QStringLiteral("Will be disconnected");
                break;
            }

            QTableWidgetItem* statusItem = new QTableWidgetItem(statusText);

            if (connection.state == ConnectionState::Candidate && !connection.valid)
            {
                const QString reason = connection.validationReason.trimmed();

                if (!reason.isEmpty())
                {
                    leftItem->setToolTip(reason);
                    rightItem->setToolTip(reason);
                    statusItem->setToolTip(reason);
                    checkItem->setToolTip(reason);
                }

                const QPalette palette = connectionTable_->palette();

                const QBrush disabledText = palette.brush(QPalette::Disabled, QPalette::Text);

                leftItem->setForeground(disabledText);
                rightItem->setForeground(disabledText);
                statusItem->setForeground(disabledText);
            }

            if (connection.state == ConnectionState::WillBeDisconnected)
            {
                const QString tooltip = QStringLiteral("This connection will be removed when Apply or OK is executed.");

                leftItem->setToolTip(tooltip);
                rightItem->setToolTip(tooltip);
                statusItem->setToolTip(tooltip);
            }

            connectionTable_->setItem(row, 1, leftItem);
            connectionTable_->setItem(row, 2, rightItem);
            connectionTable_->setItem(row, 3, statusItem);
        }

        connectionTable_->setUpdatesEnabled(true);
        connectionTable_->blockSignals(false);
        connectionTable_->viewport()->update();

        updateStatusLabel();
        updateButtonStates();
    }

    void SchematicAutoConnector::updateStatusLabel()
    {
        int existingCount = 0;
        int candidateCount = 0;
        int validCandidateCount = 0;
        int selectedCount = 0;

        for (const ConnectionCandidate& connection : connections_)
        {
            if (connection.state == ConnectionState::Connected)
            {
                ++existingCount;

                continue;
            }

            ++candidateCount;

            if (connection.valid)
            {
                ++validCandidateCount;
            }

            if (connection.valid && connection.selected)
            {
                ++selectedCount;
            }
        }

        if (statusLabel_ != nullptr)
        {
            statusLabel_->setText(
                QStringLiteral(
                    "Existing: %1    "
                    "Candidates: %2    "
                    "Valid: %3    "
                    "Selected: %4")
                .arg(existingCount)
                .arg(candidateCount)
                .arg(validCandidateCount)
                .arg(selectedCount));
        }
    }

    void SchematicAutoConnector::updateButtonStates()
    {
        bool hasSelectedValidCandidate = false;

        for (const ConnectionCandidate& connection : connections_)
        {
            if (connection.state != ConnectionState::Candidate)
            {
                continue;
            }

            if (!connection.valid)
            {
                continue;
            }

            if (!connection.selected)
            {
                continue;
            }

            hasSelectedValidCandidate = true;

            break;
        }

        if (applyButton_ != nullptr)
        {
            applyButton_->setEnabled(hasSelectedValidCandidate);
        }
    }

    QVector<SchematicConnectionCreateRequest> SchematicAutoConnector::collectCandidateRequests() const
    {
        QVector<SchematicConnectionCreateRequest> result;

        for (const ConnectionCandidate& connection : connections_)
        {
            if (connection.state != ConnectionState::Candidate)
            {
                continue;
            }

            if (!connection.valid)
            {
                continue;
            }

            if (!connection.selected)
            {
                continue;
            }

            result.append(connection.request);
        }

        return result;
    }

    SchematicConnectionCreateRequest SchematicAutoConnector::makeConnectionRequest(
            const InterfaceCandidate& left,
            const InterfaceCandidate& right,
            bool valid,
            const QString& reason) const
    {
        SchematicConnectionCreateRequest request;
        request.sourceEndpoint = left.endpoint;
        request.targetEndpoint = right.endpoint;

        request.sourceRef = left.endpointRef;
        request.targetRef = right.endpointRef;

        request.sourceComponentInstanceId =
            left.endpoint.ownerBlockType() == SchematicEndpointIdentity::OwnerBlockComponent
            ? left.endpoint.ownerBlockId()
            : QString();

        request.targetComponentInstanceId =
            right.endpoint.ownerBlockType() == SchematicEndpointIdentity::OwnerBlockComponent
            ? right.endpoint.ownerBlockId()
            : QString();

        request.sourceEndpointRole = left.interfaceRole;
        request.targetEndpointRole = right.interfaceRole;

        request.sourceInterfacePath = left.interfacePath;
        request.targetInterfacePath = right.interfacePath;

        request.validationStatus =
            valid
            ? SchematicConnectionCreateRequest::ValidationPass
            : SchematicConnectionCreateRequest::ValidationFail;

        request.failureReason = reason;
        request.debugMetadata = QStringLiteral("source=SchematicAutoConnector");


        return request;
    }

    void SchematicAutoConnector::onLeftTypeChanged(int index)
    {
        Q_UNUSED(index);

        populateTargetCombo(left_);

        populateInterfaceCandidates(left_);

        clearCandidateConnections();

        loadExistingConnections();

        rebuildConnectionTable();
    }

    void SchematicAutoConnector::onRightTypeChanged(int index)
    {
        Q_UNUSED(index);

        populateTargetCombo(right_);

        populateInterfaceCandidates(right_);

        clearCandidateConnections();

        loadExistingConnections();

        rebuildConnectionTable();
    }

    void SchematicAutoConnector::onLeftTargetChanged(int index)
    {
        Q_UNUSED(index);

        populateInterfaceCandidates(left_);

        clearCandidateConnections();

        loadExistingConnections();

        rebuildConnectionTable();
    }


    void SchematicAutoConnector::onRightTargetChanged(int index)
    {
        Q_UNUSED(index);

        populateInterfaceCandidates(right_);

        clearCandidateConnections();

        loadExistingConnections();

        rebuildConnectionTable();
    }

    void SchematicAutoConnector::clearCandidateConnections()
    {
        for (int index = connections_.size() - 1; index >= 0; --index)
        {
            if (connections_[index].state == ConnectionState::Candidate)
            {
                connections_.removeAt(index);
            }
        }
    }

    void SchematicAutoConnector::setTargetFromSelection(SideWidgets& side, const SchematicSelectionTargetRef& target)
    {
        if (!target.isValid())
        {
            populateTargetCombo(side);

            return;
        }

        const TargetType type =
            target.kind() == SchematicSelectableKind::TopIoBlock
            ? TargetType::TopIo
            : TargetType::ComponentBlock;

        {
            const QSignalBlocker blocker(side.typeCombo);
            
            const int index = side.typeCombo->findData(static_cast<int>(type));

            if (index >= 0)
            {
                side.typeCombo->setCurrentIndex(index);
            }
        }

        populateTargetCombo(side);

        const QString wantedId =
            type == TargetType::TopIo
            ? target.primaryId()
            : target.componentInstanceId();

        for (int index = 1; index < side.targetCombo->count(); ++index)
        {
            if (side.targetCombo->itemData(index).toString().trimmed() == wantedId.trimmed())
            {
                const QSignalBlocker blocker(side.targetCombo);

                side.targetCombo->setCurrentIndex(index);

                return;
            }
        }
    }
    
    bool SchematicAutoConnector::endpointBelongsToTarget(const SchematicEndpointIdentity& endpoint, const TargetInfo& target) const
    {
        if (!target.isValid() || !endpoint.isComplete())
        {
            return false;
        }

        const QString endpointOwnerId = endpoint.ownerBlockId().trimmed();

        const QString targetId = target.id.trimmed();

        if (endpointOwnerId.isEmpty() || targetId.isEmpty())
        {
            return false;
        }

        if (target.type == TargetType::ComponentBlock)
        {
            return endpoint.ownerBlockType() == SchematicEndpointIdentity::OwnerBlockComponent && endpointOwnerId == targetId;
        }

        if (target.type == TargetType::TopIo)
        {
            return endpoint.ownerBlockType() == SchematicEndpointIdentity::OwnerBlockTopIo && endpointOwnerId == targetId;
        }

        return false;
    }

    void SchematicAutoConnector::setInvalidRowToolTip(int row, const QString& reason)
    {
        if (connectionTable_ == nullptr || row < 0 || row >= connectionTable_->rowCount())
        {
            return;
        }

        if (reason.trimmed().isEmpty())
        {
            return;
        }

        for (int column = 0; column < connectionTable_->columnCount(); ++column)
        {
            QTableWidgetItem* item = connectionTable_->item(row, column);

            if (item != nullptr)
            {
                item->setToolTip(reason);
            }
        }
    }

    void SchematicAutoConnector::finishAutoConnectWorker(const QList<ConnectionCandidate>& candidates)
    {
        if (!autoConnectRunning_)
        {
            return;
        }

        for (const ConnectionCandidate& candidate : candidates)
        {
            connections_.append(candidate);
        }

        if (autoConnectThread_ != nullptr)
        {
            autoConnectThread_->quit();
        }

        if (autoConnectThread_ != nullptr)
        {
            autoConnectThread_->quit();
        }

        rebuildConnectionTable();

        workingIndicator_->stop();

        autoConnectWorker_ = nullptr;

        setAutoConnectRunning(false);

        updateButtonStates();
    }

    void SchematicAutoConnector::updateWorkingIndicatorPosition()
    {
        if (connectionTable_ == nullptr || workingIndicator_ == nullptr)
        {
            return;
        }

        const QRect viewportRect = connectionTable_->viewport()->rect();

        const QSize spinnerSize = workingIndicator_->size();

        const int x = viewportRect.center().x() - spinnerSize.width() / 2;
        const int y = viewportRect.center().y() - spinnerSize.height() / 2;

        workingIndicator_->move(x, y);
    }

    void SchematicAutoConnector::setAutoConnectRunning(bool running)
    {
        autoConnectRunning_ = running;

        if (connectButton_ != nullptr)
        {
            connectButton_->setEnabled(!running);
        }

        if (autoConnectButton_ != nullptr)
        {
            autoConnectButton_->setEnabled(!running);
        }

        if (left_.typeCombo != nullptr)
        {
            left_.typeCombo->setEnabled(!running);
        }

        if (right_.typeCombo != nullptr)
        {
            right_.typeCombo->setEnabled(!running);
        }

        if (left_.targetCombo != nullptr)
        {
            left_.targetCombo->setEnabled(!running);
        }

        if (right_.targetCombo != nullptr)
        {
            right_.targetCombo->setEnabled(!running);
        }

        if (left_.interfaceTable != nullptr)
        {
            left_.interfaceTable->setEnabled(!running);
        }

        if (right_.interfaceTable != nullptr)
        {
            right_.interfaceTable->setEnabled(!running);
        }

        if (buttonBar_ != nullptr)
        {
            buttonBar_->setEnabled(!running);
        }
    }

    QString SchematicAutoConnector::endpointKey(const SchematicEndpointIdentity& endpoint)
    {
        return QStringLiteral("%1\x1F%2").arg(endpoint.ownerBlockId(), endpoint.portId());
    }

    QString SchematicAutoConnector::pairKey(const SchematicEndpointIdentity& first, const SchematicEndpointIdentity& second)
    {
        const QString firstKey = endpointKey(first);
        const QString secondKey = endpointKey(second);

        if (firstKey < secondKey)
        {
            return firstKey + QStringLiteral("\x1E") + secondKey;
        }

        return secondKey + QStringLiteral("\x1E") + firstKey;
    }

    void SchematicAutoConnector::refreshAppliedConnectionStates()
    {
        if (scene_ == nullptr)
        {
            return;
        }

        const QList<SchematicConnectionRecord> records = scene_->autoConnectorConnectionRecords();

        for (ConnectionCandidate& candidate : connections_)
        {
            if (candidate.state != ConnectionState::Candidate)
            {
                continue;
            }

            if (!candidate.valid || !candidate.selected)
            {
                continue;
            }

            for (const SchematicConnectionRecord& record : records)
            {
                const bool sameDirection =
                    candidate.left.endpoint.isSameEndpointAs(record.sourceEndpoint) &&
                    candidate.right.endpoint.isSameEndpointAs(record.targetEndpoint);

                const bool reverseDirection =
                    candidate.left.endpoint.isSameEndpointAs(record.targetEndpoint) &&
                    candidate.right.endpoint.isSameEndpointAs(record.sourceEndpoint);

                if (!sameDirection && !reverseDirection)
                {
                    continue;
                }

                candidate.state = ConnectionState::Connected;
                candidate.connectionId = record.connectionId.trimmed();
                candidate.selected = false;
                candidate.valid = true;

                if (sameDirection)
                {
                    candidate.left.interfacePath = record.sourceInterfacePath;
                    candidate.right.interfacePath = record.targetInterfacePath;
                }
                else
                {
                    candidate.left.interfacePath = record.targetInterfacePath;
                    candidate.right.interfacePath = record.sourceInterfacePath;
                }

                break;
            }
        }

        rebuildConnectionTable();
    }
}
