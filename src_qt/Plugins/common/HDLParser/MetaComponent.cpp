//-----------------------------------------------------------------------------
// File: MetaComponent.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Janne Virtanen
// Date: 03.02.2017
//
// Description:
// Class used to parse relevant information from IP-XACT component for HDL generation.
//-----------------------------------------------------------------------------
#include <KactusAPI/BuildOptions.h>
#include "MetaComponent.h"

#include <AL_Comm/Utils/DesignVerilogModuleName.h>

namespace AL_Plugins
{
    //-----------------------------------------------------------------------------
    // Function: MetaComponent::MetaComponent
    // Changed: 23.10.2026 — subplat0 and subplat1 module names are library_vlnvName.
    //-----------------------------------------------------------------------------
    MetaComponent::MetaComponent(MessageMediator* messages,
        QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::View> activeView) :
        messages_(messages),
        component_(component),
        activeView_(activeView),
        parameters_(new QList<QSharedPointer<AL_IPXACTModels::Parameter> >()),
        moduleParameters_(new QList<QSharedPointer<AL_IPXACTModels::Parameter> >()),
        metaParameters_(new QList<QSharedPointer<AL_IPXACTModels::Parameter> >()),
        ports_(new QMap<QString,QSharedPointer<MetaPort> >()),
        fileSets_(new QList<QSharedPointer<AL_IPXACTModels::FileSet> >()),
        moduleName_(),
        activeInstantiation_(),
        remapStates_(new QList<QSharedPointer<FormattedRemapState> >())
    {
        // Try to find a component instantiation for the view.
        if (activeView_)
        {
            activeInstantiation_ = AL_IPXACTModels::Search::findByName(activeView_->getComponentInstantiationRef(),
                *component_->getComponentInstantiations());

            if (activeInstantiation_)
            {
                // If there is a named component instantiation, its module name shall be used.
                moduleName_ = activeInstantiation_->getModuleName();
                parsesFileSets();
            }
        }

        if (moduleName_.isEmpty())
        {
            // If no module name is set, take the name from the VLNV of the component.
            moduleName_ = component_->getVlnv().getName();
        }

        // Changed: 23.10.2026 — Replace the resolved name for subplat0 and subplat1.
        // ForLibrary is empty for every other library, which keeps moduleName_.
        QString const subplatModuleName = AL_Comm::Utils::DesignVerilogModuleName::ForLibrary(
            component_->getVlnv().getLibrary(),
            component_->getVlnv().getName());
        if (!subplatModuleName.isEmpty())
        {
            moduleName_ = subplatModuleName;
        }

        // Must parse the parameters before can use them!
        parseParameters();
    }

    //-----------------------------------------------------------------------------
    // Function:  MetaComponent::formatComponent()
    //-----------------------------------------------------------------------------
    void MetaComponent::formatComponent()
    {
    #ifdef __AL_AWM_MODIFY__

        Q_ASSERT(false);

    #else
        // Initialize the parameter finders.
        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> parameterFinder(new AL_KactusAPI::MultipleParameterFinder());
        QSharedPointer<AL_KactusAPI::ComponentParameterFinder> componentFinder(new AL_KactusAPI::ComponentParameterFinder(component_));
        QSharedPointer<AL_KactusAPI::ListParameterFinder> moduleFinder(new AL_KactusAPI::ListParameterFinder());
        moduleFinder->setParameterList(getModuleParameters());
        parameterFinder->addFinder(componentFinder);
        parameterFinder->addFinder(moduleFinder);

        //! The formatter for expressions.
        AL_KactusAPI::ExpressionFormatter formatter(parameterFinder);

        formatParameters(formatter);
        formatPorts(formatter);
        parseRemapStates(formatter);

        parseMetaParameters();
    #endif
    }

    //-----------------------------------------------------------------------------
    // Function: MetaComponent::parseMetaParameters()
    //-----------------------------------------------------------------------------
    void MetaComponent::parseMetaParameters()
    {
        for (QSharedPointer<AL_IPXACTModels::Parameter> original : *getParameters())
        {
            metaParameters_->append(original);
        }

        for (QSharedPointer<AL_IPXACTModels::Parameter> original : *getModuleParameters())
        {
            Q_ASSERT(original);

            auto i = std::find_if(metaParameters_->begin(), metaParameters_->end(),
                [&original](QSharedPointer<AL_IPXACTModels::Parameter> parameter)
            { return original->getValue().contains(parameter->name()); });

            if (i != metaParameters_->end())
            {
                if (original->getValue().compare((*i)->name()) == 0)
                {
                    original->setValue((*i)->getValue());
                }

                metaParameters_->erase(i);
            }

            metaParameters_->append(original);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaComponent::parseParameters()
    //-----------------------------------------------------------------------------
    void MetaComponent::parseParameters()
    {
        // Copy all the component parameters for the original parameters.
        for (QSharedPointer<AL_IPXACTModels::Parameter> parameterOrig : *component_->getParameters())
        {       
            parameters_->append(QSharedPointer<AL_IPXACTModels::Parameter>(new AL_IPXACTModels::Parameter(*parameterOrig)));
        }

        // If there is an active component instantiation, take its module parameters as well.
        if (activeInstantiation_)
        {
            for (QSharedPointer<AL_IPXACTModels::ModuleParameter> parameterOrig : *activeInstantiation_->getModuleParameters())
            {
                moduleParameters_->append(QSharedPointer<AL_IPXACTModels::ModuleParameter>(new AL_IPXACTModels::ModuleParameter(*parameterOrig)));
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaComponent::formatParameters()
    //-----------------------------------------------------------------------------
    void MetaComponent::formatParameters(AL_KactusAPI::ExpressionFormatter const& formatter)
    {
        sortParameters(parameters_);
        for (QSharedPointer<AL_IPXACTModels::Parameter> parameter : *parameters_)
        {
            parameter->setValue(formatter.formatReferringExpression(parameter->getValue()));
        }

        sortParameters(moduleParameters_);
        for (QSharedPointer<AL_IPXACTModels::Parameter> moduleParameter : *moduleParameters_)
        {
            moduleParameter->setValue(formatter.formatReferringExpression(moduleParameter->getValue()));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaComponent::sortParameters()
    //-----------------------------------------------------------------------------
    void MetaComponent::sortParameters(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > sortParameters)
    {

        // Go through existing ones on the instance.
        foreach (QSharedPointer<AL_IPXACTModels::Parameter> current, *sortParameters)
        {
            // The value of the inspected parameter.
            QString currentValue = current->getValue();
            QString currentId = current->getValueId();

            // The start position for the second pass.
            auto startPosition = std::find_if(sortParameters->begin(), sortParameters->end(),
                [&currentValue](QSharedPointer<AL_IPXACTModels::Parameter> referenced) { return currentValue.contains(
                    referenced->getValueId()); });

            // If none found, next search starts from the beginning.
            if (startPosition == sortParameters->end())
            {
                startPosition = sortParameters->begin();
            }

            auto firstReferencing = std::find_if(startPosition, sortParameters->end(),
                [&currentId](QSharedPointer<AL_IPXACTModels::Parameter> referencing){ return referencing->getValue().contains(
                    currentId); });

            // Move to end of the list, unless referencing parameter is found.
            int target = sortParameters->size();
            if (firstReferencing != sortParameters->end())
            {
                target = sortParameters->indexOf(*firstReferencing);

                if (target > sortParameters->indexOf(current))
                {
                    --target;
                }
            }

            sortParameters->removeOne(current);
            sortParameters->insert(target, current);
        }

    //    std::sort(sortParameters->begin(), sortParameters->end(),
    //              [](QSharedPointer<AL_IPXACTModels::Parameter>& currentParameter, QSharedPointer<AL_IPXACTModels::Parameter>& nextParameter)
    //    {
    //        if (nextParameter->getValue().contains(currentParameter->getValueId()))
    //        {
    //            return true;
    //        }

    //        if (currentParameter->getValue().contains(nextParameter->getValueId()))
    //        {
    //            return false;
    //        }
    //        return currentParameter->name() < nextParameter->name();
    //    });
    }

    //-----------------------------------------------------------------------------
    // Function: MetaComponent::parsesFileSets()
    //-----------------------------------------------------------------------------
    void MetaComponent::parsesFileSets()
    {
        for (QString const& fileSetRef : *activeInstantiation_->getFileSetReferences())
        {
            QSharedPointer<AL_IPXACTModels::FileSet> fileSet = component_->getFileSet(fileSetRef);
            if (fileSet)
            {
                fileSets_->append(fileSet);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaComponent::formatPorts()
    //-----------------------------------------------------------------------------
    void MetaComponent::formatPorts(AL_KactusAPI::ExpressionFormatter const& formatter)
    {
        for (QSharedPointer<AL_IPXACTModels::Port> cport : *component_->getPorts())
        {
            QSharedPointer<MetaPort> mPort(new MetaPort);
            mPort->port_ = cport;
            mPort->arrayBounds_.first = "";
            mPort->arrayBounds_.second = "";
            mPort->width_ = "";
            mPort->vectorBounds_.first = formatter.formatReferringExpression(cport->getLeftBound());
            mPort->vectorBounds_.second = formatter.formatReferringExpression(cport->getRightBound());
            mPort->isWire_ = false;
            mPort->isTransactional_ = false;

            if (cport->getWire())
            {
                mPort->isWire_ = true;
                mPort->arrayBounds_.first = formatter.formatReferringExpression(cport->getArrayLeft());
                mPort->arrayBounds_.second = formatter.formatReferringExpression(cport->getArrayRight());
            }
            else if (cport->getTransactional())
            {
                mPort->isTransactional_ = true;
                mPort->width_ = formatter.formatReferringExpression(cport->getTransactional()->getBusWidth());
            }

            ports_->insert(cport->name(), mPort);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaComponent::parseRemapStates
    //-----------------------------------------------------------------------------
    void MetaComponent::parseRemapStates(AL_KactusAPI::ExpressionFormatter const& formatter)
    {
        for (QSharedPointer<AL_IPXACTModels::RemapState> currentState : *component_->getRemapStates())
        {
            QSharedPointer<FormattedRemapState> remapState(new FormattedRemapState);
            remapState->state_ = currentState;
            remapStates_->append(remapState);

            // Each port referred by the state must be listed.
            for (QSharedPointer<AL_IPXACTModels::RemapPort> remapPort : *currentState->getRemapPorts())
            {
                // Pick the port name, and the value needed for it to remap state become effective.
                QSharedPointer<QPair<QSharedPointer<AL_IPXACTModels::Port>,QString> > parsedPort
                    (new QPair<QSharedPointer<AL_IPXACTModels::Port>, QString>);
                parsedPort->first = component_->getPort(remapPort->getPortNameRef());
                parsedPort->second = formatter.formatReferringExpression(remapPort->getValue());

                remapState->ports_.append(parsedPort);
            }
        }
    }

} // namespace AL_Plugins
