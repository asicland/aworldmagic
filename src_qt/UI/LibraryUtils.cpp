#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: LibraryUtils.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 22.6.2011
//
// Description:
// Library utility functions.
//-----------------------------------------------------------------------------

#include "LibraryUtils.h"









namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: getDesign()
//-----------------------------------------------------------------------------
bool getDesign(AL_KactusAPI::LibraryInterface* lh, VLNV& designVLNV,
               QSharedPointer<AL_IPXACTModels::Design const>& design, QSharedPointer<AL_IPXACTModels::DesignConfiguration const>& designConf)
{
    designVLNV.setType(lh->getDocumentType(designVLNV));

    if (!designVLNV.isValid())
    {
        return false;
    }

    // Check if the component contains a direct reference to a design.
    if (designVLNV.getType() == VLNV::DESIGN)
    {
        design = lh->getModelReadOnly(designVLNV).staticCast<AL_IPXACTModels::Design const>();
    }
    // Otherwise check if the component had reference to a design configuration.
    else if (designVLNV.getType() == VLNV::DESIGNCONFIGURATION)
    {
        designConf = lh->getModelReadOnly(designVLNV).staticCast<AL_IPXACTModels::DesignConfiguration const>();

        designVLNV = designConf->getDesignRef();
        if (designVLNV.isValid())
        {
            design = lh->getModelReadOnly(designVLNV).staticCast<AL_IPXACTModels::Design const>();
        }

        // If design configuration did not contain a reference to a design.
        if (!design)
        {
            return false;
        }
    }
    // If referenced view was not found.
    else
    {
        return false;
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: getConnectionIndex()
//-----------------------------------------------------------------------------
int getConnectionIndex(QList<AL_IPXACTModels::Interconnection> const& connections, QString const& name)
{
    // Search for a match in the list.
    for (int i = 0; i < connections.size(); ++i)
    {
        if (connections.at(i).name() == name)
        {
            return i;
        }
    }

    return -1;
}

//-----------------------------------------------------------------------------
// Function: getInstanceIndex()
//-----------------------------------------------------------------------------
int getInstanceIndex(QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > instances, QString const& instanceName)
{
    // Search for a match in the list.
    for (int i = 0; i < instances.size(); ++i)
    {
        if (instances.at(i)->getInstanceName() == instanceName)
        {
            return i;
        }
    }

    return -1;
}

//-----------------------------------------------------------------------------
// Function: getInstanceIndexByUUID()
//-----------------------------------------------------------------------------
int getInstanceIndexByUUID(QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > instances, QString const& uuid)
{
    // Search for a match in the list.
    for (int i = 0; i < instances.size(); ++i)
    {
        if (instances.at(i)->getUuid() == uuid)
        {
            return i;
        }
    }

    return -1;
}


//-----------------------------------------------------------------------------
// Function: getInstanceIndex()
//-----------------------------------------------------------------------------
int getInstanceIndex(QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > instances, QString const& importRef,
                     QString const& mapping)
{
    // Search for a match in the list.
    for (int i = 0; i < instances.size(); ++i)
    {
        if (instances[i]->getImportRef() == importRef && instances[i]->getMapping() == mapping)
        {
            return i;
        }
    }

    return -1;
}

//-----------------------------------------------------------------------------
// Function: parseProgrammableElements()
//-----------------------------------------------------------------------------
void parseProgrammableElementsV2(AL_KactusAPI::LibraryInterface* lh, VLNV designVLNV,
                                 QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> >& elements)
{
    QSharedPointer<AL_IPXACTModels::Design const> compDesign;
    QSharedPointer<AL_IPXACTModels::DesignConfiguration const> designConf;

    // The received type is always VLNV::DESIGN so it must be asked from the
    // library handler to make sure the type is correct.
    designVLNV.setType(lh->getDocumentType(designVLNV));

    if (!getDesign(lh, designVLNV, compDesign, designConf))
    {
        return;
    }

    // Go through all component instances and search for programmable elements.
    foreach (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance, *compDesign->getComponentInstances())
    {
        if (!instance->isDraft())
        {
            QSharedPointer<AL_IPXACTModels::Document> libComp = lh->getModel(*instance->getComponentRef());
            QSharedPointer<AL_IPXACTModels::Component> childComp = libComp.staticCast<AL_IPXACTModels::Component>();

            if (childComp)
            {
                // Add the component to the system design only if it is a leaf component and has a CPU
                // or COM interfaces.
                if ((!childComp->isHierarchical() && childComp->isCpu()) || !childComp->getComInterfaces().isEmpty())
                {
                    QSharedPointer<AL_IPXACTModels::ComponentInstance> copy(new AL_IPXACTModels::ComponentInstance(*instance));

                    // Determine a unique name for the instance->
                    QString instanceName = instance->getInstanceName();
                    int runningNumber = 1;

                    while (getInstanceIndex(elements, instanceName) != -1)
                    {
                        instanceName = instance->getInstanceName() + "_" + QString::number(runningNumber);
                    }

                    copy->setInstanceName(instanceName);
                    elements.append(copy);
                }
                else
                {
                    QString view = "";

                    if (designConf != 0)
                    {
                        view = designConf->getActiveView(instance->getInstanceName());
                    }

                    // Otherwise parse the hierarchical components recursively.
                    parseProgrammableElementsV2(lh, childComp->getHierRef(view), elements);
                }
            }
        }
    }
}

//-----------------------------------------------------------------------------
// Function: addNewInstances()
//-----------------------------------------------------------------------------
void addNewInstancesV2(AL_KactusAPI::LibraryInterface* lh, QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > elements,
                       QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > > hwInstances,
                       QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > swInstances,
                       QList<QSharedPointer<AL_IPXACTModels::ApiInterconnection> > apiDependencies)
{
    foreach (QSharedPointer<AL_IPXACTModels::ComponentInstance> element, elements)
    {
        // Duplicate the component instance and set its import reference.
        QSharedPointer<AL_IPXACTModels::ComponentInstance> instance(new AL_IPXACTModels::ComponentInstance(element->getInstanceName(), 
            element->getComponentRef()));

        instance->setDisplayName(element->getDisplayName());
        instance->setDescription(element->getDescription()),
        instance->setUuid(element->getUuid());
        instance->setImported(true);

        // Import SW components from SW design if found.
        QSharedPointer<AL_IPXACTModels::Document const> libComp = lh->getModelReadOnly(*instance->getComponentRef());
        QSharedPointer<AL_IPXACTModels::Component const> component = libComp.staticCast<AL_IPXACTModels::Component const>();

        // Only hardware components are applicable in this loop.
        if (component->getImplementation() != AL_IPXACTModels::KactusAttribute::HW)
        {
            continue;
        }

        // Add the newly created HW component to the list of HW instances.
        hwInstances->append(instance);

        if (component != 0 && component->hasViews())
        {
            QSharedPointer<AL_IPXACTModels::Design const> swDesign;
            QSharedPointer<AL_IPXACTModels::DesignConfiguration const> swDesignConf;

            VLNV designVLNV = component->getHierRef();
            if (!getDesign(lh, designVLNV, swDesign, swDesignConf))
            {
                continue;
            }

            foreach (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance, *swDesign->getComponentInstances())
            {
                QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> ref = instance->getComponentRef();

                QSharedPointer<AL_IPXACTModels::Document> componentDoc = lh->getModel(*ref.data());
                QSharedPointer<AL_IPXACTModels::Component> swComponent = componentDoc.dynamicCast<AL_IPXACTModels::Component>();

                // Only software components are applicable in this loop.
                if (!instance->isDraft() &&
                    (!swComponent || swComponent->getImplementation() != AL_IPXACTModels::KactusAttribute::SW))
                {
                    continue;
                }

                instance->setPosition(QPointF());
                instance->setImported(true);
                instance->setMapping(element->getUuid());
                swInstances.append(instance);
            }

            foreach (QSharedPointer<AL_IPXACTModels::ApiInterconnection> dependency, swDesign->getApiConnections())
            {
                apiDependencies.append(dependency);
            }
        }
    }
}

//-----------------------------------------------------------------------------
// Function: generateSystemDesign()
//-----------------------------------------------------------------------------
void generateSystemDesignV2(AL_KactusAPI::LibraryInterface* lh, VLNV const& designVLNV, AL_IPXACTModels::Design& sysDesign)
{
    // Parse all programmable elements from the HW component.
    QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > elements;
    parseProgrammableElementsV2(lh, designVLNV, elements);

    // Add them as instances to the system design.
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > > 
        hwInstances(new QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> >());
    QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > swInstances;
    QList<QSharedPointer<AL_IPXACTModels::ApiInterconnection> > apiDependencies;
    addNewInstancesV2(lh, elements, hwInstances, swInstances, apiDependencies);

    sysDesign.setComponentInstances(hwInstances);
    sysDesign.getComponentInstances()->append(swInstances);
    sysDesign.setApiConnections(apiDependencies);
}

//-----------------------------------------------------------------------------
// Function: getMatchingApiDependency()
//-----------------------------------------------------------------------------
int getMatchingApiDependency(QList<QSharedPointer<AL_IPXACTModels::ApiInterconnection> > apiDependencies,
                             QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > swInstances,
                             QSharedPointer<AL_IPXACTModels::ApiInterconnection> dependency, QString const& mapping) 
{
    int index = -1;

    // Retrieve the full names for the connected components in the system design.
    QString startComponentReference = dependency->getStartInterface()->getComponentReference();
    QString startApiReference = dependency->getStartInterface()->getBusReference();
    int instanceIndex1 = getInstanceIndex(swInstances, startComponentReference, mapping);

    if (instanceIndex1 == -1)
    {
        return -1;
    }
    
    int instanceIndex2 = -1;

    QString endComponentReference = "";
    QString endApiReference = dependency->getEndInterface()->getBusReference();
    QSharedPointer<AL_IPXACTModels::ActiveInterface> activeEndInterface =
        dependency->getEndInterface().dynamicCast<AL_IPXACTModels::ActiveInterface>();
    if (activeEndInterface)
    {
        instanceIndex2 = getInstanceIndex(swInstances, endComponentReference, mapping);
    }

    if (instanceIndex2 == -1)
    {
        return -1;
    }

    // Search for a match in the list.
    for (int i = 0; i < apiDependencies.size(); ++i)
    {
        QSharedPointer<AL_IPXACTModels::ActiveInterface> listStartInterface = apiDependencies.at(i)->getStartInterface();
        QSharedPointer<AL_IPXACTModels::ActiveInterface> listEndInterface =
            apiDependencies.at(i)->getEndInterface().dynamicCast<AL_IPXACTModels::ActiveInterface>();
        if (listEndInterface)
        {
            if (listStartInterface->getComponentReference() == swInstances[instanceIndex1]->getInstanceName() &&
                listEndInterface->getComponentReference() == swInstances[instanceIndex2]->getInstanceName() &&
                listStartInterface->getBusReference() == startApiReference &&
                listEndInterface->getBusReference() == endApiReference)
            {
                index = i;
                break;
            }
        }
        else
        {
            break;
        }

    }

    return index;
}

//-----------------------------------------------------------------------------
// Function: updateSystemDesign()
//-----------------------------------------------------------------------------
void updateSystemDesignV2(AL_KactusAPI::LibraryInterface* lh, VLNV const& hwDesignVLNV, AL_IPXACTModels::Design& sysDesign,
                          QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConf)
{
    // Parse all programmable elements from the HW design.
    QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> >  elements;
    parseProgrammableElementsV2(lh, hwDesignVLNV, elements);

    // Reflect changes in the programmable elements to the system design.
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > > 
        hwInstances(new QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> >());
    QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > swInstances;
    QList<QSharedPointer<AL_IPXACTModels::ApiInterconnection> > apiDependencies;

    // 1. PHASE: Check already existing elements against the new list and remove those that
    // are no longer part of the new element list.
    foreach (QSharedPointer<AL_IPXACTModels::ComponentInstance> hwInstance, *sysDesign.getComponentInstances())
    {
        QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> ref = hwInstance->getComponentRef();

        QSharedPointer<AL_IPXACTModels::Document> componentDoc = lh->getModel(*ref.data());
        QSharedPointer<AL_IPXACTModels::Component> hwComponent = componentDoc.dynamicCast<AL_IPXACTModels::Component>();

        // Only hardware components are applicable in this loop.
        if (!hwComponent || hwComponent->getImplementation() != AL_IPXACTModels::KactusAttribute::HW)
        {
            continue;
        }

        // Imported ones should be checked.
        if (hwInstance->isImported())
        {
            // Search for the corresponding element in the new list based on the UUID.
            int index = getInstanceIndexByUUID(elements, hwInstance->getUuid());

            // If the element was removed, it is not added to the updated design.
            if (index == -1)
            {
                continue;
            }

            QSharedPointer<AL_IPXACTModels::ComponentInstance> instanceCopy(new AL_IPXACTModels::ComponentInstance(*hwInstance));
            instanceCopy->setComponentRef(elements[index]->getComponentRef());
            hwInstances->append(instanceCopy);

            // Remove the element from the element list since it has been processed.
            elements.removeAt(index);
        }
        else
        {
            // Non-imported instances are always kept.
            hwInstances->append(hwInstance);
        }
    }

    // 2. PHASE: Add fresh new elements.
    foreach (QSharedPointer<AL_IPXACTModels::ComponentInstance> element, elements)
    {
        // Duplicate the component instance and set its kts_hw_ref.
        QSharedPointer<AL_IPXACTModels::ComponentInstance> instance(new AL_IPXACTModels::ComponentInstance(element->getInstanceName(),
            element->getComponentRef()));
        instance->setDisplayName(element->getDisplayName());
        instance->setDescription(element->getDescription()); 
        instance->setUuid(element->getUuid());

        instance->setImported(true);

        hwInstances->append(instance);
    }

    QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > oldSWInstances;
    QList<QSharedPointer<AL_IPXACTModels::ApiInterconnection> > oldApiDependencies = sysDesign.getApiConnections();

    // 3. PHASE: Copy non-imported instances from the old list to the new list.
    foreach (QSharedPointer<AL_IPXACTModels::ComponentInstance> swInstance, *sysDesign.getComponentInstances())
    {
        QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> ref = swInstance->getComponentRef();

        QSharedPointer<AL_IPXACTModels::Document> componentDoc = lh->getModel(*ref.data());
        QSharedPointer<AL_IPXACTModels::Component> swComponent = componentDoc.dynamicCast<AL_IPXACTModels::Component>();

        // Only software components are applicable in this loop.
        if (!swInstance->isDraft() &&
            (!swComponent || swComponent->getImplementation() != AL_IPXACTModels::KactusAttribute::SW))
        {
            continue;
        }

        if (!swInstance->isImported())
        {
            swInstances.append(swInstance);
        }

        oldSWInstances.append(swInstance);
    }

    // 4. PHASE: Parse SW designs from active SW views to retrieve the imported SW instances.
    foreach (QSharedPointer<AL_IPXACTModels::ComponentInstance> hwInstance, *hwInstances)
    {
        QSharedPointer<AL_IPXACTModels::Document const> libComp = lh->getModelReadOnly(*hwInstance->getComponentRef());
        QSharedPointer<AL_IPXACTModels::Component const> component = libComp.staticCast<AL_IPXACTModels::Component const>();

        QString viewName = "";

        if (designConf != 0)
        {
            viewName = designConf->getActiveView(hwInstance->getInstanceName());
        }

        if (component != 0)
        {
            QSharedPointer<AL_IPXACTModels::Design const> swDesign;
            QSharedPointer<AL_IPXACTModels::DesignConfiguration const> swDesignConf;

            VLNV designVLNV = component->getHierRef(viewName);

            if (!getDesign(lh, designVLNV, swDesign, swDesignConf))
            {
                continue;
            }

            foreach (QSharedPointer<AL_IPXACTModels::ComponentInstance> swInstance, *swDesign->getComponentInstances())
            {
                QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> ref = swInstance->getComponentRef();

                QSharedPointer<AL_IPXACTModels::Document> componentDoc = lh->getModel(*ref.data());
                QSharedPointer<AL_IPXACTModels::Component> swComponent = componentDoc.dynamicCast<AL_IPXACTModels::Component>();

                // Only software components are applicable in this loop.
                if (!swInstance->isDraft() &&
                    (!swComponent || swComponent->getImplementation() != AL_IPXACTModels::KactusAttribute::SW))
                {
                    continue;
                }

                // Check if the instance already exists in the old system design.
                int index = getInstanceIndex(oldSWInstances, swInstance->getInstanceName(), hwInstance->getUuid());

                if (index != -1 && oldSWInstances[index]->isImported())
                {
                    swInstance = oldSWInstances[index];
                    swInstance->setComponentRef(swInstance->getComponentRef());

                    swInstances.append(swInstance);
                    oldSWInstances.removeAt(index);
                }
                else
                {
                    // Otherwise add the SW instance as a fresh new one.
                    swInstance->setPosition(QPointF());
                    swInstance->setImportRef(swInstance->getInstanceName());
                    swInstance->setMapping(hwInstance->getUuid());
                    swInstance->setDisplayName(swInstance->getInstanceName());
                    swInstance->setInstanceName(hwInstance->getInstanceName() + "_" + swInstance->getInstanceName());
                    swInstances.append(swInstance);
                }
            }

            foreach (QSharedPointer<AL_IPXACTModels::ApiInterconnection> dependency, swDesign->getApiConnections())
            {
                int connIndex = getMatchingApiDependency(oldApiDependencies, swInstances,
                                                         dependency, hwInstance->getInstanceName());

                if (connIndex != -1 && oldApiDependencies[connIndex]->isImported())
                {
                    apiDependencies.append(oldApiDependencies[connIndex]);
                    oldApiDependencies.removeAt(connIndex);
                }
                else
                {
                    dependency->setName(hwInstance->getInstanceName() + "_" + dependency->name());
                    QSharedPointer<AL_IPXACTModels::ActiveInterface> startInterface = dependency->getStartInterface();
                    QString startInterfaceComponentRef = hwInstance->getInstanceName() + "_" +
                        startInterface->getComponentReference();

                    QSharedPointer<AL_IPXACTModels::ActiveInterface> newStartInterface (
                        new AL_IPXACTModels::ActiveInterface(startInterfaceComponentRef, startInterface->getBusReference()));
                    dependency->setStartInterface(newStartInterface);

                    QSharedPointer<AL_IPXACTModels::ActiveInterface> activeEndInterface =
                        dependency->getEndInterface().dynamicCast<AL_IPXACTModels::ActiveInterface>();
                    if (activeEndInterface)
                    {
                        QString endInterfaceComponentRef =
                            hwInstance->getInstanceName() + "_" + activeEndInterface->getComponentReference();

                        QSharedPointer<AL_IPXACTModels::ActiveInterface> newEndInterface (
                            new AL_IPXACTModels::ActiveInterface(endInterfaceComponentRef, activeEndInterface->getBusReference()));
                        dependency->setInterface(newEndInterface);
                    }

                    dependency->setImported(true);
                    apiDependencies.append(dependency);
                }
            }
        }
    }

    // 5. PHASE: Copy non-imported API dependencies from the old list to the new list.
    foreach (QSharedPointer<AL_IPXACTModels::ApiInterconnection> dependency, oldApiDependencies)
    {
        if (!dependency->isImported())
        {
            apiDependencies.append(dependency);
        }
    }

    sysDesign.setComponentInstances(hwInstances);
    sysDesign.getComponentInstances()->append(swInstances);
    sysDesign.setApiConnections(apiDependencies);
}

}; // end of 'namespace AL_UI'
