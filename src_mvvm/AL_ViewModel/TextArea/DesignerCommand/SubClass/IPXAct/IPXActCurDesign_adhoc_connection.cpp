#include <AL_ViewModel/BuildOptions.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/IPXAct/IPXActCurDesign_adhoc_connection.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/IPXAct/IPXActCurDesignContext.h>

#include <AL_Behavior/Factory.h>





namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace IPXActCommand
            {
                namespace
                {
                    QPair<int, QString> ShowAllAdHocConnections(
                        const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                        const VLNV& designVlnv)
                    {
                        if (!modelMain || !modelMain->ModelProject()) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection show all | Model error.\n"
                                    "    : ModelProject is not available.")
                            };
                        }

                        const QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler =
                            modelMain->ModelProject()->GetProjectDesignHandler();
                        if (!projectDesignHandler) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection show all | Model error.\n"
                                    "    : Project design handler is not available.")
                            };
                        }

                        if (!designVlnv.isValid()) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection show all | VLNV error.\n"
                                    "    : Design VLNV is not valid.")
                            };
                        }

                        const QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler =
                            modelMain->ModelProject()->GetProjectLibraryHandler();
                        const QSharedPointer<AL_Interface::BehaviorIPXactModels_Design> designBehavior =
                            AL_Behavior::IPXActModels::Factory::Design(projectLibraryHandler, projectDesignHandler, designVlnv);
                        const QStringList lines = designBehavior->GetAllAdHocConnectionsStringList();
                        if (lines.isEmpty()) {
                            return {
                                TCL_OK,
                                QString("[ INFO ] | IPXAct | curdesign adhoc_connection show all\n"
                                    "    (no ad hoc connections)")
                            };
                        }

                        QString resultText = QString("[ INFO ] | IPXAct | curdesign adhoc_connection show all\n");
                        for (const QString& line : lines) {
                            resultText += QStringLiteral("    %1\n").arg(line);
                        }

                        return { TCL_OK, resultText };
                    }

                    enum class AdHocShowSuffixKind
                    {
                        Port,
                        Bus
                    };

                    struct AdHocShowTarget
                    {
                        QString DisplayToken;
                        QString ComponentInstance;
                        QString PortRef;
                        AdHocShowSuffixKind SuffixKind = AdHocShowSuffixKind::Port;

                        bool HasPort() const
                        {
                            return !PortRef.isEmpty();
                        }

                        bool IsBus() const
                        {
                            return SuffixKind == AdHocShowSuffixKind::Bus;
                        }
                    };

                    void ResolveShowSuffixKind(
                        const QSharedPointer<AL_Interface::BehaviorIPXactModels_Design>& designBehavior,
                        AdHocShowTarget& target)
                    {
                        if (!target.HasPort() || !designBehavior) {
                            target.SuffixKind = AdHocShowSuffixKind::Port;
                            return;
                        }

                        if (designBehavior->ComponentInstanceHasBusInterface(
                                target.ComponentInstance, target.PortRef)) {
                            target.SuffixKind = AdHocShowSuffixKind::Bus;
                        }
                        else {
                            target.SuffixKind = AdHocShowSuffixKind::Port;
                        }
                    }

                    bool ParseAdHocShowTarget(const QString& token, AdHocShowTarget& out, QString& errorText)
                    {
                        out.DisplayToken = token;
                        const int slashIndex = token.indexOf(QLatin1Char('/'));
                        if (slashIndex < 0) {
                            out.ComponentInstance = token;
                            out.PortRef.clear();
                            if (out.ComponentInstance.isEmpty()) {
                                errorText = QString("[ ERROR ] | IPXAct | curdesign adhoc_connection show | Argument error.\n"
                                    "    : Component instance or compInst/port must not be empty.");
                                return false;
                            }
                            return true;
                        }

                        out.ComponentInstance = token.left(slashIndex);
                        out.PortRef = token.mid(slashIndex + 1);
                        if (out.ComponentInstance.isEmpty() || out.PortRef.isEmpty()) {
                            errorText = QString("[ ERROR ] | IPXAct | curdesign adhoc_connection show | Argument error.\n"
                                "    : Invalid compInst/port format: \"%1\" (expected <compInst> or <compInst>/<port>).")
                                .arg(token);
                            return false;
                        }

                        return true;
                    }

                    QPair<int, QString> LoadWritableDesignForShow(
                        const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                        const VLNV& designVlnv,
                        QSharedPointer<AL_KactusAPI::ProjectDesignHandler>& outProjectDesignHandler,
                        QSharedPointer<AL_IPXACTModels::Design>& outDesign)
                    {
                        if (!modelMain || !modelMain->ModelProject()) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection show | Model error.\n"
                                    "    : ModelProject is not available.")
                            };
                        }

                        outProjectDesignHandler = modelMain->ModelProject()->GetProjectDesignHandler();
                        if (!outProjectDesignHandler) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection show | Model error.\n"
                                    "    : Project design handler is not available.")
                            };
                        }

                        if (!designVlnv.isValid()) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection show | VLNV error.\n"
                                    "    : Design VLNV is not valid.")
                            };
                        }

                        const QSharedPointer<AL_IPXACTModels::Document> designDocument =
                            outProjectDesignHandler->getModel(designVlnv);
                        outDesign = designDocument.dynamicCast<AL_IPXACTModels::Design>();
                        if (!outDesign) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection show | Design error.\n"
                                    "    : Could not load design model for %1.")
                                    .arg(designVlnv.toDisplayString())
                            };
                        }

                        return { TCL_OK, QString() };
                    }

                    QPair<int, QString> ValidateComponentInstanceExists(
                        const QSharedPointer<AL_IPXACTModels::Design>& design,
                        const QString& componentInstance)
                    {
                        if (!design->findComponentInstance(componentInstance)) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection show | Instance error.\n"
                                    "    : Component instance not found: \"%1\".")
                                    .arg(componentInstance)
                            };
                        }

                        return { TCL_OK, QString() };
                    }

                    QPair<int, QString> FormatAdHocShowResult(
                        const QString& commandSummary,
                        const QStringList& lines,
                        const QString& emptyMessage)
                    {
                        if (lines.isEmpty()) {
                            return {
                                TCL_OK,
                                QString("[ INFO ] | IPXAct | curdesign adhoc_connection show %1\n"
                                    "    %2")
                                    .arg(commandSummary, emptyMessage)
                            };
                        }

                        QString resultText = QString("[ INFO ] | IPXAct | curdesign adhoc_connection show %1\n")
                            .arg(commandSummary);
                        for (const QString& line : lines) {
                            resultText += QStringLiteral("    %1\n").arg(line);
                        }

                        return { TCL_OK, resultText };
                    }

                    QPair<int, QString> ShowAdHocConnectionsFiltered(
                        const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                        const VLNV& designVlnv,
                        const AdHocShowTarget& target0,
                        const AdHocShowTarget* target1)
                    {
                        QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler;
                        QSharedPointer<AL_IPXACTModels::Design> design;
                        const QPair<int, QString> loadResult =
                            LoadWritableDesignForShow(modelMain, designVlnv, projectDesignHandler, design);
                        if (loadResult.first != TCL_OK) {
                            return loadResult;
                        }

                        const QPair<int, QString> instance0Result =
                            ValidateComponentInstanceExists(design, target0.ComponentInstance);
                        if (instance0Result.first != TCL_OK) {
                            return instance0Result;
                        }

                        const QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler =
                            (modelMain && modelMain->ModelProject())
                            ? modelMain->ModelProject()->GetProjectLibraryHandler()
                            : QSharedPointer<AL_AwmApi::ProjectLibraryHandler>();
                        const QSharedPointer<AL_Interface::BehaviorIPXactModels_Design> designBehavior =
                            AL_Behavior::IPXActModels::Factory::Design(projectLibraryHandler, projectDesignHandler, design);

                        if (!target1) {
                            AdHocShowTarget target0Resolved = target0;
                            QStringList lines;
                            QString emptyMessage;
                            if (target0Resolved.HasPort()) {
                                ResolveShowSuffixKind(designBehavior, target0Resolved);
                                if (target0Resolved.IsBus()) {
                                    const QStringList physicalPortNames =
                                        designBehavior->GetPhysicalPortNamesForBusInterface(
                                            target0Resolved.ComponentInstance,
                                            target0Resolved.PortRef);
                                    lines = designBehavior->GetAdHocConnectionsForBusInterfaceStringList(
                                        target0Resolved.ComponentInstance,
                                        target0Resolved.PortRef);

                                    if (lines.isEmpty()) {
                                        if (physicalPortNames.isEmpty()) {
                                            emptyMessage = QString(
                                                "(no physical ports in bus interface \"%1\")")
                                                .arg(target0Resolved.PortRef);
                                        }
                                        else {
                                            emptyMessage = QString(
                                                "(no ad hoc connections for bus interface \"%1\")")
                                                .arg(target0Resolved.PortRef);
                                        }
                                    }
                                    else {
                                        QString resultText = QString(
                                            "[ INFO ] | IPXAct | curdesign adhoc_connection show %1\n"
                                            "    bus interface: %2\n"
                                            "    physical ports (%3): %4\n")
                                            .arg(target0Resolved.DisplayToken)
                                            .arg(target0Resolved.PortRef)
                                            .arg(physicalPortNames.size())
                                            .arg(physicalPortNames.join(QStringLiteral(", ")));
                                        for (const QString& line : lines) {
                                            resultText += QStringLiteral("    %1\n").arg(line);
                                        }
                                        return { TCL_OK, resultText };
                                    }
                                }
                                else {
                                    lines = designBehavior->GetAdHocConnectionsForPortStringList(
                                        target0Resolved.ComponentInstance, target0Resolved.PortRef);
                                    emptyMessage = QString("(no ad hoc connections for %1)")
                                        .arg(target0Resolved.DisplayToken);
                                }
                            }
                            else {
                                lines = designBehavior->GetAdHocConnectionsForComponentInstanceStringList(
                                    target0.ComponentInstance);
                                emptyMessage = QString("(no ad hoc connections for component instance %1)")
                                    .arg(target0.ComponentInstance);
                            }

                            return FormatAdHocShowResult(target0Resolved.DisplayToken, lines, emptyMessage);
                        }

                        AdHocShowTarget target0Resolved = target0;
                        AdHocShowTarget target1Resolved = *target1;
                        const QPair<int, QString> instance1Result =
                            ValidateComponentInstanceExists(design, target1Resolved.ComponentInstance);
                        if (instance1Result.first != TCL_OK) {
                            return instance1Result;
                        }

                        if (target0Resolved.HasPort()) {
                            ResolveShowSuffixKind(designBehavior, target0Resolved);
                        }
                        if (target1Resolved.HasPort()) {
                            ResolveShowSuffixKind(designBehavior, target1Resolved);
                        }

                        if (target0Resolved.IsBus() || target1Resolved.IsBus()) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection show | Argument error.\n"
                                    "    : Two-argument show does not support bus interface suffix.\n"
                                    "    : Use \"show <compInst>/<bus>\" for one bus, or \"show <compInst>/<port0> <compInst>/<port1>\" for two ports.")
                            };
                        }

                        const bool target0HasPort = target0Resolved.HasPort();
                        const bool target1HasPort = target1Resolved.HasPort();
                        if (target0HasPort != target1HasPort) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection show | Argument error.\n"
                                    "    : Both arguments must use the same form (compInst or compInst/port).\n"
                                    "    : Got \"%1\" and \"%2\".")
                                    .arg(target0Resolved.DisplayToken, target1Resolved.DisplayToken)
                            };
                        }

                        QString commandSummary = target0Resolved.DisplayToken + QLatin1Char(' ') + target1Resolved.DisplayToken;
                        QStringList lines;
                        QString emptyMessage;

                        if (target0HasPort) {
                            lines = designBehavior->GetAdHocConnectionsBetweenPortsStringList(
                                target0Resolved.ComponentInstance,
                                target0Resolved.PortRef,
                                target1Resolved.ComponentInstance,
                                target1Resolved.PortRef);
                            emptyMessage = QString("(no ad hoc connections between %1 and %2)")
                                .arg(target0Resolved.DisplayToken, target1Resolved.DisplayToken);
                        }
                        else {
                            if (target0Resolved.ComponentInstance == target1Resolved.ComponentInstance) {
                                return {
                                    TCL_ERROR,
                                    QString("[ ERROR ] | IPXAct | curdesign adhoc_connection show | Argument error.\n"
                                        "    : Component instances must be different (got \"%1\" for both).")
                                        .arg(target0Resolved.ComponentInstance)
                                };
                            }

                            lines = designBehavior->GetAdHocConnectionsBetweenComponentInstancesStringList(
                                target0Resolved.ComponentInstance,
                                target1Resolved.ComponentInstance);
                            emptyMessage = QString("(no ad hoc connections between %1 and %2)")
                                .arg(target0Resolved.ComponentInstance, target1Resolved.ComponentInstance);
                        }

                        return FormatAdHocShowResult(commandSummary, lines, emptyMessage);
                    }

                    QPair<int, QString> FormatAdHocDeleteResult(
                        const QString& commandSummary,
                        const QStringList& deletedNames,
                        const QString& emptyMessage,
                        const VLNV& designVlnv)
                    {
                        if (deletedNames.isEmpty()) {
                            return {
                                TCL_OK,
                                QString("[ INFO ] | IPXAct | curdesign adhoc_connection delete %1\n"
                                    "    %2\n"
                                    "    saved design: %3")
                                    .arg(commandSummary, emptyMessage, designVlnv.toDisplayString())
                            };
                        }

                        QString resultText = QString("[ INFO ] | IPXAct | curdesign adhoc_connection delete %1\n"
                            "    deleted: %2 ad hoc connection(s)\n")
                            .arg(commandSummary)
                            .arg(deletedNames.size());
                        for (const QString& deletedName : deletedNames) {
                            resultText += QStringLiteral("    [%1]\n").arg(deletedName);
                        }
                        resultText += QStringLiteral("    saved design: %1").arg(designVlnv.toDisplayString());

                        return { TCL_OK, resultText };
                    }

                    QPair<int, QString> DeleteAdHocConnectionsForPort(
                        const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                        const VLNV& designVlnv,
                        const AdHocShowTarget& target)
                    {
                        if (!target.HasPort()) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection delete | Argument error.\n"
                                    "    : Argument must use compInst/port form.\n"
                                    "    : Got \"%1\".")
                                    .arg(target.DisplayToken)
                            };
                        }

                        QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler;
                        QSharedPointer<AL_IPXACTModels::Design> design;
                        const QPair<int, QString> loadResult =
                            LoadWritableDesignForShow(modelMain, designVlnv, projectDesignHandler, design);
                        if (loadResult.first != TCL_OK) {
                            return loadResult;
                        }

                        const QPair<int, QString> instanceResult =
                            ValidateComponentInstanceExists(design, target.ComponentInstance);
                        if (instanceResult.first != TCL_OK) {
                            return instanceResult;
                        }

                        const QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler =
                            (modelMain && modelMain->ModelProject())
                            ? modelMain->ModelProject()->GetProjectLibraryHandler()
                            : QSharedPointer<AL_AwmApi::ProjectLibraryHandler>();
                        const QSharedPointer<AL_Interface::BehaviorIPXactModels_Design> designBehavior =
                            AL_Behavior::IPXActModels::Factory::Design(projectLibraryHandler, projectDesignHandler, design);

                        AdHocShowTarget targetResolved = target;
                        ResolveShowSuffixKind(designBehavior, targetResolved);

                        QStringList deletedNames;
                        QString emptyMessage = QString("(no ad hoc connections for %1)").arg(targetResolved.DisplayToken);
                        QStringList changedAdHocVisiblePorts;
                        if (targetResolved.IsBus()) {
                            const QStringList physicalPortNames =
                                designBehavior->GetPhysicalPortNamesForBusInterface(
                                    targetResolved.ComponentInstance,
                                    targetResolved.PortRef);

                            if (physicalPortNames.isEmpty()) {
                                emptyMessage = QString("(no physical ports in bus interface \"%1\")")
                                    .arg(targetResolved.PortRef);
                            }
                            else {
                                for (const QString& physicalPortName : physicalPortNames) {
                                    const QStringList deletedForPort = designBehavior->DeleteAdHocConnectionsForPort(
                                        targetResolved.ComponentInstance, physicalPortName);
                                    for (const QString& deletedName : deletedForPort) {
                                        if (!deletedNames.contains(deletedName)) {
                                            deletedNames.append(deletedName);
                                        }
                                    }
                                }

                                if (deletedNames.isEmpty()) {
                                    emptyMessage = QString("(no ad hoc connections for bus interface \"%1\")")
                                        .arg(targetResolved.PortRef);
                                }
                            }

                            if (!designBehavior->SetBusPhysicalPortsAdHocVisible(
                                    targetResolved.ComponentInstance,
                                    targetResolved.PortRef,
                                    false,
                                    changedAdHocVisiblePorts)) {
                                return {
                                    TCL_ERROR,
                                    QString("[ ERROR ] | IPXAct | curdesign adhoc_connection delete | Save error.\n"
                                        "    : Failed to update component port adHocVisible flags for bus interface \"%1\".")
                                        .arg(targetResolved.PortRef)
                                };
                            }
                        }
                        else {
                            deletedNames = designBehavior->DeleteAdHocConnectionsForPort(
                                targetResolved.ComponentInstance, targetResolved.PortRef);
                        }

                        if (!projectDesignHandler->writeModelToFile(design)) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection delete | Save error.\n"
                                    "    : writeModelToFile failed for design %1.")
                                    .arg(designVlnv.toDisplayString())
                            };
                        }

                        if (!targetResolved.IsBus()) {
                            return FormatAdHocDeleteResult(
                                targetResolved.DisplayToken,
                                deletedNames,
                                emptyMessage,
                                designVlnv);
                        }

                        QString resultText;
                        if (deletedNames.isEmpty()) {
                            resultText = QString("[ INFO ] | IPXAct | curdesign adhoc_connection delete %1\n"
                                "    %2\n")
                                .arg(targetResolved.DisplayToken, emptyMessage);
                        }
                        else {
                            resultText = QString("[ INFO ] | IPXAct | curdesign adhoc_connection delete %1\n"
                                "    deleted: %2 ad hoc connection(s)\n")
                                .arg(targetResolved.DisplayToken)
                                .arg(deletedNames.size());
                            for (const QString& deletedName : deletedNames) {
                                resultText += QStringLiteral("    [%1]\n").arg(deletedName);
                            }
                        }

                        if (changedAdHocVisiblePorts.isEmpty()) {
                            resultText += QStringLiteral("    adHocVisible updated: 0 port(s)\n");
                        }
                        else {
                            resultText += QStringLiteral("    adHocVisible updated: %1 port(s)\n")
                                .arg(changedAdHocVisiblePorts.size());
                            for (const QString& portName : changedAdHocVisiblePorts) {
                                resultText += QStringLiteral("    [port] %1 (true -> false)\n").arg(portName);
                            }
                        }
                        resultText += QStringLiteral("    saved design: %1").arg(designVlnv.toDisplayString());
                        return { TCL_OK, resultText };
                    }

                    QPair<int, QString> DeleteAdHocConnectionsBetweenPorts(
                        const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                        const VLNV& designVlnv,
                        const AdHocShowTarget& target0,
                        const AdHocShowTarget& target1)
                    {
                        if (!target0.HasPort() || !target1.HasPort()) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection delete | Argument error.\n"
                                    "    : Both arguments must use compInst/port form.\n"
                                    "    : Got \"%1\" and \"%2\".")
                                    .arg(target0.DisplayToken, target1.DisplayToken)
                            };
                        }

                        QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler;
                        QSharedPointer<AL_IPXACTModels::Design> design;
                        const QPair<int, QString> loadResult =
                            LoadWritableDesignForShow(modelMain, designVlnv, projectDesignHandler, design);
                        if (loadResult.first != TCL_OK) {
                            return loadResult;
                        }

                        const QPair<int, QString> instance0Result =
                            ValidateComponentInstanceExists(design, target0.ComponentInstance);
                        if (instance0Result.first != TCL_OK) {
                            return instance0Result;
                        }

                        const QPair<int, QString> instance1Result =
                            ValidateComponentInstanceExists(design, target1.ComponentInstance);
                        if (instance1Result.first != TCL_OK) {
                            return instance1Result;
                        }

                        const QString commandSummary = target0.DisplayToken + QLatin1Char(' ') + target1.DisplayToken;

                        const QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler =
                            (modelMain && modelMain->ModelProject())
                            ? modelMain->ModelProject()->GetProjectLibraryHandler()
                            : QSharedPointer<AL_AwmApi::ProjectLibraryHandler>();
                        const QSharedPointer<AL_Interface::BehaviorIPXactModels_Design> designBehavior =
                            AL_Behavior::IPXActModels::Factory::Design(projectLibraryHandler, projectDesignHandler, design);
                        const QStringList deletedNames = designBehavior->DeleteAdHocConnectionsBetweenPorts(
                            target0.ComponentInstance,
                            target0.PortRef,
                            target1.ComponentInstance,
                            target1.PortRef);

                        if (!projectDesignHandler->writeModelToFile(design)) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection delete | Save error.\n"
                                    "    : writeModelToFile failed for design %1.")
                                    .arg(designVlnv.toDisplayString())
                            };
                        }

                        return FormatAdHocDeleteResult(
                            commandSummary,
                            deletedNames,
                            QString("(no ad hoc connections between %1 and %2)")
                                .arg(target0.DisplayToken, target1.DisplayToken),
                            designVlnv);
                    }

                    bool TryParseOffPageArgument(const QString& text, bool& outOffPage)
                    {
                        const QString normalized = text.trimmed().toLower();
                        if (normalized == QStringLiteral("true")) {
                            outOffPage = true;
                            return true;
                        }
                        if (normalized == QStringLiteral("false")) {
                            outOffPage = false;
                            return true;
                        }
                        return false;
                    }

                    // Dash flag: empty / true / 1 => enabled; false / 0 => disabled. Added: 17.09.2026
                    bool TryParseDashFlag(const QString& text, bool& outEnabled)
                    {
                        const QString normalized = text.trimmed().toLower();
                        if (normalized.isEmpty()
                            || normalized == QStringLiteral("true")
                            || normalized == QStringLiteral("1")) {
                            outEnabled = true;
                            return true;
                        }
                        if (normalized == QStringLiteral("false")
                            || normalized == QStringLiteral("0")) {
                            outEnabled = false;
                            return true;
                        }
                        return false;
                    }

                    // Prefer -tN over -targetN when both set to the same value. Added: 17.09.2026
                    bool ResolveTargetDashToken(
                        QHash<QString, QString> const& values,
                        QString const& shortKey,
                        QString const& longKey,
                        QString& outToken,
                        QString& errorText)
                    {
                        const bool hasShort = values.contains(shortKey);
                        const bool hasLong = values.contains(longKey);
                        if (!hasShort && !hasLong) {
                            outToken.clear();
                            return true;
                        }

                        const QString shortToken = values.value(shortKey).trimmed();
                        const QString longToken = values.value(longKey).trimmed();
                        if (hasShort && hasLong
                            && shortToken.compare(longToken, Qt::CaseSensitive) != 0) {
                            errorText = QString(
                                "[ ERROR ] | IPXAct | curdesign adhoc_connection | Argument error.\n"
                                "    : Conflicting -%1= and -%2= values.")
                                .arg(shortKey, longKey);
                            return false;
                        }

                        outToken = hasShort ? shortToken : longToken;
                        return true;
                    }

                    QPair<int, QString> SetAdHocConnectionRouteOffPage(
                        const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                        const VLNV& designVlnv,
                        const QString& connectionName,
                        bool offPage)
                    {
                        if (!modelMain || !modelMain->ModelProject()) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Model error.\n"
                                    "    : ModelProject is not available.")
                            };
                        }

                        const QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler =
                            modelMain->ModelProject()->GetProjectDesignHandler();
                        if (!projectDesignHandler) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Model error.\n"
                                    "    : Project design handler is not available.")
                            };
                        }

                        if (!designVlnv.isValid()) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | VLNV error.\n"
                                    "    : Design VLNV is not valid.")
                            };
                        }

                        if (connectionName.isEmpty()) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Argument error.\n"
                                    "    : Connection name (connRef) must not be empty.")
                            };
                        }

                        const QSharedPointer<AL_IPXACTModels::Document> designDocument =
                            projectDesignHandler->getModel(designVlnv);
                        const QSharedPointer<AL_IPXACTModels::Design> design =
                            designDocument.dynamicCast<AL_IPXACTModels::Design>();
                        if (!design) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Design error.\n"
                                    "    : Could not load writable design model for %1.")
                                    .arg(designVlnv.toDisplayString())
                            };
                        }

                        const QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler =
                            (modelMain && modelMain->ModelProject())
                            ? modelMain->ModelProject()->GetProjectLibraryHandler()
                            : QSharedPointer<AL_AwmApi::ProjectLibraryHandler>();
                        const QSharedPointer<AL_Interface::BehaviorIPXactModels_Design> designBehavior =
                            AL_Behavior::IPXActModels::Factory::Design(projectLibraryHandler, projectDesignHandler, design);
                        if (!designBehavior->SetAdHocConnectionRouteOffPage(connectionName, offPage)) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Connection error.\n"
                                    "    : No ad hoc connection named \"%1\" in the focused design.")
                                    .arg(connectionName)
                            };
                        }

                        if (!projectDesignHandler->writeModelToFile(design)) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Save error.\n"
                                    "    : writeModelToFile failed for design %1.")
                                    .arg(designVlnv.toDisplayString())
                            };
                        }

                        const QString offPageText = offPage ? QStringLiteral("true") : QStringLiteral("false");
                        const QString resultText = QString("[ INFO ] | IPXAct | curdesign adhoc_connection route offpage %1 %2\n"
                            "    connRef: %2\n"
                            "    offPage: %1\n"
                            "    saved design: %3")
                            .arg(offPageText, connectionName, designVlnv.toDisplayString());

                        return { TCL_OK, resultText };
                    }

                    QPair<int, QString> SetAllAdHocConnectionRoutesOffPage(
                        const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                        const VLNV& designVlnv,
                        bool offPage)
                    {
                        if (!modelMain || !modelMain->ModelProject()) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Model error.\n"
                                    "    : ModelProject is not available.")
                            };
                        }

                        const QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler =
                            modelMain->ModelProject()->GetProjectDesignHandler();
                        if (!projectDesignHandler) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Model error.\n"
                                    "    : Project design handler is not available.")
                            };
                        }

                        if (!designVlnv.isValid()) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | VLNV error.\n"
                                    "    : Design VLNV is not valid.")
                            };
                        }

                        const QSharedPointer<AL_IPXACTModels::Document> designDocument =
                            projectDesignHandler->getModel(designVlnv);
                        const QSharedPointer<AL_IPXACTModels::Design> design =
                            designDocument.dynamicCast<AL_IPXACTModels::Design>();
                        if (!design) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Design error.\n"
                                    "    : Could not load writable design model for %1.")
                                    .arg(designVlnv.toDisplayString())
                            };
                        }

                        const QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler =
                            (modelMain && modelMain->ModelProject())
                            ? modelMain->ModelProject()->GetProjectLibraryHandler()
                            : QSharedPointer<AL_AwmApi::ProjectLibraryHandler>();
                        const QSharedPointer<AL_Interface::BehaviorIPXactModels_Design> designBehavior =
                            AL_Behavior::IPXActModels::Factory::Design(projectLibraryHandler, projectDesignHandler, design);
                        const int processedCount = designBehavior->SetAllAdHocConnectionRoutesOffPage(offPage);

                        if (!projectDesignHandler->writeModelToFile(design)) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Save error.\n"
                                    "    : writeModelToFile failed for design %1.")
                                    .arg(designVlnv.toDisplayString())
                            };
                        }

                        const QString offPageText = offPage ? QStringLiteral("true") : QStringLiteral("false");
                        if (processedCount == 0) {
                            return {
                                TCL_OK,
                                QString("[ INFO ] | IPXAct | curdesign adhoc_connection route offpage %1 all\n"
                                    "    (no ad hoc connections)\n"
                                    "    offPage: %1\n"
                                    "    saved design: %2")
                                    .arg(offPageText, designVlnv.toDisplayString())
                            };
                        }

                        const QString resultText = QString("[ INFO ] | IPXAct | curdesign adhoc_connection route offpage %1 all\n"
                            "    processed: %2 ad hoc connection(s)\n"
                            "    offPage: %1\n"
                            "    saved design: %3")
                            .arg(offPageText)
                            .arg(processedCount)
                            .arg(designVlnv.toDisplayString());

                        return { TCL_OK, resultText };
                    }

                    QPair<int, QString> SetAllAdHocConnectionRoutesOffPageRecursive(
                        const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                        const VLNV& designVlnv,
                        bool offPage)
                    {
                        if (!modelMain || !modelMain->ModelProject()) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Model error.\n"
                                    "    : ModelProject is not available.")
                            };
                        }

                        const QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler =
                            modelMain->ModelProject()->GetProjectDesignHandler();
                        if (!projectDesignHandler) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Model error.\n"
                                    "    : Project design handler is not available.")
                            };
                        }

                        if (!designVlnv.isValid()) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | VLNV error.\n"
                                    "    : Design VLNV is not valid.")
                            };
                        }

                        const QSharedPointer<AL_IPXACTModels::Document> designDocument =
                            projectDesignHandler->getModel(designVlnv);
                        const QSharedPointer<AL_IPXACTModels::Design> design =
                            designDocument.dynamicCast<AL_IPXACTModels::Design>();
                        if (!design) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Design error.\n"
                                    "    : Could not load writable design model for %1.")
                                    .arg(designVlnv.toDisplayString())
                            };
                        }

                        const QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler =
                            (modelMain && modelMain->ModelProject())
                            ? modelMain->ModelProject()->GetProjectLibraryHandler()
                            : QSharedPointer<AL_AwmApi::ProjectLibraryHandler>();
                        const QSharedPointer<AL_Interface::BehaviorIPXactModels_Design> designBehavior =
                            AL_Behavior::IPXActModels::Factory::Design(projectLibraryHandler, projectDesignHandler, design);

                        int designCount = 0;
                        const int processedCount =
                            designBehavior->SetAllAdHocConnectionRoutesOffPageRecursive(offPage, &designCount);
                        if (processedCount < 0) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Save error.\n"
                                    "    : Recursive offPage update or writeModelToFile failed.\n"
                                    "    : Some designs may already have been saved.")
                            };
                        }

                        const QString offPageText = offPage ? QStringLiteral("true") : QStringLiteral("false");
                        if (processedCount == 0) {
                            return {
                                TCL_OK,
                                QString("[ INFO ] | IPXAct | curdesign adhoc_connection route offpage %1 all -recurse\n"
                                    "    (no ad hoc connections)\n"
                                    "    designs processed: %2\n"
                                    "    offPage: %1\n"
                                    "    root design: %3")
                                    .arg(offPageText)
                                    .arg(designCount)
                                    .arg(designVlnv.toDisplayString())
                            };
                        }

                        const QString resultText = QString("[ INFO ] | IPXAct | curdesign adhoc_connection route offpage %1 all -recurse\n"
                            "    designs processed: %2\n"
                            "    ad hoc connections processed: %3\n"
                            "    offPage: %1\n"
                            "    root design: %4")
                            .arg(offPageText)
                            .arg(designCount)
                            .arg(processedCount)
                            .arg(designVlnv.toDisplayString());

                        return { TCL_OK, resultText };
                    }
                }

                IPXActCurDesign_adhoc_connection::IPXActCurDesign_adhoc_connection()
                {
                }

                IPXActCurDesign_adhoc_connection::IPXActCurDesign_adhoc_connection(
                    Tcl_Interp* tcl_Interp,
                    QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                QString IPXActCurDesign_adhoc_connection::Help()
                {
                // Changed: 05.10.2026 — Usage points at "help ipxact curdesign adhoc_connection" instead of "[help/?]".
                // Changed: 17.09.2026 — Linux-style Usage help.

                    return QStringLiteral(
                        "Usage:\n"
                        "  help ipxact curdesign adhoc_connection\n"
                        "  ipxact curdesign adhoc_connection show all\n"
                        "  ipxact curdesign adhoc_connection show <compInst>\n"
                        "  ipxact curdesign adhoc_connection show <compInst0> <compInst1>\n"
                        "  ipxact curdesign adhoc_connection show <compInst>/<port>\n"
                        "  ipxact curdesign adhoc_connection show <compInst>/<bus>\n"
                        "  ipxact curdesign adhoc_connection show <compInst0>/<port0> <compInst1>/<port1>\n"
                        "  ipxact curdesign adhoc_connection delete <compInst>/<port>\n"
                        "  ipxact curdesign adhoc_connection delete <compInst>/<bus>\n"
                        "  ipxact curdesign adhoc_connection delete <compInst0>/<port0> <compInst1>/<port1>\n"
                        "  ipxact curdesign adhoc_connection route offpage <true|false> <connectionName>\n"
                        "  ipxact curdesign adhoc_connection route offpage <true|false> all\n"
                        "  ipxact curdesign adhoc_connection route offpage <true|false> all -recurse\n"
                        "\n"
                        "List ad hoc connections in the current design.\n"
                        "\n"
                        "Commands:\n"
                        "  - ipxact curdesign adhoc_connection show all\n"
                        "  : Print all ipxact:adHocConnections in the focused design.\n"
                        "  : External: [name], external, componentRef/portRef, ...\n"
                        "  : Internal: [name], componentRef/portRef, ...\n"
                        "  - ipxact curdesign adhoc_connection show <compInst>\n"
                        "  : Print ad hoc connections that reference the component instance.\n"
                        "  - ipxact curdesign adhoc_connection show <compInst0> <compInst1>\n"
                        "  : Print connections whose internal references include both instances.\n"
                        "  : Example: ipxact curdesign adhoc_connection show u_CORTEXM3INTEGRATION_cm3 u_bus\n"
                        "  - ipxact curdesign adhoc_connection show <compInst>/<port>\n"
                        "  : Print connections that reference the physical port.\n"
                        "  : Example: ipxact curdesign adhoc_connection show u_CORTEXM3INTEGRATION_cm3/HADDRD\n"
                        "  - ipxact curdesign adhoc_connection show <compInst>/<bus>\n"
                        "  : If the suffix is a bus interface name, expand portMaps to physical ports and print all related connections.\n"
                        "  : Bus interface name takes precedence over a physical port with the same name.\n"
                        "  - ipxact curdesign adhoc_connection show <compInst0>/<port0> <compInst1>/<port1>\n"
                        "  : Print connections that reference both ports.\n"
                        "  : Example: ipxact curdesign adhoc_connection show u_CORTEXM3INTEGRATION_cm3/HADDRD u_bus/HADDR_m_cm3_data\n"
                        "  - ipxact curdesign adhoc_connection delete <compInst>/<port>\n"
                        "  : Delete all ad hoc connections that reference the port; saves the design file.\n"
                        "  : Example: ipxact curdesign adhoc_connection delete u_CORTEXM3INTEGRATION_cm3/HADDRD\n"
                        "  - ipxact curdesign adhoc_connection delete <compInst>/<bus>\n"
                        "  : If suffix is a bus interface name, expand portMaps to physical ports and delete all related ad hoc connections; saves the design file.\n"
                        "  : For all physical ports in the bus, force adHocVisible true -> false in component and save component model.\n"
                        "  : Bus interface name takes precedence over a physical port with the same name.\n"
                        "  - ipxact curdesign adhoc_connection delete <compInst0>/<port0> <compInst1>/<port1>\n"
                        "  : Delete ad hoc connections that reference both ports; saves the design file.\n"
                        "  : Example: ipxact curdesign adhoc_connection delete u_CORTEXM3INTEGRATION_cm3/HADDRD u_bus/HADDR_m_cm3_data\n"
                        "  - ipxact curdesign adhoc_connection route offpage <true|false> <connectionName>\n"
                        "  : Set kactus2:route kactus2:offPage for one connRef (ipxact:name / wire name).\n"
                        "  : Example: ipxact curdesign adhoc_connection route offpage true SWCLK_cm3\n"
                        "  - ipxact curdesign adhoc_connection route offpage <true|false> all\n"
                        "  : Set offPage for every ad hoc connection in the focused design; saves the file.\n"
                        "  : Example: ipxact curdesign adhoc_connection route offpage true all\n"
                        "  - ipxact curdesign adhoc_connection route offpage <true|false> all -recurse\n"
                        "  : Same as all, plus nested hierarchical child designs (component with design view).\n"
                        "  : Example: ipxact curdesign adhoc_connection route offpage true all -recurse\n"
                        "\n"
                        "Notes:\n"
                        "  - true/false must be specified explicitly.\n"
                        "  - \"all\" is reserved; use a connection name to target one connRef only.\n"
                        "  - -recurse applies only with \"all\".\n"
                        "  - Requires a focused DesignWidget or ComponentEditor tab (see \"help ipxact curdesign\").\n");
                }

                //-----
                // Function: IPXActCurDesign_adhoc_connection::Execute()
                // Changed: 17.09.2026 — Data args via ArgParse -key=value; verbs stay positional
                // (show/delete/route offpage). Targets use -t0/-t1 (aliases -target0/-target1);
                // route uses -offpage= / -conn= or -all= with optional -recurse=.
                //-----
                QPair<int, QString> IPXActCurDesign_adhoc_connection::Execute(int argc, const char* argv[])
                {
                    if (argc >= 4) {
                        const QString adhocSubCommand = QString::fromUtf8(argv[3]);
                        if (adhocSubCommand == QStringLiteral("help") || adhocSubCommand == QStringLiteral("?")) {
                            return { TCL_OK, Help() };
                        }
                    }

                    // Changed: 17.09.2026 — show: -all= or -t0=[-t1=] (target0/target1 aliases).
                    if (argc >= 4 && QString::fromUtf8(argv[3]) == QStringLiteral("show")) {
                        static QSet<QString> const allowedKeys = {
                            QStringLiteral("all"),
                            QStringLiteral("t0"),
                            QStringLiteral("t1"),
                            QStringLiteral("target0"),
                            QStringLiteral("target1"),
                        };
                        DashParseResult const dash =
                            ArgParse::ParseDashKeyValues(argc, argv, 4, allowedKeys);
                        if (!dash.Ok) {
                            return {
                                TCL_ERROR,
                                QStringLiteral("IPXAct | curdesign adhoc_connection show: %1")
                                    .arg(dash.Error)
                            };
                        }

                        bool wantAll = false;
                        if (dash.Values.contains(QStringLiteral("all"))) {
                            if (!TryParseDashFlag(dash.Values.value(QStringLiteral("all")), wantAll)) {
                                return {
                                    TCL_ERROR,
                                    QString(
                                        "[ ERROR ] | IPXAct | curdesign adhoc_connection show | Argument error.\n"
                                        "    : -all= must be empty, true/1, or false/0 (got \"%1\").")
                                        .arg(dash.Values.value(QStringLiteral("all")))
                                };
                            }
                        }

                        QString token0;
                        QString token1;
                        QString aliasError;
                        if (!ResolveTargetDashToken(
                                dash.Values,
                                QStringLiteral("t0"),
                                QStringLiteral("target0"),
                                token0,
                                aliasError)) {
                            return { TCL_ERROR, aliasError };
                        }
                        if (!ResolveTargetDashToken(
                                dash.Values,
                                QStringLiteral("t1"),
                                QStringLiteral("target1"),
                                token1,
                                aliasError)) {
                            return { TCL_ERROR, aliasError };
                        }

                        if (wantAll) {
                            if (!token0.isEmpty() || !token1.isEmpty()) {
                                return {
                                    TCL_ERROR,
                                    QString(
                                        "[ ERROR ] | IPXAct | curdesign adhoc_connection show | Argument error.\n"
                                        "    : \"show -all\" accepts no target arguments.")
                                };
                            }

                            QString resolveError;
                            CurDesignVlnvPair vlnvPair;
                            if (!ResolveCurDesignVlnvs(_ModelMain, vlnvPair, resolveError)) {
                                return { TCL_ERROR, resolveError };
                            }

                            return ShowAllAdHocConnections(_ModelMain, vlnvPair.DesignVlnv);
                        }

                        if (token0.isEmpty()) {
                            return {
                                TCL_ERROR,
                                QString(
                                    "[ ERROR ] | IPXAct | curdesign adhoc_connection show | Argument error.\n"
                                    "    : -all= or -t0= (alias -target0=) is required.\n"
                                    "    : Type \"help ipxact curdesign adhoc_connection\" to get command information.")
                            };
                        }

                        if (token1.isEmpty()
                            && (dash.Values.contains(QStringLiteral("t1"))
                                || dash.Values.contains(QStringLiteral("target1")))) {
                            return {
                                TCL_ERROR,
                                QString(
                                    "[ ERROR ] | IPXAct | curdesign adhoc_connection show | Argument error.\n"
                                    "    : -t1= / -target1= value must not be empty.")
                            };
                        }

                        AdHocShowTarget target0;
                        QString parseError;
                        if (!ParseAdHocShowTarget(token0, target0, parseError)) {
                            return { TCL_ERROR, parseError };
                        }

                        QString resolveError;
                        CurDesignVlnvPair vlnvPair;
                        if (!ResolveCurDesignVlnvs(_ModelMain, vlnvPair, resolveError)) {
                            return { TCL_ERROR, resolveError };
                        }

                        if (token1.isEmpty()) {
                            return ShowAdHocConnectionsFiltered(
                                _ModelMain, vlnvPair.DesignVlnv, target0, nullptr);
                        }

                        AdHocShowTarget target1;
                        if (!ParseAdHocShowTarget(token1, target1, parseError)) {
                            return { TCL_ERROR, parseError };
                        }

                        return ShowAdHocConnectionsFiltered(
                            _ModelMain, vlnvPair.DesignVlnv, target0, &target1);
                    }

                    // Changed: 17.09.2026 — delete: -t0= required; optional -t1= (target aliases).
                    if (argc >= 4 && QString::fromUtf8(argv[3]) == QStringLiteral("delete")) {
                        static QSet<QString> const allowedKeys = {
                            QStringLiteral("t0"),
                            QStringLiteral("t1"),
                            QStringLiteral("target0"),
                            QStringLiteral("target1"),
                        };
                        DashParseResult const dash =
                            ArgParse::ParseDashKeyValues(argc, argv, 4, allowedKeys);
                        if (!dash.Ok) {
                            return {
                                TCL_ERROR,
                                QStringLiteral("IPXAct | curdesign adhoc_connection delete: %1")
                                    .arg(dash.Error)
                            };
                        }

                        QString token0;
                        QString token1;
                        QString aliasError;
                        if (!ResolveTargetDashToken(
                                dash.Values,
                                QStringLiteral("t0"),
                                QStringLiteral("target0"),
                                token0,
                                aliasError)) {
                            return { TCL_ERROR, aliasError };
                        }
                        if (!ResolveTargetDashToken(
                                dash.Values,
                                QStringLiteral("t1"),
                                QStringLiteral("target1"),
                                token1,
                                aliasError)) {
                            return { TCL_ERROR, aliasError };
                        }

                        if (token0.isEmpty()) {
                            return {
                                TCL_ERROR,
                                QString(
                                    "[ ERROR ] | IPXAct | curdesign adhoc_connection delete | Argument error.\n"
                                    "    : -t0= (alias -target0=) is required.\n"
                                    "    : Type \"help ipxact curdesign adhoc_connection\" to get command information.")
                            };
                        }

                        if (token1.isEmpty()
                            && (dash.Values.contains(QStringLiteral("t1"))
                                || dash.Values.contains(QStringLiteral("target1")))) {
                            return {
                                TCL_ERROR,
                                QString(
                                    "[ ERROR ] | IPXAct | curdesign adhoc_connection delete | Argument error.\n"
                                    "    : -t1= / -target1= value must not be empty.")
                            };
                        }

                        AdHocShowTarget target0;
                        QString parseError;
                        if (!ParseAdHocShowTarget(token0, target0, parseError)) {
                            return { TCL_ERROR, parseError };
                        }

                        QString resolveError;
                        CurDesignVlnvPair vlnvPair;
                        if (!ResolveCurDesignVlnvs(_ModelMain, vlnvPair, resolveError)) {
                            return { TCL_ERROR, resolveError };
                        }

                        if (token1.isEmpty()) {
                            return DeleteAdHocConnectionsForPort(
                                _ModelMain, vlnvPair.DesignVlnv, target0);
                        }

                        AdHocShowTarget target1;
                        if (!ParseAdHocShowTarget(token1, target1, parseError)) {
                            return { TCL_ERROR, parseError };
                        }

                        return DeleteAdHocConnectionsBetweenPorts(
                            _ModelMain, vlnvPair.DesignVlnv, target0, target1);
                    }

                    // Changed: 17.09.2026 — route offpage: -offpage= + (-conn= | -all=) [-recurse=].
                    if (argc >= 5
                        && QString::fromUtf8(argv[3]) == QStringLiteral("route")
                        && QString::fromUtf8(argv[4]) == QStringLiteral("offpage")) {
                        static QSet<QString> const allowedKeys = {
                            QStringLiteral("offpage"),
                            QStringLiteral("conn"),
                            QStringLiteral("all"),
                            QStringLiteral("recurse"),
                        };
                        DashParseResult const dash =
                            ArgParse::ParseDashKeyValues(argc, argv, 5, allowedKeys);
                        if (!dash.Ok) {
                            return {
                                TCL_ERROR,
                                QStringLiteral(
                                    "IPXAct | curdesign adhoc_connection route offpage: %1")
                                    .arg(dash.Error)
                            };
                        }

                        const QString offPageToken =
                            dash.Values.value(QStringLiteral("offpage")).trimmed();
                        if (offPageToken.isEmpty()) {
                            return {
                                TCL_ERROR,
                                QString(
                                    "[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Argument error.\n"
                                    "    : -offpage=true|false is required.")
                            };
                        }

                        bool offPage = false;
                        if (!TryParseOffPageArgument(offPageToken, offPage)) {
                            return {
                                TCL_ERROR,
                                QString(
                                    "[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Argument error.\n"
                                    "    : offPage must be \"true\" or \"false\" (got \"%1\").")
                                    .arg(offPageToken)
                            };
                        }

                        bool wantAll = false;
                        if (dash.Values.contains(QStringLiteral("all"))) {
                            if (!TryParseDashFlag(dash.Values.value(QStringLiteral("all")), wantAll)) {
                                return {
                                    TCL_ERROR,
                                    QString(
                                        "[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Argument error.\n"
                                        "    : -all= must be empty, true/1, or false/0 (got \"%1\").")
                                        .arg(dash.Values.value(QStringLiteral("all")))
                                };
                            }
                        }

                        bool recurse = false;
                        if (dash.Values.contains(QStringLiteral("recurse"))) {
                            if (!TryParseDashFlag(
                                    dash.Values.value(QStringLiteral("recurse")), recurse)) {
                                return {
                                    TCL_ERROR,
                                    QString(
                                        "[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Argument error.\n"
                                        "    : -recurse= must be empty, true/1, or false/0 (got \"%1\").")
                                        .arg(dash.Values.value(QStringLiteral("recurse")))
                                };
                            }
                        }

                        const QString connectionTarget =
                            dash.Values.value(QStringLiteral("conn")).trimmed();
                        const bool hasConnKey = dash.Values.contains(QStringLiteral("conn"));

                        if (wantAll && (hasConnKey || !connectionTarget.isEmpty())) {
                            return {
                                TCL_ERROR,
                                QString(
                                    "[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Argument error.\n"
                                    "    : Use either -all= or -conn=, not both.")
                            };
                        }

                        if (!wantAll && connectionTarget.isEmpty()) {
                            return {
                                TCL_ERROR,
                                QString(
                                    "[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Argument error.\n"
                                    "    : -conn=name or -all= is required.")
                            };
                        }

                        if (recurse && !wantAll) {
                            return {
                                TCL_ERROR,
                                QString(
                                    "[ ERROR ] | IPXAct | curdesign adhoc_connection route offpage | Argument error.\n"
                                    "    : -recurse is only valid with -all.")
                            };
                        }

                        QString resolveError;
                        CurDesignVlnvPair vlnvPair;
                        if (!ResolveCurDesignVlnvs(_ModelMain, vlnvPair, resolveError)) {
                            return { TCL_ERROR, resolveError };
                        }

                        if (wantAll) {
                            if (recurse) {
                                return SetAllAdHocConnectionRoutesOffPageRecursive(
                                    _ModelMain, vlnvPair.DesignVlnv, offPage);
                            }

                            return SetAllAdHocConnectionRoutesOffPage(
                                _ModelMain, vlnvPair.DesignVlnv, offPage);
                        }

                        return SetAdHocConnectionRouteOffPage(
                            _ModelMain, vlnvPair.DesignVlnv, connectionTarget, offPage);
                    }

                    return {
                        TCL_ERROR,
                        QString("[ ERROR ] | IPXAct | curdesign adhoc_connection | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help ipxact curdesign adhoc_connection\" to get command information.")
                    };
                }
            }
        }
    }
}
