#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicConnectionEditor/SchematicConnectionEditor.h>



namespace AL_UI
{
    SchematicConnectionEditor::SchematicConnectionEditor(
        QWidget* parent)
        : QWidget(parent)
        , connectionRecord_()
        , connectionId_()
        , titleLabel_(nullptr)
        , connectionIdLabel_(nullptr)
        , sourceComponentLabel_(nullptr)
        , sourceInterfaceLabel_(nullptr)
        , sourceEndpointLabel_(nullptr)
        , targetComponentLabel_(nullptr)
        , targetInterfaceLabel_(nullptr)
        , targetEndpointLabel_(nullptr)
        , connectionKindLabel_(nullptr)
        , validationLabel_(nullptr)
        , closeButton_(nullptr)
    {
        setObjectName(QStringLiteral("SchematicConnectionEditor"));

        setAttribute(Qt::WA_StyledBackground,true);

        setMinimumWidth(320);
        setMaximumWidth(600);

        setupUi();

        connect(
            closeButton_,
            &QPushButton::clicked,
            this,
            &SchematicConnectionEditor::onCloseClicked);

        clearConnection();
    }


    void SchematicConnectionEditor::setupUi()
    {
        QVBoxLayout* rootLayout = new QVBoxLayout(this);
        rootLayout->setContentsMargins(12, 12, 12, 12);
        rootLayout->setSpacing(10);

        QHBoxLayout* headerLayout = new QHBoxLayout();

        titleLabel_ = new QLabel(tr("Connection Editor"), this);
        titleLabel_->setObjectName(QStringLiteral("titleLabel"));

        closeButton_ = new QPushButton(tr("×"), this);
        closeButton_->setObjectName(QStringLiteral("closeButton"));
        closeButton_->setFixedSize(28, 28);

        headerLayout->addWidget(titleLabel_);
        headerLayout->addStretch();
        headerLayout->addWidget(closeButton_);

        rootLayout->addLayout(headerLayout);

        QFrame* separator = new QFrame(this);
        separator->setFrameShape(QFrame::HLine);
        separator->setFrameShadow(QFrame::Sunken);
        
        rootLayout->addWidget(separator);

        QLabel* connectionIdTitle = new QLabel(tr("Connection ID"), this);

        rootLayout->addWidget(connectionIdTitle);

        connectionIdLabel_ = new QLabel(this);
        connectionIdLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);

        rootLayout->addWidget(connectionIdLabel_);

        QGroupBox* sourceGroup = new QGroupBox(tr("Source"), this);

        QVBoxLayout* sourceLayout = new QVBoxLayout(sourceGroup);

        QLabel* sourceComponentTitle = new QLabel(tr("Component Instance"), sourceGroup);

        sourceComponentLabel_ = new QLabel(sourceGroup);
        sourceComponentLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);

        QLabel* sourceInterfaceTitle = new QLabel(tr("I/O"), sourceGroup);

        sourceInterfaceLabel_ = new QLabel(sourceGroup);
        sourceInterfaceLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);

        QLabel* sourceEndpointTitle = new QLabel(tr("Endpoint"), sourceGroup);

        sourceEndpointLabel_ = new QLabel(sourceGroup);
        sourceEndpointLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);

        sourceLayout->addWidget(sourceComponentTitle);
        sourceLayout->addWidget(sourceComponentLabel_);
        sourceLayout->addWidget(sourceInterfaceTitle);
        sourceLayout->addWidget(sourceInterfaceLabel_);
        sourceLayout->addWidget(sourceEndpointTitle);
        sourceLayout->addWidget(sourceEndpointLabel_);

        rootLayout->addWidget(sourceGroup);

        QGroupBox* targetGroup = new QGroupBox(tr("Target"), this);

        QVBoxLayout* targetLayout = new QVBoxLayout(targetGroup);

        QLabel* targetComponentTitle = new QLabel(tr("Component Instance"), targetGroup);

        targetComponentLabel_ = new QLabel(targetGroup);
        targetComponentLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);

        QLabel* targetInterfaceTitle = new QLabel(tr("Interface"), targetGroup);

        targetInterfaceLabel_ = new QLabel(targetGroup);
        targetInterfaceLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);

        QLabel* targetEndpointTitle = new QLabel(tr("Endpoint"), targetGroup);

        targetEndpointLabel_ = new QLabel(targetGroup);
        targetEndpointLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);

        targetLayout->addWidget(targetComponentTitle);
        targetLayout->addWidget(targetComponentLabel_);
        targetLayout->addWidget(targetInterfaceTitle);
        targetLayout->addWidget(targetInterfaceLabel_);
        targetLayout->addWidget(targetEndpointTitle);
        targetLayout->addWidget(targetEndpointLabel_);

        rootLayout->addWidget(targetGroup);

        QGroupBox* informationGroup = new QGroupBox(tr("Connection Information"), this);

        QVBoxLayout* informationLayout = new QVBoxLayout(informationGroup);

        QLabel* connectionKindTitle = new QLabel(tr("Type"), informationGroup);

        connectionKindLabel_ = new QLabel(informationGroup);

        QLabel* validationTitle = new QLabel(tr("Validation"), informationGroup);

        validationLabel_ = new QLabel(informationGroup);

        informationLayout->addWidget(connectionKindTitle);
        informationLayout->addWidget(connectionKindLabel_);
        informationLayout->addWidget(validationTitle);
        informationLayout->addWidget(validationLabel_);

        rootLayout->addWidget(informationGroup);
        rootLayout->addStretch(1);

        setStyleSheet(
            "QWidget#SchematicConnectionEditor {"
            "    background: palette(window);"
            "    border: 1px solid palette(mid);"
            "}"

            "QLabel#titleLabel {"
            "    font-size: 12px;"
            "    font-weight: bold;"
            "}"

            "QPushButton#closeButton {"
            "    font-size: 18px;"
            "}"

            "QGroupBox {"
            "    font-weight: bold;"
            "}"

            "QLabel {"
            "    font-weight: normal;"
            "}");
    }

    void SchematicConnectionEditor::setConnection(const SchematicConnectionRecord& connectionRecord)
    {
        connectionRecord_ = connectionRecord;
        connectionId_ = connectionRecord_.connectionId.trimmed();

        updateUi();
    }

    void SchematicConnectionEditor::clearConnection()
    {
        connectionRecord_ = SchematicConnectionRecord();

        connectionId_.clear();

        if (connectionIdLabel_ != nullptr)
        {
            connectionIdLabel_->clear();
        }

        if (sourceComponentLabel_ != nullptr)
        {
            sourceComponentLabel_->clear();
        }

        if (sourceInterfaceLabel_ != nullptr)
        {
            sourceInterfaceLabel_->clear();
        }

        if (sourceEndpointLabel_ != nullptr)
        {
            sourceEndpointLabel_->clear();
        }

        if (targetComponentLabel_ != nullptr)
        {
            targetComponentLabel_->clear();
        }

        if (targetInterfaceLabel_ != nullptr)
        {
            targetInterfaceLabel_->clear();
        }

        if (targetEndpointLabel_ != nullptr)
        {
            targetEndpointLabel_->clear();
        }

        if (connectionKindLabel_ != nullptr)
        {
            connectionKindLabel_->clear();
        }

        if (validationLabel_ != nullptr)
        {
            validationLabel_->clear();
        }
    }

    void SchematicConnectionEditor::updateUi()
    {
        if (connectionId_.isEmpty())
        {
            clearConnection();

            return;
        }

        connectionIdLabel_->setText(connectionId_);

        sourceComponentLabel_->setText(
            connectionRecord_.sourceComponentInstanceId.trimmed().isEmpty()
            ? tr("(Top Level)")
            : connectionRecord_.sourceComponentInstanceId);

        sourceInterfaceLabel_->setText(
            connectionRecord_.sourceInterfacePath.trimmed().isEmpty()
            ? tr("(none)")
            : connectionRecord_.sourceInterfacePath);

        sourceEndpointLabel_->setText(
            endpointDescription(
                connectionRecord_.sourceEndpoint));

        targetComponentLabel_->setText(
            connectionRecord_.targetComponentInstanceId.trimmed().isEmpty()
            ? tr("(Top Level)")
            : connectionRecord_.targetComponentInstanceId);

        targetInterfaceLabel_->setText(
            connectionRecord_.targetInterfacePath.trimmed().isEmpty()
            ? tr("(none)")
            : connectionRecord_.targetInterfacePath);

        targetEndpointLabel_->setText(
            endpointDescription(
                connectionRecord_.targetEndpoint));

        switch (connectionRecord_.connectionKind)
        {
        case SchematicConnectionRecord::BusInterfaceConnection:
            connectionKindLabel_->setText(tr("Bus Interface"));
            break;

        case SchematicConnectionRecord::AdHocConnectionDeferred:
            connectionKindLabel_->setText(tr("Ad-Hoc"));
            break;

        default:
            connectionKindLabel_->setText(tr("Unknown"));
            break;
        }

        validationLabel_->setText(
            connectionRecord_.validationSnapshot.trimmed().isEmpty()
            ? tr("(unknown)")
            : connectionRecord_.validationSnapshot);
    }

    QString SchematicConnectionEditor::endpointDescription(const SchematicEndpointIdentity& endpoint) const
    {
        QStringList parts;

        const QString portId = endpoint.portId().trimmed();

        if (!portId.isEmpty())
        {
            parts.append(QStringLiteral("Port: %1").arg(portId));
        }

        const QString ownerBlockId =endpoint.ownerBlockId().trimmed();

        if (!ownerBlockId.isEmpty())
        {
            parts.append(QStringLiteral("Owner: %1").arg(ownerBlockId));
        }

        parts.append(QStringLiteral("Mode: %1").arg(endpointModeText(endpoint.mode())));
        parts.append(QStringLiteral("Direction: %1").arg(endpointDirectionText(endpoint.direction())));
        parts.append(QStringLiteral("Owner Type: %1").arg(endpointOwnerTypeText(endpoint.ownerBlockType())));
        parts.append(endpoint.isTopIo() ? tr("Top I/O") : tr("Component Endpoint"));

        return parts.join(QStringLiteral(" | "));
    }

    QString SchematicConnectionEditor::endpointModeText(SchematicEndpointIdentity::Mode mode) const
    {
        switch (mode)
        {
        case SchematicEndpointIdentity::ModeMaster:
            return tr("Master");

        case SchematicEndpointIdentity::ModeSlave:
            return tr("Slave");

        case SchematicEndpointIdentity::ModeSystem:
            return tr("System");

        case SchematicEndpointIdentity::ModeUnknown:
        default:
            return tr("Unknown");
        }
    }

    QString SchematicConnectionEditor::endpointDirectionText(SchematicEndpointIdentity::Direction direction) const
    {
        switch (direction)
        {
        case SchematicEndpointIdentity::DirectionIn:
            return tr("In");

        case SchematicEndpointIdentity::DirectionOut:
            return tr("Out");

        case SchematicEndpointIdentity::DirectionInOut:
            return tr("InOut");

        case SchematicEndpointIdentity::DirectionUnknown:
        default:
            return tr("Unknown");
        }
    }

    QString SchematicConnectionEditor::endpointOwnerTypeText(SchematicEndpointIdentity::OwnerBlockType ownerType) const
    {
        switch (ownerType)
        {
        case SchematicEndpointIdentity::OwnerBlockComponent:
            return tr("Component");

        case SchematicEndpointIdentity::OwnerBlockTopIo:
            return tr("Top I/O");

        case SchematicEndpointIdentity::OwnerBlockUnknown:
        default:
            return tr("Unknown");
        }
    }

    QString SchematicConnectionEditor::connectionId() const
    {
        return connectionId_;
    }

    void SchematicConnectionEditor::onCloseClicked()
    {
        emit closeRequested();
    }
}
