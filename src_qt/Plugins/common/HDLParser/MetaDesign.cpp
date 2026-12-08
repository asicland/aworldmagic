//-----------------------------------------------------------------------------
// File: MetaDesign.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Janne Virtanen
// Date: 11.01.2017
//
// Description:
// An instantiated design with all its parameters, instances, and interconnections parsed.
//-----------------------------------------------------------------------------

#include <KactusAPI/BuildOptions.h>
#include <KactusAPI/MessageMediator.h>
#include "MetaDesign.h"

#include <Plugins/VerilogImport/VerilogSyntax.h>

namespace
{
    //-----
    // Function: ArrayIndexSuffix()
    // Date: 28.11.2026
    // Ad-hoc partSelect indices are already literals such as 0. Each one is one bracket.
    //-----
    QString ArrayIndexSuffix(QSharedPointer<AL_IPXACTModels::PartSelect> partSelect)
    {
        if (!partSelect || !partSelect->getIndices())
        {
            return QString();
        }

        QString suffix;
        for (QString const& index : *partSelect->getIndices())
        {
            if (!index.isEmpty())
            {
                suffix += QLatin1Char('[') + index + QLatin1Char(']');
            }
        }

        return suffix;
    }

    //-----
    // Function: WarnIfArrayElementAssigned()
    // Date: 28.11.2026
    // The same unpacked element written twice is left in the netlist and reported.
    //-----
    void WarnIfArrayElementAssigned(
        MessageMediator* messages,
        QString const& context,
        QString const& portName,
        QMultiMap<QString, QSharedPointer<AL_Plugins::MetaPortAssignment> > const& existing,
        QString const& arrayIndex)
    {
        if (arrayIndex.isEmpty() || messages == nullptr)
        {
            return;
        }

        for (QSharedPointer<AL_Plugins::MetaPortAssignment> assignment : existing)
        {
            if (assignment && assignment->arrayIndex_ == arrayIndex)
            {
                messages->showError(QObject::tr("%1: Port %2 array element %3 is assigned more than once.")
                    .arg(context, portName, arrayIndex));
                return;
            }
        }
    }

    //-----
    // Function: FormattedExpressionRefersToModuleParameter()
    // Date: 23.10.2026
    // True when any identifier in the formatted configurable-element expression is the
    // name of a parameter on the enclosing generated module.
    //-----
    bool FormattedExpressionRefersToModuleParameter(
        QString const& formattedExpression,
        QSet<QString> const& moduleParameterNames)
    {
        if (formattedExpression.isEmpty() || moduleParameterNames.isEmpty())
        {
            return false;
        }

        // Identifier characters only. Operators and numeric literals are skipped.
        static QRegularExpression const identifierPattern(QStringLiteral("[A-Za-z_][A-Za-z0-9_]*"));
        QRegularExpressionMatchIterator matches = identifierPattern.globalMatch(formattedExpression);
        while (matches.hasNext())
        {
            QString const token = matches.next().captured(0);
            if (moduleParameterNames.contains(token))
            {
                return true;
            }
        }

        return false;
    }
}

namespace AL_Plugins
{
    //-----------------------------------------------------------------------------
    // Function: MetaDesign::MetaDesign()
    //-----------------------------------------------------------------------------
    MetaDesign::MetaDesign(AL_KactusAPI::LibraryInterface* designInterface,
                           AL_KactusAPI::LibraryInterface* libraryInterface,
                           MessageMediator* messages,
                           QSharedPointer<AL_IPXACTModels::Design const> design,
                           QSharedPointer<AL_IPXACTModels::DesignInstantiation const> designInstantiation,
                           QSharedPointer<AL_IPXACTModels::DesignConfiguration const> designConf,
                           QSharedPointer<MetaInstance> topInstance) :
        designInterface_(designInterface),
        libraryInterface_(libraryInterface),
        messages_(messages),
        design_(design),
        designInstantiation_(designInstantiation),
        designConf_(designConf),
        topInstance_(topInstance),
        parameters_(new QList<QSharedPointer<AL_IPXACTModels::Parameter> >()),
        instances_(new QMap<QString,QSharedPointer<MetaInstance> >),
        interconnections_(new QList<QSharedPointer<MetaInterconnection> >),
        adHocWires_(new QList<QSharedPointer<MetaWire> >)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::parseHierarchy()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<MetaDesign> > MetaDesign::parseHierarchy(AL_KactusAPI::LibraryInterface* designInterface,
                                                                  AL_KactusAPI::LibraryInterface* libraryInterface,
                                                                  GenerationTuple input,
                                                                  QSharedPointer<AL_IPXACTModels::View> topComponentView)
    {
        QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance(nullptr);
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > topList(new QList<QSharedPointer<AL_IPXACTModels::Parameter> >);
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > > cevs(nullptr);

        // Instantiate the top component with the selected design.
        // Obviously, it cannot have CEVs or parameters of any other component.
        QSharedPointer<MetaInstance> topMostInstance(new MetaInstance(componentInstance,
                                                                      designInterface,
                                                                      libraryInterface,
                                                                      input.messages,
                                                                      input.component,
                                                                      topComponentView));

        parseParameters(topMostInstance->getParameters(), topList, cevs);
        topList->append(*topMostInstance->getParameters());

        parseParameters(topMostInstance->getModuleParameters(), topList, cevs);
        topMostInstance->parseInstance();

        // Find the design instantiation matching the design.
        QSharedPointer<AL_IPXACTModels::DesignInstantiation> designInstantiation(nullptr);
        foreach(QSharedPointer<AL_IPXACTModels::DesignInstantiation> di, *input.component->getDesignInstantiations())
        {
            if (input.design->getVlnv() == *di->getDesignReference())
            {
                designInstantiation = di;
                break;
            }
        }

        // Create the design associated with the top component.
        QSharedPointer<MetaDesign> topMostDesign(new MetaDesign(designInterface,
                                                                libraryInterface,
                                                                input.messages,
                                                                input.design,
                                                                designInstantiation,
                                                                input.designConfiguration,
                                                                topMostInstance));

        // Each module name, except the topmost instance, is associated with the count of the same name.
        QMap<QString, int> names;

        QList<QSharedPointer<MetaDesign> > parsedDesigns;
        int subDesignCount = 0;
        const int MAXIMUM_SUBDESIGNS = 1000;
    
        QVector<QSharedPointer<MetaDesign> > designsToParse({ topMostDesign });
        while (!designsToParse.isEmpty())
        {
             QSharedPointer<MetaDesign> currentDesign = designsToParse.takeFirst();
             currentDesign->findInstances();

             subDesignCount += currentDesign->subDesigns_.count();
             if (subDesignCount > MAXIMUM_SUBDESIGNS)
             {
                 input.messages->showError(
                     QObject::tr("Exceeded maximum number of designs in one hierarchy: %1.").arg(MAXIMUM_SUBDESIGNS));
                 return parsedDesigns;
             }

             for (QSharedPointer<MetaDesign> subDesign : currentDesign->subDesigns_)
             {
                 designsToParse.append(subDesign);

                 QString name = subDesign->getTopInstance()->getModuleName();
             
                 int count = names.value(name, 0);
                 names.insert(name, count + 1);

    // AWorldMagic: Keep the IP-XACT / component module name (e.g. CMU_TOP) for generated
    // Verilog cell types. Multiple hierarchy instances may share the same module name;
    // instance names (UnitName) must remain unique in the design. Upstream Kactus2 appends
    // "_0", "_1", ... here to uniquify generated module identifiers per sub-design.
    #ifdef __AL_AWM_MODIFY__
                 subDesign->getTopInstance()->setModuleName(name);
    #else
                 subDesign->getTopInstance()->setModuleName(name + QLatin1Char('_') + QString::number(count));
    #endif
             
             
             }

             currentDesign->parseDesign();
             parsedDesigns.append(currentDesign);
        }

        return parsedDesigns;
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::parseDesign()
    //-----------------------------------------------------------------------------
    void MetaDesign::parseDesign()
    {
        parseDesignParamaters();
        parseInstances();
        parseInterconnections();
        parseAdHocs();

        // We know the unconnected assignments only after all of interconnections are parsed.
        removeUnconnectedInterfaceAssignments();
        removeUnconnectedAdHocAssignments();
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::parseDesignParamaters()
    //-----------------------------------------------------------------------------
    void MetaDesign::parseDesignParamaters()
    {
        // Copy all design parameters.
        for(QSharedPointer<AL_IPXACTModels::Parameter> parameterOrig : *design_->getParameters())
        {
            parameters_->append(QSharedPointer<AL_IPXACTModels::Parameter>(new AL_IPXACTModels::Parameter(*parameterOrig)));
        }

        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > > cevs(nullptr);
        if (designInstantiation_)
        {
            cevs = designInstantiation_->getDesignReference()->getConfigurableElementValues();
        }

        // Provide the list of parameters that are referable by CEVs.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > topParameters(new QList<QSharedPointer<AL_IPXACTModels::Parameter> >());
        topParameters->append(*topInstance_->getParameters());

        // Also other parameters within the component may be referred.
        QSharedPointer<AL_KactusAPI::ComponentParameterFinder> componentParameters(new AL_KactusAPI::ComponentParameterFinder(topInstance_->getComponent()));
        topParameters->append(componentParameters->allCpuParameters());
        topParameters->append(componentParameters->allGeneratorParameters());
        topParameters->append(componentParameters->allBusInterfaceParameters());
        topParameters->append(componentParameters->allAddressSpaceParameters());
        topParameters->append(componentParameters->allRegisterParameters());

        parseParameters(parameters_, topParameters, cevs);

        // Finally, add these parameters to the top instance.
        for (QSharedPointer<AL_IPXACTModels::Parameter> original : *parameters_)
        {
            // Try find an existing meta-parameter with a matching name.
            auto foundParameter = AL_IPXACTModels::Search::findByName(original->name(), *topInstance_->getMetaParameters());

            if (foundParameter.isNull() == false)
            {
                foundParameter->setName(original->name());
                foundParameter->setValue(original->getValue());
                foundParameter->setValueResolve(original->getValueResolve());            
            }
            else
            {
                topInstance_->getMetaParameters()->append(original);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::findInstances()
    //-----------------------------------------------------------------------------
    void MetaDesign::findInstances()
    {
        for (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance : *design_->getComponentInstances())
        {
            VLNV instanceVLNV = design_->getHWComponentVLNV(instance->getInstanceName());
    //        QSharedPointer<AL_IPXACTModels::Component> component = libraryInterface_->getModel<AL_IPXACTModels::Component>(instanceVLNV);
            QSharedPointer<AL_IPXACTModels::Component> component;
            component = designInterface_->getModel<AL_IPXACTModels::Component>(instanceVLNV);

            if (!component)
            {
                component = libraryInterface_->getModel<AL_IPXACTModels::Component>(instanceVLNV);

                if (!component)
                {
                    messages_->showError(QObject::tr("Design %1: Component of instance %2 was not found: %3")
                        .arg(design_->getVlnv().toString(), instance->getInstanceName(), instanceVLNV.toString()));
                    continue;
                }
            }

            // The instance may have an active view in the design configuration.
            QSharedPointer<AL_IPXACTModels::View> activeView;
            if (designConf_)
            {
                activeView = AL_IPXACTModels::ComponentSearch::findView(component,
                    designConf_->getActiveView(instance->getInstanceName()));
            }

            // No chosen active view -> If there is only one in the component, use it.
            if (!activeView && component->getViews()->size() > 0)
            {
                if (component->getViews()->size() == 1)
                {
                    activeView = component->getViews()->first();
                }
                else
                {
                    messages_->showError(QObject::tr("Design %1: Instance %2 did not have specified active view, "
                        "and its component %3 has multiple possible views, so no active view was chosen.")
                        .arg(design_->getVlnv().toString(), instance->getInstanceName(), instanceVLNV.toString()));
                }
            }

            QSharedPointer<MetaInstance> mInstance(new MetaInstance(instance,
                                                                    designInterface_,
                                                                    libraryInterface_,
                                                                    messages_,
                                                                    component,
                                                                    activeView));
            instances_->insert(instance->getInstanceName(), mInstance);
            findHierarchy(mInstance);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::parseParameters()
    //-----------------------------------------------------------------------------
    void MetaDesign::parseParameters(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > subList,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > topList,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > > cevs)
    {

        // If CEVs have been supplied, use them.
        if (cevs)
        {
            for (QSharedPointer<AL_IPXACTModels::Parameter> parameter : *subList)
            {
                for (QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> cev : *cevs)
                {
                    // If a CEV refers to the parameter, its value shall be the value of the parameter.
                    if (cev->getReferenceId().compare(parameter->getValueId()) == 0)
                    {
                        parameter->setValue(cev->getConfigurableValue());
                        break;
                    }
                }
            }
        }

        // Initialize the parameter parsing: Find parameters from both the instance and the top component.
        QSharedPointer<AL_KactusAPI::ListParameterFinder> subFinder(new AL_KactusAPI::ListParameterFinder);
        subFinder->setParameterList(subList);

        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> multiFinder(new AL_KactusAPI::MultipleParameterFinder());
        multiFinder->addFinder(subFinder);

        // If top list has been supplied, use it.
        if (topList)
        {
            QSharedPointer<AL_KactusAPI::ListParameterFinder> topFinder(new AL_KactusAPI::ListParameterFinder);
            topFinder->setParameterList(topList);

            multiFinder->addFinder(topFinder);
        }

        AL_KactusAPI::IPXactSystemVerilogParser parser(multiFinder);
        for (QSharedPointer<AL_IPXACTModels::Parameter> parameter : *subList)
        {
            parameter->setValue(parser.parseExpression(parameter->getValue()));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::parseInstances()
    // Changed: 06.11.2026 — Resolve instance configurable elements against design
    // parameters and enclosing-component parameters. A CEV value is often the
    // parent parameter id, and isPresent needs that parameter's numeric value.
    //-----------------------------------------------------------------------------
    void MetaDesign::parseInstances()
    {    
        for (QSharedPointer<MetaInstance> mInstance : *instances_)
        {
            // Changed: 06.11.2026 — Design parameters stay first so an id collision
            // still prefers them. Enclosing-component parameters follow so a CEV
            // whose value is a parent parameter id, such as u_IP_ID, resolves to
            // that parameter's value before isPresent is evaluated.
            // Parse parameters of the instance, which may be overridden by
            // component instance CEVs, which may point to the design parameters.
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > referableParameters(
                new QList<QSharedPointer<AL_IPXACTModels::Parameter> >());
            referableParameters->append(*parameters_);
            if (topInstance_ && topInstance_->getParameters())
            {
                referableParameters->append(*topInstance_->getParameters());
            }
            parseParameters(mInstance->getParameters(), referableParameters,
                mInstance->getComponentInstance()->getConfigurableElementValues());

            // Changed: 23.10.2026 — Remember hierarchical parameter names after numeric
            // evaluation, so the instance writer can print UART_BIT_INTR_LSB instead of 1.
            KeepHierarchicalParameterReferences(mInstance);

            // Module parameters may refer to the component parameters.
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > topList(new QList<QSharedPointer<AL_IPXACTModels::Parameter> >);
      
            topList->append(*mInstance->getParameters());
        
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > > cevs;

            // Design configuration may have CEVs pointing to module parameters.
            if (designConf_)
            {
                QSharedPointer<AL_IPXACTModels::ViewConfiguration> viewConfig = designConf_->getViewConfiguration(
                    mInstance->getComponentInstance()->getInstanceName());

                if (viewConfig)
                {
                    // TODO: Use view configuration CEVs.
                    //cevs = viewConfig->getViewConfigurableElements();
                }
            }

            // Parse module parameters of the instance, TODO: which may be overridden by view configuration CEVS,
            // which may point to the design configuration parameters.
            parseParameters(mInstance->getModuleParameters(), topList, cevs);

            mInstance->parseInstance();
        }
    }

    //-----
    // Function: MetaDesign::KeepHierarchicalParameterReferences()
    // Date: 23.10.2026
    // Formats each instance configurable element to parameter names. When that text
    // names an enclosing-module parameter, store it for the Verilog instance writer.
    // Literal values stay on the evaluated Parameter::getValue().
    //-----
    void MetaDesign::KeepHierarchicalParameterReferences(QSharedPointer<MetaInstance> mInstance)
    {
        if (!mInstance || !mInstance->getComponentInstance() || !topInstance_)
        {
            return;
        }

        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > > configurableElements =
            mInstance->getComponentInstance()->getConfigurableElementValues();
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > instanceParameters =
            mInstance->getParameters();
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > moduleParameters =
            topInstance_->getMetaParameters();
        if (!configurableElements || configurableElements->isEmpty()
            || !instanceParameters || instanceParameters->isEmpty()
            || !moduleParameters || moduleParameters->isEmpty())
        {
            return;
        }

        QSet<QString> moduleParameterNames;
        for (QSharedPointer<AL_IPXACTModels::Parameter> moduleParameter : *moduleParameters)
        {
            if (moduleParameter && !moduleParameter->name().isEmpty())
            {
                moduleParameterNames.insert(moduleParameter->name());
            }
        }

        if (moduleParameterNames.isEmpty())
        {
            return;
        }

        QSharedPointer<AL_KactusAPI::ListParameterFinder> designFinder(new AL_KactusAPI::ListParameterFinder);
        designFinder->setParameterList(parameters_);

        QSharedPointer<AL_KactusAPI::ListParameterFinder> topComponentFinder(new AL_KactusAPI::ListParameterFinder);
        topComponentFinder->setParameterList(topInstance_->getParameters());

        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> parameterFinder(
            new AL_KactusAPI::MultipleParameterFinder);
        parameterFinder->addFinder(designFinder);
        parameterFinder->addFinder(topComponentFinder);

        AL_KactusAPI::ExpressionFormatter formatter(parameterFinder);

        for (QSharedPointer<AL_IPXACTModels::Parameter> parameter : *instanceParameters)
        {
            if (!parameter || parameter->getValueId().isEmpty())
            {
                continue;
            }

            QString configurableValue;
            for (QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> configurableElement : *configurableElements)
            {
                if (configurableElement
                    && configurableElement->getReferenceId().compare(parameter->getValueId()) == 0)
                {
                    configurableValue = configurableElement->getConfigurableValue();
                    break;
                }
            }

            if (configurableValue.isEmpty())
            {
                continue;
            }

            QString const formattedExpression = formatter.formatReferringExpression(configurableValue);
            if (!FormattedExpressionRefersToModuleParameter(formattedExpression, moduleParameterNames))
            {
                continue;
            }

            mInstance->SetVerilogParameterValue(parameter->getValueId(), formattedExpression);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::parseInterconnections()
    //-----------------------------------------------------------------------------
    void MetaDesign::parseInterconnections()
    {
        // Go through each non-ad-hoc interconnection in the design.
        for (QSharedPointer<AL_IPXACTModels::Interconnection> connection : *design_->getInterconnections())
        {
            QList<QSharedPointer<AL_IPXACTModels::ActiveInterface> > interfaces = *connection->getActiveInterfaces();
            interfaces.append(connection->getStartInterface());

            QList<QSharedPointer<MetaInterface> > foundInterInterfaces;
            QList<QSharedPointer<MetaInterface> > foundHierInterfaces;

            for (QSharedPointer<AL_IPXACTModels::ActiveInterface> connectionInterface : interfaces)
            {
                QSharedPointer<MetaInstance> mInstance = 
                    instances_->value(connectionInterface->getComponentReference());
                if (!mInstance)
                {
                    messages_->showError(QObject::tr("Design %1: Instance %2 referred by interconnection %3"
                        " does not exist.").arg(design_->getVlnv().toString(),
                        connectionInterface->getComponentReference(), connection->name()));
                    continue;
                }

                QSharedPointer<MetaInterface> mInterface = mInstance->getInterfaces()->value(
                    connectionInterface->getBusReference());
                if (!mInterface)
                {
                    messages_->showError(QObject::tr("Design %1: Bus interface %2 referred by interconnection %3"
                        " does not exist within component %4.")
                        .arg(design_->getVlnv().toString(), connectionInterface->getBusReference(),
                        connection->name(), mInstance->getComponent()->getVlnv().toString()));
                    continue;
                }

                // TODO: Errr if mInterface already has an interconnection!

                foundInterInterfaces.append(mInterface);
            }

            for (QSharedPointer<AL_IPXACTModels::HierInterface> hierInterface : *connection->getHierInterfaces())
            {
                QSharedPointer<MetaInterface> mInterface = topInstance_->getInterfaces()->value(
                    hierInterface->getBusReference());

                if (!mInterface)
                {
                    messages_->showError(QObject::tr("Design %1: Bus interface %2 referred by interconnection %3"
                        " does not exist within component %4.").arg(design_->getVlnv().toString(),
                            hierInterface->getBusReference(), connection->name(),
                        topInstance_->getComponent()->getVlnv().toString()));
                    continue;
                }

                // TODO: Errr if mInterface already has an interconnection!

                foundHierInterfaces.append(mInterface);
            }

            // If not enough interfaces are in the interconnect, drop it.
            if (foundInterInterfaces.size() + foundHierInterfaces.size() < 2)
            {
                messages_->showError(
                    QObject::tr("Design %1: No bus interfaces were found for interconnection %2.").arg(
                        design_->getVlnv().toString(), connection->name()));
                continue;
            }

            QSharedPointer<MetaInterconnection> mIterconnect;

            // First, try to reuse an existing interconnection:
            // If any of the found interfaces has an interconnection already, use it.
            // TODO: Have validators enforce the rule that each interface may have only one interconnection.
            // Then this step must be omitted.
            for (QSharedPointer<MetaInterface> mInterface : foundInterInterfaces)
            {
                if (mInterface->upInterconnection_)
                {
                    mIterconnect = mInterface->upInterconnection_;
                    break;
                }
            }

            for (QSharedPointer<MetaInterface> mInterface : foundHierInterfaces)
            {
                if (mInterface->downInterconnection_)
                {
                    mIterconnect = mInterface->downInterconnection_;
                    break;
                }
            }

            // If a matching interconnection did not exist, create a new one.
            if (!mIterconnect)
            {
                mIterconnect = QSharedPointer<MetaInterconnection>(new MetaInterconnection);
                mIterconnect->name_ = connection->name();

                interconnections_->append(mIterconnect);

                // The interconnection needs to know of the hierarchical interfaces connected to it.
                mIterconnect->hierIfs_ = foundHierInterfaces;
            }

            // Associate the interfaces with the interconnect.
            for (QSharedPointer<MetaInterface> mInterface : foundInterInterfaces)
            {
                mInterface->upInterconnection_ = mIterconnect;
                wireInterfacePorts(mInterface, mIterconnect, false);
            }

            for (QSharedPointer<MetaInterface> mInterface : foundHierInterfaces)
            {
                mInterface->downInterconnection_ = mIterconnect;
                wireInterfacePorts(mInterface, mIterconnect, true);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::wireInterfacePorts()
    // Changed: 05.11.2026 — Walk logical ports inherited through extends so a
    // hierarchical port map such as spi_dual0_sclk joins the same interconnect
    // wire as the instance port map. Own ports of the abstraction stay first.
    //-----------------------------------------------------------------------------
    void MetaDesign::wireInterfacePorts(QSharedPointer<MetaInterface> mInterface,
        QSharedPointer<MetaInterconnection> mIterconnect, bool isHierarchical)
    {
        // Own logical ports, then ports inherited through extends.
        // designInterface_ is tried before libraryInterface_. Added: 05.11.2026
        const QList<QSharedPointer<AL_IPXACTModels::PortAbstraction>> logicalPorts =
            AL_KactusAPI::BusDefinitionUtils::getExtendedLogicalSignals(
                mInterface->absDef_, designInterface_, libraryInterface_);

        // Associate the port assignments with the wires of the interconnect.
        for (QSharedPointer<MetaPort> mPort : mInterface->ports_)
        {
            // Nearer declaration wins for this physical port. A redeclared ancestor
            // port must not increment the same wire again. Added: 05.11.2026
            QSet<QString> seenLogicalNames;

            for (QSharedPointer<AL_IPXACTModels::PortAbstraction> pAbs : logicalPorts)
            {
                // Changed: 05.11.2026 — Skip a logical name already taken from a nearer abstraction.
                if (seenLogicalNames.contains(pAbs->getLogicalName()))
                {
                    continue;
                }
                seenLogicalNames.insert(pAbs->getLogicalName());
                // ...get all port assignments in the interface utilizing its logical port...
                QList<QSharedPointer<MetaPortAssignment> > assignments;

                if (isHierarchical)
                {
                    assignments = mPort->downAssignments_.values(pAbs->getLogicalName());
                }
                else
                {
                    assignments = mPort->upAssignments_.values(pAbs->getLogicalName());
                }

                QList<QSharedPointer<MetaWire> > connectedWires;
                QList<QSharedPointer<MetaTransactional> > connectedTransactionals;

                // ...and associate them with the wire.
                for (QSharedPointer<MetaPortAssignment> assignment : assignments)
                {
                    if (assignment->mappedInterface_ == mInterface)
                    {
                        if (pAbs->hasWire())
                        {
                            associateWithWire(mIterconnect, pAbs, assignment, connectedWires, isHierarchical, mPort);
                        }
                        else if (pAbs->hasTransactional())
                        {
                            associateWithTransactional(
                                mIterconnect, pAbs, assignment, connectedTransactionals, isHierarchical, mPort);
                        }

                    }

                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::associateWithWire()
    //-----------------------------------------------------------------------------
    void MetaDesign::associateWithWire(QSharedPointer<MetaInterconnection> metaInterconnect,
        QSharedPointer<AL_IPXACTModels::PortAbstraction> portAbstraction, QSharedPointer<MetaPortAssignment> assignment,
        QList<QSharedPointer<MetaWire>>& connectedWires, bool isHierarchical, QSharedPointer<MetaPort> metaPort)
    {
        QSharedPointer<MetaWire> mWire = metaInterconnect->wires_.value(portAbstraction->getLogicalName());
        if (!mWire)
        {
            mWire = QSharedPointer<MetaWire>(new MetaWire);
            mWire->name_ = metaInterconnect->name_ + QLatin1Char('_') + portAbstraction->getLogicalName();
            mWire->refCount = 0;

            metaInterconnect->wires_.insert(portAbstraction->getLogicalName(), mWire);
        }

        if (assignment->wire_.isNull() || connectedWires.contains(assignment->wire_))
        {
            ++mWire->refCount;
            assignment->wire_ = mWire;
            connectedWires.append(mWire);
        }
        else
        {
            ++assignment->wire_->refCount;
            connectedWires.append(assignment->wire_);
        }

        // Also assign larger bounds for wire, if applicable.
        assignLargerBounds(mWire, assignment->logicalBounds_);

        // Associate the wire with the hierarchical ports.
        if (isHierarchical && !mWire->hierPorts_.contains(metaPort))
        {
            mWire->hierPorts_.append(metaPort);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::associateWithTransactional()
    //-----------------------------------------------------------------------------
    void MetaDesign::associateWithTransactional(QSharedPointer<MetaInterconnection> metaInterconnect,
        QSharedPointer<AL_IPXACTModels::PortAbstraction> portAbstraction, QSharedPointer<MetaPortAssignment> assignment,
        QList<QSharedPointer<MetaTransactional>>& connectedTransactionals, bool isHierarchical,
        QSharedPointer<MetaPort> metaPort)
    {
        QSharedPointer<MetaTransactional> metaTransactional =
            metaInterconnect->transactionals_.value(portAbstraction->getLogicalName());
        if (!metaTransactional)
        {
            metaTransactional = QSharedPointer<MetaTransactional>(new MetaTransactional);
            metaTransactional->name_ = metaInterconnect->name_ + QLatin1Char('_') + portAbstraction->getLogicalName();
            metaTransactional->refCount_ = 0;

            metaInterconnect->transactionals_.insert(portAbstraction->getLogicalName(), metaTransactional);
        }

        if (assignment->transactional_.isNull() || connectedTransactionals.contains(assignment->transactional_))
        {
            ++metaTransactional->refCount_;
            assignment->transactional_ = metaTransactional;
            connectedTransactionals.append(metaTransactional);
        }
        else
        {
            ++assignment->transactional_->refCount_;
            connectedTransactionals.append(assignment->transactional_);
        }

        // Associate the wire with the hierarchical ports.
        if (isHierarchical && !metaTransactional->hierPorts_.contains(metaPort))
        {
            metaTransactional->hierPorts_.append(metaPort);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::parseAdHocs()
    //-----------------------------------------------------------------------------
    void MetaDesign::parseAdHocs()
    {
        for (QSharedPointer<AL_IPXACTModels::AdHocConnection> connection : *design_->getAdHocConnections())
        {
            QList<QSharedPointer<MetaPort> > foundPorts;
            QList<QSharedPointer<MetaPort> > foundHierPorts;

            // The part select is expected to be in the same index as its matching port reference.
            QList<QSharedPointer<AL_IPXACTModels::PartSelect> > matchingPartSelects;

            findPortsInAdHoc(connection, foundPorts, matchingPartSelects);
            findHierarchicalPortsInAdHoc(connection, foundPorts, foundHierPorts, matchingPartSelects);

            // If not enough ports are in the connection, drop it.
            if (foundPorts.size() < 1)
            {
                messages_->showError(QObject::tr("Design %1: No ports were found for ad-hoc connection %2.").arg(
                    design_->getVlnv().toString(), connection->name()));
                continue;
            }

            if (foundPorts.first()->isWire_)
            {
                QSharedPointer<MetaWire> mWire;
                QString wireName = connection->name();

                if (foundPorts.size() > 1)
                {
                    mWire = QSharedPointer<MetaWire>(new MetaWire);
                    mWire->name_ = wireName;
                    mWire->refCount = 0;

                    // Append to the pool of detected interconnections.
                    adHocWires_->append(mWire);

                    // The interconnection needs to know of the hierarchical interfaces connected to it.
                    mWire->hierPorts_ = foundHierPorts;
                }

                for (int i = 0; i < foundPorts.size(); ++i)
                {
                    QSharedPointer<MetaPort> mPort = foundPorts[i];
                    bool isHierarchical = foundHierPorts.contains(mPort);

                    if (mPort->isWire_)
                    {
                        parseAdHocAssignmentForPort(mPort, connection, mWire, isHierarchical, wireName,
                            matchingPartSelects.at(i));
                    }
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::parseAdHocAssignmentForPort()
    // Changed: 28.11.2026 — Rewrite a C-style 0x tie-off, and a "default" tie whose
    // original port default is 0x, to a Verilog <width>'h literal.
    //-----------------------------------------------------------------------------
    void MetaDesign::parseAdHocAssignmentForPort(QSharedPointer<MetaPort> mPort,
        QSharedPointer<AL_IPXACTModels::AdHocConnection> connection,
        QSharedPointer<MetaWire> mWire,
        bool isHierarchical,
        QString wireName,
        QSharedPointer<AL_IPXACTModels::PartSelect> partSelect)
    {
        QString defaultValue;
        if (connection->getTiedValue().compare(QLatin1String("open")) == 0)
        {
            //defaultValue = "";
        }
        else if (connection->getTiedValue().compare(QLatin1String("default")) == 0)
        {
            defaultValue = mPort->defaultValue_;
        }
        else
        {
            defaultValue = connection->getTiedValue();
        }

        // No wire or default value means no assignment.
        if (!mWire)
        {
            if (defaultValue.isEmpty() )
            {
                messages_->showError(
                    QObject::tr("Design %1: Ad-hoc connection %2 needs either more ports or a tie-off.").arg(
                        design_->getVlnv().toString(), connection->name()));
                return;
            }
        }
        else
        {
            ++mWire->refCount;
        }

        // New port assignment must be created for the each port.
        QSharedPointer<MetaPortAssignment> assignment(new MetaPortAssignment);

        // Associate the port assignments with the wire.
        assignment->wire_ = mWire;
        assignment->invert_ = false;
        // Changed: 28.11.2026 — slv_addr[0] and the other tied array elements keep their index.
        assignment->arrayIndex_ = ArrayIndexSuffix(partSelect);

        QString const designContext = design_->getVlnv().toString();
        if (isHierarchical)
        {
            WarnIfArrayElementAssigned(messages_, designContext, mPort->port_->name(),
                mPort->downAssignments_, assignment->arrayIndex_);
            mPort->downAssignments_.insert(wireName, assignment);
        }
        else
        {
            WarnIfArrayElementAssigned(messages_, designContext, mPort->port_->name(),
                mPort->upAssignments_, assignment->arrayIndex_);
            mPort->upAssignments_.insert(wireName, assignment);
        }

        // Assigning bounds.
        if (partSelect && !partSelect->getLeftRange().isEmpty() && !partSelect->getRightRange().isEmpty())
        {
            // If part select exists, it shall be used.
            assignment->physicalBounds_.first = partSelect->getLeftRange();
            assignment->physicalBounds_.second = partSelect->getRightRange();
        }
        else
        {
            // Else just choose the port bounds.
            assignment->physicalBounds_ = mPort->vectorBounds_;
        }

        // Changed: 28.11.2026 — Format after the physical bounds exist so the literal
        // width follows the tie slice, then the port vector. "open" and a non-0x
        // "default" keep the value chosen above. The parsed port default is only "0x".
        int bitWidth = VerilogSyntax::BitWidthFromBounds(
            assignment->physicalBounds_.first, assignment->physicalBounds_.second);
        if (bitWidth <= 0)
        {
            bitWidth = VerilogSyntax::BitWidthFromBounds(
                mPort->vectorBounds_.first, mPort->vectorBounds_.second);
        }

        if (connection->getTiedValue().compare(QLatin1String("default")) == 0)
        {
            if (mPort->port_)
            {
                const QString originalDefault = mPort->port_->getDefaultValue();
                const QString formattedHex = VerilogSyntax::FormatCStyleHexLiteral(originalDefault, bitWidth);
                if (formattedHex != originalDefault)
                {
                    defaultValue = formattedHex;
                }
            }
        }
        else if (connection->getTiedValue().compare(QLatin1String("open")) != 0)
        {
            const QString formattedHex = VerilogSyntax::FormatCStyleHexLiteral(defaultValue, bitWidth);
            if (formattedHex != defaultValue)
            {
                defaultValue = formattedHex;
            }
        }

        assignment->defaultValue_ = defaultValue;

        // Determine the part of the wire that shall be assigned to the port:
        // This is [abs(physical.left physical.right):0]
        QPair<QString, QString> newBounds;
        newBounds.first = QString::number(assignment->physicalBounds_.first.toInt() -
            assignment->physicalBounds_.second.toInt());
        newBounds.second = QStringLiteral("0");

        assignment->logicalBounds_ = newBounds;

        // Also assign larger bounds for the wire, if applicable.
        if (mWire)
        {
            assignLargerBounds(mWire, assignment->logicalBounds_);
        }

    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::findHierarchicalPortsInAdHoc()
    //-----------------------------------------------------------------------------
    void MetaDesign::findHierarchicalPortsInAdHoc(QSharedPointer<AL_IPXACTModels::AdHocConnection> connection,
        QList<QSharedPointer<MetaPort> > &foundPorts,
        QList<QSharedPointer<MetaPort> > &foundHierPorts,
        QList<QSharedPointer<AL_IPXACTModels::PartSelect> > &matchingPartSelects)
    {
        for (QSharedPointer<AL_IPXACTModels::PortReference> portRef : *connection->getExternalPortReferences())
        {
            QSharedPointer<MetaPort> mPort = topInstance_->getPorts()->value(portRef->getPortRef());

            if (!mPort)
            {
                messages_->showError(QObject::tr("Design %1: Port %2 referred by ad-hoc connection %3"
                    " does not exist within component %4.")
                    .arg(design_->getVlnv().toString(),
                    portRef->getPortRef(),
                    connection->name(),
                    topInstance_->getComponent()->getVlnv().toString()));
                continue;
            }

            foundPorts.append(mPort);
            foundHierPorts.append(mPort);
            matchingPartSelects.append(portRef->getPartSelect());
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::findPortsInAdHoc()
    //-----------------------------------------------------------------------------
    void MetaDesign::findPortsInAdHoc(QSharedPointer<AL_IPXACTModels::AdHocConnection> connection,
        QList<QSharedPointer<MetaPort> > &foundPorts,
        QList<QSharedPointer<AL_IPXACTModels::PartSelect> > &matchingPartSelects)
    {
        for (QSharedPointer<AL_IPXACTModels::PortReference> portRef : *connection->getInternalPortReferences())
        {
            QSharedPointer<MetaInstance> mInstance = instances_->value(portRef->getComponentRef());
            if (!mInstance)
            {
                messages_->showError(
                    QObject::tr("Design %1: Instance %2 referred by ad-hoc connection %3 does not exist.")
                    .arg(design_->getVlnv().toString(), portRef->getComponentRef(), connection->name()));
                continue;
            }

            // The port must be found within the ad-hoc ports recognized for the instance.
            QSharedPointer<MetaPort> mPort = mInstance->getPorts()->value(portRef->getPortRef());
            if (!mPort)
            {
                messages_->showError(QObject::tr("Design %1: Port %2 referred by ad-hoc connection %3 does"
                    " not exist within component %4.")
                    .arg(design_->getVlnv().toString(), portRef->getPortRef(), connection->name(),
                    mInstance->getComponent()->getVlnv().toString()));
                continue;
            }

            foundPorts.append(mPort);
            matchingPartSelects.append(portRef->getPartSelect());
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::removeUnconnectedInterfaceAssignments()
    //-----------------------------------------------------------------------------
    void MetaDesign::removeUnconnectedInterfaceAssignments()
    {
        for (QSharedPointer<MetaInstance> mInstance : *instances_)
        {
            for (QSharedPointer<MetaPort> mPort : *mInstance->getPorts())
            {
                bool connected = false;
                for (QSharedPointer<MetaPortAssignment> assignment : mPort->upAssignments_)
                {
                    if ((mPort->isWire_ && ((assignment->wire_ && assignment->wire_->refCount >= 2) ||
                            assignment->defaultValue_.isEmpty() == false)) ||
                        (mPort->isTransactional_ && ((assignment->transactional_ &&
                            assignment->transactional_->refCount_ >= 2) ||
                            assignment->defaultValue_.isEmpty() == false)))
                    {
                        connected = true;
                    }
                }

                if (connected == false)
                {
                    mPort->upAssignments_.clear();
                }
            }
        }

        for (QSharedPointer<MetaInterface> mInterface : *topInstance_->getInterfaces())
        {
            for (QSharedPointer<MetaPort> mPort : *topInstance_->getPorts())
            {
                bool connected = false;
                for (QSharedPointer<MetaPortAssignment> assignment : mPort->downAssignments_)
                {
                    if ((mPort->isWire_ && assignment->wire_ && assignment->wire_->refCount >= 2) ||
                        (mPort->isTransactional_ && assignment->transactional_ &&
                            assignment->transactional_->refCount_ >= 2))
                    {
                        connected = true;
                    }
                }

                if (connected == false)
                {
                    mPort->downAssignments_.clear();
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::removeUnconnectedAdHocAssignments()
    //-----------------------------------------------------------------------------
    void MetaDesign::removeUnconnectedAdHocAssignments()
    {
        for (QSharedPointer<MetaInstance> mInstance : *instances_)
        {
            // Go through its ports.
            for (QSharedPointer<MetaPort> mPort : *mInstance->getPorts())
            {
                auto iter = mPort->upAssignments_.begin();
                auto end = mPort->upAssignments_.end();

                while (iter != end)
                {
                    QSharedPointer<MetaPortAssignment> assignment = *iter;
                    bool isAdHocWire = getAdHocWires()->contains(assignment->wire_);

                    // Wire does not have at least two users -> remove.
                    if (assignment->wire_ && assignment->wire_->refCount < 2)
                    {
                        assignment->wire_ = QSharedPointer<MetaWire>();
                    }

                    // Remove port assignment that do not match the criteria. Applies only to the ad hoc wires.
                    if (!assignment->wire_ && assignment->defaultValue_.isEmpty() && isAdHocWire)
                    {
                        iter = mPort->upAssignments_.erase(iter);
                    }
                    else
                    {
                        ++iter;
                    }
                }
            }
        }

        for (QSharedPointer<MetaPort> mPort : *topInstance_->getPorts())
        {
            auto iter = mPort->downAssignments_.begin();
            auto end = mPort->downAssignments_.end();

            while (iter != end)
            {
                QSharedPointer<MetaPortAssignment> assignment = *iter;
                bool isAdHocWire = getAdHocWires()->contains(assignment->wire_);

                // Wire does not have at least two users -> remove. Applies only to the ad hoc wires.
                if (assignment->wire_ && assignment->wire_->refCount < 2)
                {
                    assignment->wire_ = QSharedPointer<MetaWire>();
                }

                // Remove port assignment that do not match the criteria. Applies only to the ad hoc wires.
                if (!assignment->wire_ && assignment->defaultValue_.isEmpty() && isAdHocWire)
                {
                    iter = mPort->downAssignments_.erase(iter);
                }
                else
                {
                    ++iter;
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::findHierarchy()
    //-----------------------------------------------------------------------------
    void MetaDesign::findHierarchy(QSharedPointer<MetaInstance> mInstance)
    {
        QSharedPointer<AL_IPXACTModels::View> activeView = mInstance->getActiveView();
        if (!activeView)
        {
            return;
        }

        QSharedPointer<AL_IPXACTModels::Component> component = mInstance->getComponent();

        // Try to find the instantiations.
        QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> configurationInstantiation = component->getModel()->
            findDesignConfigurationInstantiation(activeView->getDesignConfigurationInstantiationRef());

        QSharedPointer<AL_IPXACTModels::DesignInstantiation> designInstantiation = component->getModel()->findDesignInstantiation(
            activeView->getDesignInstantiationRef());

        // Try to find the referred documents.
        QSharedPointer<AL_IPXACTModels::DesignConfiguration> subDesignConfiguration =
            findDesignConfigurationFromInsantiation(configurationInstantiation);
        QSharedPointer<AL_IPXACTModels::Design> subDesign = findDesignFromInstantiation(designInstantiation, subDesignConfiguration);

        if (subDesign)
        {
            // If a sub design exists, it must be also parsed.
            QSharedPointer<MetaDesign> subMetaDesign(new MetaDesign(designInterface_,
                                                                    libraryInterface_,
                                                                    messages_,
                                                                    subDesign,
                                                                    designInstantiation,
                                                                    subDesignConfiguration,
                                                                    mInstance));
            subDesigns_.append(subMetaDesign);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::findDesignConfigurationFromInsantiation()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::DesignConfiguration> MetaDesign::findDesignConfigurationFromInsantiation(
        QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> configurationInstantiation)
    {
        QSharedPointer<AL_IPXACTModels::DesignConfiguration> referredDesignConfiguration(nullptr);

        if (configurationInstantiation && configurationInstantiation->getDesignConfigurationReference())
        {
            // Try to find the referred design configuration.
            referredDesignConfiguration = designInterface_->getModel<AL_IPXACTModels::DesignConfiguration>(
                *(configurationInstantiation->getDesignConfigurationReference()));

            // If instantiation exists, the referred document must exist!
            if (!referredDesignConfiguration)
            {
                messages_->showError(QObject::tr
                    ("Design %1: Design configuration referred by instantiation did not exist: %2")
                    .arg(design_->getVlnv().toString(),
                        configurationInstantiation->getDesignConfigurationReference()->toString()));
            }
        }

        return referredDesignConfiguration;
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::findDesignFromInstantiation()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Design> MetaDesign::findDesignFromInstantiation(QSharedPointer<AL_IPXACTModels::DesignInstantiation> designInstantiation,
        QSharedPointer<AL_IPXACTModels::DesignConfiguration> configuration)
    {
        QSharedPointer<AL_IPXACTModels::Design> referredDesign(nullptr);

        if (designInstantiation && designInstantiation->getDesignReference())
        {
            referredDesign = designInterface_->getModel<AL_IPXACTModels::Design>(*(designInstantiation->getDesignReference()));
            if (!referredDesign)
            {
                messages_->showError(QObject::tr("Design %1: Subdesign referred by instantiation did not exist: %2")
                    .arg(design_->getVlnv().toString(), designInstantiation->getDesignReference()->toString()));
            }
        }

        if (configuration)
        {
            if (referredDesign)
            {
                // If the design is already found, check for discrepancy.
                if (configuration->getDesignRef() != referredDesign->getVlnv())
                {
                    messages_->showError(
                        QObject::tr("Design %1: Design configuration %2 of sub design %3 refers to different VLNV: %4")
                        .arg(design_->getVlnv().toString(), configuration->getVlnv().toString(),
                            referredDesign->getVlnv().toString(), configuration->getDesignRef().toString()));
                }
            }
            else
            {
                referredDesign = designInterface_->getModel<AL_IPXACTModels::Design>(configuration->getDesignRef());
            }
        }

        return referredDesign;
    }

    //-----------------------------------------------------------------------------
    // Function: MetaDesign::assignLargerBounds()
    //-----------------------------------------------------------------------------
    void MetaDesign::assignLargerBounds(QSharedPointer<MetaWire> wire, QPair<QString,QString> const& boundCand)
    {
        // Do the comparison only if there are existing bounds.
        if (!wire->bounds_.first.isEmpty() && !wire->bounds_.second.isEmpty())
        {
            QPair<int,int> newBounds;

            // Check the size of the new bounds.
            newBounds.first = boundCand.first.toInt();
            newBounds.second = boundCand.second.toInt();

            // Find the widest alignment order of the new bounds.
            int maxAlignment1 = qMax(newBounds.first, newBounds.second);
            int minAlignment1 = qMin(newBounds.first, newBounds.second);

            QPair<int,int> existingBound;

            // Check the size of the existing bounds.
            existingBound.first = wire->bounds_.first.toInt();
            existingBound.second = wire->bounds_.second.toInt();

            // Find the widest alignment order of the existing bounds.
            int maxAlignment2 = qMax(existingBound.first, existingBound.second);
            int minAlignment2 = qMin(existingBound.first, existingBound.second);

            // Finally, compare and assign.
            wire->bounds_.first = QString::number(qMax(maxAlignment1,maxAlignment2));
            wire->bounds_.second = QString::number(qMin(minAlignment1,minAlignment2));
        }
        else
        {
            // No existing bounds -> This shall be the new one.
            wire->bounds_.first = boundCand.first;
            wire->bounds_.second = boundCand.second;
        }
    }

} // namespace AL_Plugins
