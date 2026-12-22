#include <KactusAPI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

//-----------------------------------------------------------------------------
// File: AbstractionTypeValidator.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 19.01.2018
//
// Description:
// Validator for the ipxact:abstractionType.
//-----------------------------------------------------------------------------


#include "AbstractionTypeValidator.h"

namespace
{
    namespace Local
    {
        //-----
        // Function: Local::LogicalMappedArea()
        // Date: 22.12.2026
        // Fills the mapped logical span from PortMapValidator. An omitted range
        // uses the abstraction width, so overlap checks see 0..(width-1).
        //-----
        void LogicalMappedArea(
            QSharedPointer<AL_KactusAPI::Validator::PortMapValidator> const& portMapValidator,
            QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> const& logicalPort,
            qint64& areaBegin,
            qint64& areaEnd)
        {
            areaBegin = 0;
            areaEnd = 0;
            if (portMapValidator.isNull() || logicalPort.isNull())
            {
                return;
            }

            quint64 resolvedLeft = 0;
            quint64 resolvedRight = 0;
            if (!portMapValidator->ResolveMappedLogicalBounds(logicalPort, resolvedLeft, resolvedRight))
            {
                return;
            }

            areaBegin = static_cast<qint64>(qMin(resolvedLeft, resolvedRight));
            areaEnd = static_cast<qint64>(qMax(resolvedLeft, resolvedRight));
        }
    }
}

namespace AL_KactusAPI
{
namespace Validator
{

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::AbstractionTypeValidator()
    //-----------------------------------------------------------------------------
    AbstractionTypeValidator::AbstractionTypeValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::View> > > views, QSharedPointer<PortMapValidator> portMapValidator,
        AL_KactusAPI::LibraryInterface* library):
    library_(library),
    availableViews_(views),
    portMapValidator_(portMapValidator),
    expressionParser_(expressionParser)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::~AbstractionTypeValidator()
    //-----------------------------------------------------------------------------
    AbstractionTypeValidator::~AbstractionTypeValidator()
    {
        library_ = nullptr;
        availableViews_ = nullptr;
        expressionParser_ = nullptr;
        portMapValidator_ = nullptr;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::changeComponent()
    //-----------------------------------------------------------------------------
    void AbstractionTypeValidator::changeComponent(QSharedPointer<AL_IPXACTModels::Component> newComponent,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::View>>> newViews,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port>>> newPorts)
    {
        _CurrentComponent = newComponent;
        availableViews_ = newViews;
        portMapValidator_->componentChanged(newComponent, newPorts);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::getPortMapValidator()
    //-----------------------------------------------------------------------------
    QSharedPointer<PortMapValidator> AbstractionTypeValidator::getPortMapValidator() const
    {
        return portMapValidator_;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::UpdateErrorLogContext()
    // Date: 05.06.2026
    //-----------------------------------------------------------------------------
    void AbstractionTypeValidator::UpdateErrorLogContext(QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction,
        QSharedPointer<AL_IPXACTModels::BusInterface> containingBus) const
    {
        _ContainingBusName = containingBus ? containingBus->name() : QString();
        _AbsDefVlnv = (abstraction && abstraction->getAbstractionRef())
            ? abstraction->getAbstractionRef()->toString()
            : QString();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::LogAbstractionTypeError()
    // Changed: 04.11.2026 — Project Design handler logs use Validator_AbstractionType_ProjectDesign.
    // Date: 05.06.2026
    //-----------------------------------------------------------------------------
    void AbstractionTypeValidator::LogAbstractionTypeError(QString const& description, QString const& logicalPortName) const
    {
        if (!library_)
        {
            return;
        }

        const QString compVlnv = _CurrentComponent
            ? _CurrentComponent->getVlnv().toString()
            : QStringLiteral("unknown");

        const QString msg = QStringLiteral("%1  comp=[%2] busIF=[%3,%4,%5]")
            .arg(description,
                compVlnv,
                _ContainingBusName,
                _AbsDefVlnv,
                logicalPortName);

        // Changed: 04.11.2026 — Design_ProjectDesign is no longer tagged as Project Library.
        EWorkType workType;
        if (library_->AL_WorkType() == EWorkType::Design_GlobalLibaray)
        {
            workType = EWorkType::Validator_AbstractionType_GlobalLibrary;
        }
        else if (library_->AL_WorkType() == EWorkType::Design_ProjectDesign)
        {
            workType = EWorkType::Validator_AbstractionType_ProjectDesign;
        }
        else
        {
            workType = EWorkType::Validator_AbstractionType_ProjectLibrary;
        }

        emit AwmSignal::GetInst()->signalLogWork(workType, ELogType::Error, msg);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::validate()
    //-----------------------------------------------------------------------------
    bool AbstractionTypeValidator::validate(QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType> > > abstractionList,
        QSharedPointer<AL_IPXACTModels::BusInterface> containingBus) const
    {
    #ifdef __AL_AWM_MODIFY__
        UpdateErrorLogContext(abstraction, containingBus);
    #endif

        return hasValidAbstractionReference(abstraction) &&
            hasValidViewReferences(abstraction, abstractionList) &&
            hasValidPortMaps(abstraction, containingBus);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::hasValidAbstractionReference()
    //-----------------------------------------------------------------------------
    bool AbstractionTypeValidator::hasValidAbstractionReference(QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction) const
    {
    #ifdef __AL_AWM_MODIFY__

        bool bflag;

        QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> configVlnvRef = abstraction->getAbstractionRef();
        if (configVlnvRef == nullptr) {
            LogAbstractionTypeError(
                QObject::tr("Abstraction reference must be set for each abstraction type within bus interface %1.")
                    .arg(_ContainingBusName));
            return false;
        }

        bflag = library_->getDocumentType(*abstraction->getAbstractionRef()) == VLNV::ABSTRACTIONDEFINITION;
    
        if (!bflag) {
            LogAbstractionTypeError(
                QObject::tr("Invalid abstraction reference set within bus interface %1.")
                    .arg(_ContainingBusName));
        }
    

        return bflag;

    #else
        return abstraction->getAbstractionRef() &&
            library_->getDocumentType(*abstraction->getAbstractionRef()) == VLNV::ABSTRACTIONDEFINITION;
    #endif
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::hasValidViewReferences()
    //-----------------------------------------------------------------------------
    bool AbstractionTypeValidator::hasValidViewReferences(QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType> > > abstractionList) const
    {
    #ifdef __AL_AWM_MODIFY__

        bool bflag = true;

        if (abstraction->getViewReferences()->isEmpty() && abstractionList->size() > 1)
        {
            bflag = false;
        }
        else if (abstraction->getViewReferences()->count() == 1)
        {
            QString view = abstraction->getViewReferences()->first();
            bflag = ( view.isEmpty() || referencedViewIsValid(view, abstractionList) );
        }
        if (abstraction && abstraction->getViewReferences()->size() == 1)
        {
            QString view = abstraction->getViewReferences()->first();
            bflag = ( view.isEmpty() || referencedViewIsValid(view, abstractionList) );
        }
        else
        {
            for (int i = 0; i < abstraction->getViewReferences()->size(); ++i)
            {
                QString view = abstraction->getViewReferences()->at(i);
                if (referencedViewIsValid(view, abstractionList) == false)
                {
                    bflag = false;
                    break;
                }
            }
        }

        if (!bflag) {
            LogAbstractionTypeError(
                QObject::tr("Invalid view reference(s) in abstraction type within bus interface %1.")
                    .arg(_ContainingBusName));
        }

        return bflag;

    #else
        if (abstraction->getViewReferences()->isEmpty() && abstractionList->size() > 1)
        {
            return false;
        }
        else if (abstraction->getViewReferences()->count() == 1)
        {
            QString view = abstraction->getViewReferences()->first();
            return view.isEmpty() ||referencedViewIsValid(view, abstractionList);
        }
        if (abstraction && abstraction->getViewReferences()->size()== 1)
        {
            QString view = abstraction->getViewReferences()->first();
            return view.isEmpty() || referencedViewIsValid(view, abstractionList);
        }
        else
        {
            for (int i = 0; i < abstraction->getViewReferences()->size(); ++i)
            {
                QString view = abstraction->getViewReferences()->at(i);
                if (referencedViewIsValid(view, abstractionList) == false)
                {
                    return false;
                }
            }
        }

        return true;
    #endif
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::referencedViewIsValid()
    //-----------------------------------------------------------------------------
    bool AbstractionTypeValidator::referencedViewIsValid(QString const& viewReference,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType> > > abstractionList) const
    {
        return !viewReference.isEmpty() && referencedViewExists(viewReference) &&
            viewIsReferencedOnce(viewReference, abstractionList);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::referencedViewExists()
    //-----------------------------------------------------------------------------
    bool AbstractionTypeValidator::referencedViewExists(QString const& viewReference) const
    {
        for (QSharedPointer<AL_IPXACTModels::View> const& view : *availableViews_)
        {
            if (view->name().compare(viewReference) == 0)
            {
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::viewIsReferencedOnce()
    //-----------------------------------------------------------------------------
    bool AbstractionTypeValidator::viewIsReferencedOnce(QString const& viewReference,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType> > > abstractionList) const
    {
        for (QSharedPointer<AL_IPXACTModels::AbstractionType> const& abstraction : *abstractionList)
        {
            for (QString const& abstractionView  : *abstraction->getViewReferences())
            {
                if (abstractionView != viewReference && abstractionView.compare(viewReference) == 0)
                {
                    return false;
                }
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::hasValidPortMaps()
    //-----------------------------------------------------------------------------
    bool AbstractionTypeValidator::hasValidPortMaps(QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction,
        QSharedPointer<AL_IPXACTModels::BusInterface> containingBus) const
    {
    #ifdef __AL_AWM_MODIFY__

        Q_ASSERT(portMapValidator_ != nullptr);


        if (abstraction->getAbstractionRef())
        {
            QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> abstractionDefinition =
                getAbstractionDefinition(abstraction->getAbstractionRef());

            if (!requiredPortAbstractionsAreMapped(containingBus, abstractionDefinition, abstraction->getPortMaps(), true))
            {
                return false;
            }
            else if (!abstraction->getPortMaps()->isEmpty())
            {
                portMapValidator_->busInterfaceChanged(
                    abstraction->getAbstractionRef(), containingBus->getInterfaceMode(), containingBus->getSystem());

                // 05.06.2026: Register bus name before port map validation (validator session context).
                portMapValidator_->ContainingBusNameChanged(containingBus->name());

                MemoryReserve reservedArea;
                for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *abstraction->getPortMaps())
                {
                    QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort = portMap->getLogicalPort();

                    if (abstractionDefinition && logicalPort &&
                        !logicalPortHasValidPresence(abstractionDefinition, logicalPort->name_,containingBus->getInterfaceMode(), containingBus->getSystem()))
                    {
                        LogAbstractionTypeError(
                            QObject::tr("Logical port %1 with presence 'ILLEGAL' mapped within bus interface %2.")
                                .arg(logicalPort->name_)
                                .arg(_ContainingBusName),
                            logicalPort->name_);
                        return false;
                    }

                    // 05.06.2026: validate(portMap) reads bus/abstraction context from PortMapValidator state.
                    if (!portMapValidator_->validate(portMap))
                    {
                        return false;
                    }

                    // Changed: 22.12.2026 — Overlap uses the resolved logical span,
                    // including the default width when the port map omits a range.
                    qint64 logicalAreaBegin = 0;
                    qint64 LogicalAreaEnd = 0;
                    Local::LogicalMappedArea(
                        portMapValidator_, logicalPort, logicalAreaBegin, LogicalAreaEnd);

                    reservedArea.addArea(logicalPort->name_, logicalAreaBegin, LogicalAreaEnd);
                }

                bool bflag = !reservedArea.hasIdDependantOverlap();
                if (!bflag) {
                    LogAbstractionTypeError(
                        QObject::tr("Overlapping logical port ranges in abstraction type within bus interface %1.")
                            .arg(_ContainingBusName));
                }
                return bflag;
            }
        }

        return true;

    #else
        if (abstraction->getAbstractionRef())
        {
            QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> abstractionDefinition =
                getAbstractionDefinition(abstraction->getAbstractionRef());

            if (!requiredPortAbstractionsAreMapped(containingBus, abstractionDefinition, abstraction->getPortMaps()))
            {
                return false;
            }
            else if (!abstraction->getPortMaps()->isEmpty())
            {
                portMapValidator_->busInterfaceChanged(
                    abstraction->getAbstractionRef(), containingBus->getInterfaceMode(), containingBus->getSystem());

                // 05.06.2026: Register bus name before port map validation (validator session context).
                portMapValidator_->ContainingBusNameChanged(containingBus->name());

                MemoryReserve reservedArea;
                for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *abstraction->getPortMaps())
                {
                    QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort = portMap->getLogicalPort();
                    if (abstractionDefinition && logicalPort &&
                        !logicalPortHasValidPresence(abstractionDefinition, logicalPort->name_,
                        containingBus->getInterfaceMode(), containingBus->getSystem()))
                    {
                        return false;
                    }

                    if (!portMapValidator_->validate(portMap))
                    {
                        return false;
                    }

                    // Changed: 22.12.2026 — Overlap uses the resolved logical span,
                    // including the default width when the port map omits a range.
                    qint64 logicalAreaBegin = 0;
                    qint64 LogicalAreaEnd = 0;
                    Local::LogicalMappedArea(
                        portMapValidator_, logicalPort, logicalAreaBegin, LogicalAreaEnd);

                    reservedArea.addArea(logicalPort->name_, logicalAreaBegin, LogicalAreaEnd);
                }

                return !reservedArea.hasIdDependantOverlap();
            }
        }

        return true;
    #endif
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::getAbstractionDefinition()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> AbstractionTypeValidator::getAbstractionDefinition(
        QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> abstractionReference) const
    {
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> abstractionDefinition;

        if (abstractionReference)
        {
            abstractionDefinition = library_->getModelReadOnly<AL_IPXACTModels::AbstractionDefinition>(*abstractionReference);
        }

        return abstractionDefinition;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::requiredPortAbstractionsAreMapped()
    //-----------------------------------------------------------------------------
    bool AbstractionTypeValidator::requiredPortAbstractionsAreMapped(QSharedPointer<AL_IPXACTModels::BusInterface> containingBus,
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> abstractionDefinition,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap> > > portMaps,
        bool logErrors) const
    {
        //ALOGD("containingBus->name()=" << containingBus->name());
        //ALOGD("abstractionDefinition.vlnv=" << abstractionDefinition->getVlnv().toString());

        if (abstractionDefinition && abstractionDefinition->getLogicalPorts())
        {
            for (QSharedPointer<AL_IPXACTModels::PortAbstraction> logicalPort : *abstractionDefinition->getLogicalPorts())
            {
                if (logicalPort->hasMode(containingBus->getInterfaceMode(), containingBus->getSystem()) &&
                    logicalPort->getPresence(
                    containingBus->getInterfaceMode(), containingBus->getSystem()) == AL_IPXACTModels::PresenceTypes::REQUIRED &&
                    !logicalPortHasReferencingPortMaps(logicalPort->name(), portMaps))
                {

                    QString msg;
                    if (_CurrentComponent != nullptr) {
                        msg = QObject::tr("Logical port %1 of %2 with presence 'REQUIRED' is not mapped within %3  in %4")
                            .arg(logicalPort->name()).arg(abstractionDefinition->getVlnv().toString())
                            .arg(containingBus->name())
                            .arg(_CurrentComponent->getVlnv().toString());
                    }
                    else {
                        msg = QObject::tr("Logical port %1 of %2 with presence 'REQUIRED' is not mapped within %3")
                            .arg(logicalPort->name()).arg(abstractionDefinition->getVlnv().toString())
                            .arg(containingBus->name());
                    }
                    

                    if (logErrors)
                    {
                        LogAbstractionTypeError(msg, logicalPort->name());
                    }
                    return false;
                }
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypesValidator::logicalPortHasReferencingPortMaps()
    //-----------------------------------------------------------------------------
    bool AbstractionTypeValidator::logicalPortHasReferencingPortMaps(QString const& portName,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap> > > portMaps) const
    {
        for (QSharedPointer<AL_IPXACTModels::PortMap> currentMap : *portMaps)
        {
            if (currentMap->getLogicalPort() && currentMap->getLogicalPort()->name_ == portName)
            {
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypesValidator::logicalPortHasValidPresence()
    //-----------------------------------------------------------------------------
    bool AbstractionTypeValidator::logicalPortHasValidPresence(
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> abstractionDefinition, QString const& logicalPortName,
        General::InterfaceMode mode, QString const& systemGroup) const
    {
        QSharedPointer<AL_IPXACTModels::PortAbstraction> logicalPort = getLogicalPort(logicalPortName, abstractionDefinition);

        if (logicalPort && logicalPort->getPresence(mode, systemGroup) == AL_IPXACTModels::PresenceTypes::ILLEGAL)
        {
            return false;
        }

        return true;
    }


    //-----------------------------------------------------------------------------
    // Function: AbstractionTypesValidator::getLogicalPort()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::PortAbstraction> AbstractionTypeValidator::getLogicalPort(QString const& portName,
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> abstractionDefinition) const
    {
        if (abstractionDefinition)
        {
            for (QSharedPointer<AL_IPXACTModels::PortAbstraction> const& definitionPort : *abstractionDefinition->getLogicalPorts())
            {
                if (portName == definitionPort->getLogicalName())
                {
                    return definitionPort;
                }
            }
        }

        return QSharedPointer<AL_IPXACTModels::PortAbstraction>();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::findErrorsIn()
    //-----------------------------------------------------------------------------
    void AbstractionTypeValidator::findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType> > > abstractionList,
        QSharedPointer<AL_IPXACTModels::BusInterface> containingBus, QString const& context) const
    {
        findErrorsInReferencedViews(errors, abstraction, abstractionList, context);
        findErrorsInAbstractionReference(errors, abstraction, context);

        QString portMapContext = QObject::tr("%1 %2")
            .arg(General::interfaceMode2Str(containingBus->getInterfaceMode())).arg(context);

        findErrorsInPortMaps(errors, abstraction, containingBus, portMapContext);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::findErrorsInReferencedViews()
    //-----------------------------------------------------------------------------
    void AbstractionTypeValidator::findErrorsInReferencedViews(QVector<QString>& errors,
        QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType> > > abstractionList, QString const& context) const
    {
        if (abstraction->getViewReferences()->isEmpty() && abstractionList->size() > 1)
        {
            QString newError = QObject::tr(
                "Abstraction with no view references should be the only abstraction definition in %1").arg(context);
            if (!errors.contains(newError))
            {
                errors.append(newError);
            }
        }
        else
        {
            for (QString const& abstractionView : *abstraction->getViewReferences())
            {
                if (!referencedViewExists(abstractionView))
                {
                    QString newError = QObject::tr("Invalid view reference %1 set for abstraction type in %2")
                        .arg(abstractionView).arg(context);
                    if (!errors.contains(newError))
                    {
                        errors.append(newError);
                    }
                }
                if (!viewIsReferencedOnce(abstractionView, abstractionList))
                {
                    QString newError =
                        QObject::tr("View %1 has been referenced multiple times in abstraction types in %2")
                        .arg(abstractionView).arg(context);
                    if (!errors.contains(newError))
                    {
                        errors.append(newError);
                    }
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::findErrorsInAbstractionReference()
    //-----------------------------------------------------------------------------
    void AbstractionTypeValidator::findErrorsInAbstractionReference(QVector<QString>& errors,
        QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction, QString const& context) const
    {
        if (!abstraction->getAbstractionRef())
        {
            errors.append(QObject::tr("Abstraction reference must be set for each abstraction type in %1")
                .arg(context));
        }
        else
        {
            if (!library_->contains(*abstraction->getAbstractionRef().data()))
            {
                errors.append(QObject::tr("Abstraction reference %1 set for %2 could not be found in the library")
                    .arg(abstraction->getAbstractionRef()->toString()).arg(context));
            }
            if (library_->getDocumentType(*abstraction->getAbstractionRef()) != VLNV::ABSTRACTIONDEFINITION)
            {
                errors.append(QObject::tr("Invalid abstraction reference set within %1").arg(context));
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::findErrorsInPortMaps()
    //-----------------------------------------------------------------------------
    void AbstractionTypeValidator::findErrorsInPortMaps(QVector<QString>& errors,
        QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction, QSharedPointer<AL_IPXACTModels::BusInterface> containingBus,
        QString const& context) const
    {
        if (abstraction && abstraction->getAbstractionRef())
        {
            QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> abstractionDefinition =
                getAbstractionDefinition(abstraction->getAbstractionRef());

            if (!requiredPortAbstractionsAreMapped(containingBus, abstractionDefinition, abstraction->getPortMaps()))
            {
                findErrorsInRequiredPortAbstractions(
                    errors, context, containingBus, abstractionDefinition, abstraction->getPortMaps());
            }

            if (!abstraction->getPortMaps()->isEmpty())
            {
                portMapValidator_->busInterfaceChanged(
                    abstraction->getAbstractionRef(), containingBus->getInterfaceMode(), containingBus->getSystem());

                // 05.06.2026: Register bus name before port map error collection (validator session context).
                portMapValidator_->ContainingBusNameChanged(containingBus->name());

                QStringList portNames;

                MemoryReserve logicalReservedArea;

                for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *abstraction->getPortMaps())
                {
                    QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort = portMap->getLogicalPort();
                    if (abstractionDefinition && logicalPort &&
                        !logicalPortHasValidPresence(abstractionDefinition, logicalPort->name_,
                        containingBus->getInterfaceMode(), containingBus->getSystem()) &&
                        !portNames.contains(logicalPort->name_))
                    {
                        errors.append(QObject::tr("Logical port %1 with presence 'ILLEGAL' mapped within %2.")
                            .arg(logicalPort->name_)
                            .arg(context));

                        portNames.append(logicalPort->name_);
                    }

                    // 05.06.2026: findErrorsIn reads bus/abstraction context from PortMapValidator state.
                    portMapValidator_->findErrorsIn(errors, portMap, context);

                    if (logicalPort)
                    {
                        // Changed: 22.12.2026 — Overlap uses the resolved logical span,
                        // including the default width when the port map omits a range.
                        qint64 logicalAreaBegin = 0;
                        qint64 LogicalAreaEnd = 0;
                        Local::LogicalMappedArea(
                            portMapValidator_, logicalPort, logicalAreaBegin, LogicalAreaEnd);

                        logicalReservedArea.addArea(logicalPort->name_, logicalAreaBegin, LogicalAreaEnd);
                    }
                }
                logicalReservedArea.findErrorsInIdDependantOverlap(errors, QLatin1String("logical port"), context);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypeValidator::findErrorsInRequiredPortAbstractions()
    //-----------------------------------------------------------------------------
    void AbstractionTypeValidator::findErrorsInRequiredPortAbstractions(QVector<QString>& errors,
        QString const& context, QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> abstractionDefinition,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap> > > portMaps) const
    {
        if (!requiredPortAbstractionsAreMapped(busInterface, abstractionDefinition, portMaps))
        {
            for (QSharedPointer<AL_IPXACTModels::PortAbstraction> const& logicalPort : *abstractionDefinition->getLogicalPorts())
            {
                if (logicalPort->hasMode(busInterface->getInterfaceMode(), busInterface->getSystem()) &&
                    logicalPort->getPresence(busInterface->getInterfaceMode(), busInterface->getSystem())
                    == AL_IPXACTModels::PresenceTypes::REQUIRED && !logicalPortHasReferencingPortMaps(logicalPort->name(), portMaps))
                {
                    errors.append(QObject::tr("Logical port %1 with presence 'REQUIRED' is not mapped within %2.")
                        .arg(logicalPort->name())
                        .arg(context));
                }
            }
        }
    }


} // namespace Validator
} // namespace AL_KactusAPI
