#pragma once

#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicConnectionCreateRequest.h>
#include <UI/SchematicEditor/SchematicConnectionPairValidator.h>
#include <UI/SchematicEditor/SchematicConnectionRecord.h>
#include <UI/SchematicEditor/SchematicInterfaceDescriptor.h>
#include <UI/SchematicEditor/SchematicPortItem.h>
#include <UI/SchematicEditor/SchematicSelectionTargetRef.h>

#include <UI/SchematicEditor/SchematicAutoConnector/SchematicAutoConnectorContext.h>



class QTableWidgetItem;



namespace AL_UI
{
    class SchematicAutoConnectorWorkingIndicator;
    class SchematicAutoConnectorWorker;
    class SchematicEditorScene;

    class SchematicAutoConnectorWorkingIndicator : public QWidget
    {
    public:
        explicit SchematicAutoConnectorWorkingIndicator(QWidget* parent = nullptr) : QWidget(parent)
            , angle_(0)
            , timer_(new QTimer(this))
        {
            setFixedSize(48, 48);
            setAttribute(Qt::WA_TransparentForMouseEvents, true);

            connect(
                timer_,
                &QTimer::timeout,
                this,
                [this]()
                {
                    angle_ = (angle_ + 30) % 360;
                    update();
                });
        }

        void start()
        {
            show();
            raise();

            angle_ = 0;
            timer_->start(80);

            update();
        }

        void stop()
        {
            timer_->stop();

            hide();
        }

    protected:
        void paintEvent(QPaintEvent*) override
        {
            QPainter painter(this);
            painter.setRenderHint(QPainter::Antialiasing, true);

            const QPointF center = rect().center();

            painter.translate(center);
            painter.rotate(angle_);

            constexpr int segmentCount = 12;
            constexpr qreal outerRadius = 18.0;
            constexpr qreal innerRadius = 7.0;

            for (int i = 0; i < segmentCount; ++i)
            {
                painter.save();

                painter.rotate(static_cast<qreal>(i) * 360.0 / static_cast<qreal>(segmentCount));

                const qreal opacity = static_cast<qreal>(i + 1) / static_cast<qreal>(segmentCount);

                QPen pen(palette().color(QPalette::Text));
                pen.setWidth(3);
                pen.setCapStyle(Qt::RoundCap);

                painter.setOpacity(opacity);
                painter.setPen(pen);
                painter.drawLine(QPointF(0.0, -innerRadius), QPointF(0.0, -outerRadius));
                painter.restore();
            }
        }

    private:
        int angle_;

        QTimer* timer_;
    };

    class SchematicAutoConnector : public QDialog
    {
        Q_OBJECT

    public:
        enum class TargetType
        {
            ComponentBlock,
            TopIo
        };

        enum class ConnectionState
        {
            Connected,
            Candidate,
            WillBeDisconnected
        };

        struct TargetInfo
        {
            TargetType type;
            QString id;
            QString displayName;
            SchematicSelectionTargetRef targetRef;

            TargetInfo()
                : type(TargetType::ComponentBlock)
                , id()
                , displayName()
                , targetRef()
            {

            }

            bool isValid() const
            {
                return targetRef.isValid() && !id.trimmed().isEmpty();
            }
        };

        struct InterfaceCandidate
        {
            QString displayName;
            QString interfaceName;
            QString interfacePath;
            QString interfaceRole;
            QString interfaceMode;

            VLNV busDefVLNV;

            SchematicEndpointIdentity endpoint;
            SchematicSelectionTargetRef endpointRef;

            InterfaceCandidate()
                : displayName()
                , interfaceName()
                , interfacePath()
                , interfaceRole()
                , interfaceMode()
                , endpoint()
                , endpointRef()
            {

            }

            bool isValid() const
            {
                return endpoint.isComplete() && endpointRef.isValid();
            }
        };

        struct ConnectionCandidate
        {
            InterfaceCandidate left;
            InterfaceCandidate right;

            SchematicConnectionCreateRequest request;

            QString connectionId;

            ConnectionState state;

            bool valid;
            QString validationReason;

            bool selected;

            ConnectionCandidate()
                : left()
                , right()
                , request()
                , connectionId()
                , state(ConnectionState::Candidate)
                , valid(false)
                , validationReason()
                , selected(false)
            {

            }
        };

        explicit SchematicAutoConnector(
            SchematicEditorScene* scene,
            const SchematicAutoConnectorContext& context,
            QWidget* parent = nullptr);

        ~SchematicAutoConnector() override;

    signals:
        void connectionRequestsReady(const QVector<SchematicConnectionCreateRequest>& requests);

    private slots:
        void onLeftTypeChanged(int index);
        void onRightTypeChanged(int index);

        void onLeftTargetChanged(int index);
        void onRightTargetChanged(int index);

        void onConnectClicked();
        void onAutoConnectClicked();
        void onApplyClicked();
        void onOkClicked();

    protected:
        void resizeEvent(QResizeEvent* event) override;

    private:
        struct SideWidgets
        {
            QComboBox* typeCombo;
            QComboBox* targetCombo;
            QTableWidget* interfaceTable;

            SideWidgets()
                : typeCombo(nullptr)
                , targetCombo(nullptr)
                , interfaceTable(nullptr)
            {

            }
        };

        void buildUi();

        QWidget* createTargetSelector(const QString& title, SideWidgets& side);
        QWidget* createInterfaceTable(const QString& title, QTableWidget*& table);

        void initializeFromContext();

        void populateTargetCombo(SideWidgets& side);
        void populateInterfaceCandidates(SideWidgets& side);

        void loadExistingConnections();
        void clearCandidateConnections();
        
        void rebuildConnectionTable();

        void updateButtonStates();
        void updateStatusLabel();

        TargetType targetTypeFromCombo(const QComboBox* combo) const;

        TargetInfo currentTarget(const SideWidgets& side) const;

        QList<TargetInfo> availableTargets(TargetType type) const;

        QList<InterfaceCandidate> interfaceCandidatesForTarget(const TargetInfo& target) const;
        QList<InterfaceCandidate> interfaceCandidatesForComponent(const TargetInfo& target) const;
        QList<InterfaceCandidate> interfaceCandidatesForTopIo(const TargetInfo& target) const;

        InterfaceCandidate candidateFromPort(SchematicPortItem* port, const TargetInfo& owner) const;

        InterfaceCandidate interfaceCandidateFromTable(const SideWidgets& side) const;

        bool connectionAlreadyExists(const InterfaceCandidate& left, const InterfaceCandidate& right) const;
        bool connectionCandidateAlreadyExists(const InterfaceCandidate& left, const InterfaceCandidate& right) const;

        ConnectionCandidate buildConnectionCandidate(const InterfaceCandidate& left, const InterfaceCandidate& right) const;

        SchematicConnectionCreateRequest makeConnectionRequest(const InterfaceCandidate& left, const InterfaceCandidate& right, bool valid, const QString& reason) const;

        QVector<SchematicConnectionCreateRequest> collectCandidateRequests() const;

        void setTargetFromSelection(SideWidgets& side, const SchematicSelectionTargetRef& target);

        bool endpointBelongsToTarget(const SchematicEndpointIdentity& endpoint, const TargetInfo& target) const;

        void setInvalidRowToolTip(int row, const QString& reason);

        void finishAutoConnectWorker(const QList<ConnectionCandidate>& candidates);

        void updateWorkingIndicatorPosition();

        void setAutoConnectRunning(bool running);

        static QString endpointKey(const SchematicEndpointIdentity& endpoint);

        static QString pairKey(const SchematicEndpointIdentity& first, const SchematicEndpointIdentity& second);

        void refreshAppliedConnectionStates();

    private:
        SchematicEditorScene* scene_;
        SchematicAutoConnectorContext context_;

        SchematicAutoConnectorWorkingIndicator* workingIndicator_;
        QThread* autoConnectThread_;
        SchematicAutoConnectorWorker* autoConnectWorker_;
        bool autoConnectRunning_;

        SideWidgets left_;
        SideWidgets right_;

        QTableWidget* connectionTable_;

        QDialogButtonBox* buttonBox_;
        QWidget* buttonBar_;

        QPushButton* connectButton_;
        QPushButton* autoConnectButton_;
        QPushButton* applyButton_;
        QPushButton* okButton_;

        QLabel* statusLabel_;

        QList<ConnectionCandidate> connections_;

        SchematicConnectionPairValidator validator_;
    };

    class SchematicAutoConnectorWorker : public QObject
    {
        Q_OBJECT

    public:
        using ConnectionCandidate = SchematicAutoConnector::ConnectionCandidate;
        using InterfaceCandidate = SchematicAutoConnector::InterfaceCandidate;

        explicit SchematicAutoConnectorWorker(
            const QList<InterfaceCandidate>& leftCandidates,
            const QList<InterfaceCandidate>& rightCandidates,
            const QSet<QString>& connectedPairKeys,
            const QSet<QString>& candidatePairKeys,
            QObject* parent = nullptr)
            : QObject(parent)
            , leftCandidates_(leftCandidates)
            , rightCandidates_(rightCandidates)
            , connectedPairKeys_(connectedPairKeys)
            , candidatePairKeys_(candidatePairKeys)
        {

        }

    signals:
        void finished(const QList<ConnectionCandidate>& candidates);

    public slots:
        void process()
        {
            qInfo()
                << "[SCHEMATIC_AUTOCONNECT_THREAD]"
                << "worker started"
                << "thread="
                << QThread::currentThread();

            QList<ConnectionCandidate> result;

            SchematicConnectionPairValidator validator;

            for (const InterfaceCandidate& left : leftCandidates_)
            {
                for (const InterfaceCandidate& right : rightCandidates_)
                {
                    const QString key = pairKey(left.endpoint, right.endpoint);

                    if (connectedPairKeys_.contains(key) || candidatePairKeys_.contains(key))
                    {
                        continue;
                    }

                    ConnectionCandidate candidate;
                    candidate.left = left;
                    candidate.right = right;
                    candidate.selected = false;
                    candidate.state = SchematicAutoConnector::ConnectionState::Candidate;

                    SchematicConnectionPairValidator::ValidationContext context;
                    context.endpointA = left.endpoint;
                    context.endpointB = right.endpoint;
                    context.busDefVLNVA = left.busDefVLNV;
                    context.busDefVLNVB = right.busDefVLNV;

                    const SchematicConnectionPairValidator::ValidationReason reason = validator.validationReason(context);

                    candidate.valid = reason == SchematicConnectionPairValidator::ReasonNone;
                    candidate.validationReason = validator.validationReasonText(reason);

                    if (!candidate.valid)
                    {
                        continue;
                    }

                    candidate.request.sourceEndpoint = left.endpoint;
                    candidate.request.targetEndpoint = right.endpoint;

                    candidate.request.sourceRef = left.endpointRef;
                    candidate.request.targetRef = right.endpointRef;

                    candidate.request.sourceComponentInstanceId =
                        left.endpoint.ownerBlockType() == SchematicEndpointIdentity::OwnerBlockComponent
                        ? left.endpoint.ownerBlockId()
                        : QString();

                    candidate.request.targetComponentInstanceId =
                        right.endpoint.ownerBlockType() == SchematicEndpointIdentity::OwnerBlockComponent
                        ? right.endpoint.ownerBlockId()
                        : QString();

                    candidate.request.sourceEndpointRole = left.interfaceRole;
                    candidate.request.targetEndpointRole = right.interfaceRole;

                    candidate.request.sourceInterfacePath = left.interfacePath;
                    candidate.request.targetInterfacePath = right.interfacePath;

                    candidate.request.validationStatus = SchematicConnectionCreateRequest::ValidationPass;

                    candidate.request.failureReason.clear();

                    candidate.request.debugMetadata = QStringLiteral("source=SchematicAutoConnector");

                    result.append(candidate);

                    candidatePairKeys_.insert(key);
                }
            }

            qInfo()
                << "[SCHEMATIC_AUTOCONNECT_THREAD]"
                << "worker finished"
                << "resultCount="
                << result.size()
                << "thread="
                << QThread::currentThread();

            emit finished(result);
        }

    private:
        static QString endpointKey(const SchematicEndpointIdentity& endpoint)
        {
            return QStringLiteral("%1\x1F%2").arg(endpoint.ownerBlockId(), endpoint.portId());
        }

        static QString pairKey(const SchematicEndpointIdentity& first, const SchematicEndpointIdentity& second)
        {
            const QString firstKey = endpointKey(first);
            const QString secondKey = endpointKey(second);

            if (firstKey < secondKey)
            {
                return firstKey + QStringLiteral("\x1E") + secondKey;
            }

            return secondKey + QStringLiteral("\x1E") + firstKey;
        }

    private:
        QList<InterfaceCandidate> leftCandidates_;
        QList<InterfaceCandidate> rightCandidates_;

        QSet<QString> connectedPairKeys_;
        QSet<QString> candidatePairKeys_;
    };
}



