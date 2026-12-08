#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicExecutionDispatcher.h>

#include <UI/SchematicEditor/SchematicConnectionHandoffPort.h>
#include <UI/SchematicEditor/SchematicEditingHandoffPort.h>
#include <UI/SchematicEditor/SchematicSelectionHandoffPort.h>
#include <UI/SchematicEditor/SchematicVisibilityHandoffPort.h>

#include <QLoggingCategory>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase5Dispatcher, "phase5.dispatcher")

    SchematicExecutionDispatcher::SchematicExecutionDispatcher()
        : selectionHandoffPort_(nullptr)
        , connectionHandoffPort_(nullptr)
        , visibilityHandoffPort_(nullptr)
        , editingHandoffPort_(nullptr)
    {

    }

    void SchematicExecutionDispatcher::setSelectionHandoffPort(SchematicSelectionHandoffPort* selectionHandoffPort)
    {
        selectionHandoffPort_ = selectionHandoffPort;
    }

    void SchematicExecutionDispatcher::setConnectionHandoffPort(SchematicConnectionHandoffPort* connectionHandoffPort)
    {
        connectionHandoffPort_ = connectionHandoffPort;
    }

    void SchematicExecutionDispatcher::setVisibilityHandoffPort(SchematicVisibilityHandoffPort* visibilityHandoffPort)
    {
        visibilityHandoffPort_ = visibilityHandoffPort;
    }

    void SchematicExecutionDispatcher::setEditingHandoffPort(SchematicEditingHandoffPort* editingHandoffPort)
    {
        editingHandoffPort_ = editingHandoffPort;
    }

    void SchematicExecutionDispatcher::dispatch(const SchematicInterpretationContext& context) const
    {
        if (!context.guardPassed())
        {
            //qInfo(lcPhase5Dispatcher) << "[PHASE5][DISPATCH][FAIL_CLOSED]"
            //    << "reason=" << context.guardResult.reason;

            return;
        }

        switch (context.ownerRoute)
        {
        case SchematicOwnerRoute::Group4Selection:
            //qInfo(lcPhase5Dispatcher) << "[PHASE5][DISPATCH][ROUTE]"
            //    << "owner=GROUP4_SELECTION";
            if (selectionHandoffPort_ == nullptr)
            {
                //qInfo(lcPhase5Dispatcher) << "[PHASE5][DISPATCH_HANDOFF]"
                //    << "owner=Group-4"
                //    << "status=not-bound";
                return;
            }
            selectionHandoffPort_->handoffSelectionIntent(context);
            break;
        case SchematicOwnerRoute::Group6Connect:
            //qInfo(lcPhase5Dispatcher) << "[PHASE5][DISPATCH][ROUTE]"
            //    << "owner=GROUP6_CONNECT";
            if (connectionHandoffPort_ == nullptr)
            {
                //qInfo(lcPhase5Dispatcher) << "[PHASE5][DISPATCH_HANDOFF]"
                //    << "owner=GROUP6_CONNECT"
                //    << "status=not-bound";
                return;
            }
            connectionHandoffPort_->handoffConnectIntent(context);
            break;
        case SchematicOwnerRoute::Group7Visibility:
            //qInfo(lcPhase5Dispatcher) << "[PHASE5][DISPATCH][ROUTE]"
            //    << "owner=GROUP7_VISIBILITY";
            if (visibilityHandoffPort_ == nullptr)
            {
                //qInfo(lcPhase5Dispatcher) << "[PHASE5][DISPATCH_HANDOFF]"
                //    << "owner=GROUP7_VISIBILITY"
                //    << "status=not-bound";
                return;
            }
            visibilityHandoffPort_->handoffVisibilityIntent(context);
            break;
        case SchematicOwnerRoute::Group8Edit:
            //qInfo(lcPhase5Dispatcher) << "[PHASE5][DISPATCH][ROUTE]"
            //    << "owner=GROUP8_EDIT";
            if (editingHandoffPort_ == nullptr)
            {
                //qInfo(lcPhase5Dispatcher) << "[PHASE5][DISPATCH_HANDOFF]"
                //    << "owner=GROUP8_EDIT"
                //    << "status=not-bound";
                return;
            }
            editingHandoffPort_->handoffEditingIntent(context);
            break;
        case SchematicOwnerRoute::None:
        default:
            //qInfo(lcPhase5Dispatcher) << "[PHASE5][DISPATCH][FAIL_CLOSED]"
            //    << "reason=OWNER_UNRESOLVED";
            return;
        }
    }
}