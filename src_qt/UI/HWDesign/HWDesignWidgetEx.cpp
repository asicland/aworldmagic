//-----------------------------------------------------------------------------
// File: HWDesignWidgetEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author:
// Date:
//
// Description:
// HWDesignWidgetEx is used to edit and view one design
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/HWDesignWidgetEx.h>

#include <AL_Comm/NameGenerationPolicy.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>

#include <IPXACTModels/generaldeclarations.h>

#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Component/ComponentInstantiation.h>
#include <IPXACTModels/Component/File.h>
#include <IPXACTModels/Component/FileSet.h>
#include <IPXACTModels/Component/Model.h>
#include <IPXACTModels/Component/View.h>

#include <IPXACTModels/common/TagData.h>

#include <IPXACTModels/Design/AdHocConnection.h>
#include <IPXACTModels/Design/Design.h>

#include <IPXACTModels/designConfiguration/DesignConfiguration.h>

#include <KactusAPI/ComponentParameterFinder.h>
#include <KactusAPI/IPXactSystemVerilogParser.h>
#include <KactusAPI/LibraryInterface.h>

#include <UI/Common/GenericEditProvider.h>

#include <UI/Common/Association/Association.h>
#include <UI/Common/Association/AssociationRemoveCommand.h>

#include <UI/Common/StickyNote/StickyNote.h>

#include <UI/Dialogs/newObjectDialog/NewObjectDialog.h>

#include <UI/HWDesign/ActiveBusInterfaceItemEx.h>
#include <UI/HWDesign/ActivePortItemEx.h>
#include <UI/HWDesign/AdHocConnectionItemEx.h>
#include <UI/HWDesign/HierarchicalBusInterfaceItemEx.h>
#include <UI/HWDesign/HierarchicalPortItemEx.h>
#include <UI/HWDesign/HWComponentItemEx.h>
#include <UI/HWDesign/HWConnectionEx.h>
#include <UI/HWDesign/HWDesignDiagramEx.h>

#include <UI/HWDesign/undoCommands/AdHocVisibilityChangeCommandEx.h>
#include <UI/HWDesign/undoCommands/AdHocConnectionDeleteCommandEx.h>
#include <UI/HWDesign/undoCommands/AdHocTieOffConnectionDeleteCommand.h>
#include <UI/HWDesign/undoCommands/ComponentDeleteCommandEx.h>
#include <UI/HWDesign/undoCommands/ConnectionDeleteCommandEx.h>
#include <UI/HWDesign/undoCommands/InterfaceDeleteCommandEx.h>
#include <UI/HWDesign/undoCommands/PortDeleteCommandEx.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::HWDesignWidgetEx()
    //-----------------------------------------------------------------------------
    HWDesignWidgetEx::HWDesignWidgetEx(AL_KactusAPI::LibraryInterface* designInterface,
        AL_KactusAPI::LibraryInterface* libraryInterface,
        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> designAndIsntancesParameterFinder,
        QSharedPointer<AL_KactusAPI::ListParameterFinder> designParameterFinder, QWidget* parent) :
        DesignWidgetEx(designInterface, libraryInterface, parent),
        expressionParser_(),
        designInterface_(designInterface),
        libraryInterface_(libraryInterface)
    {
        // update the supported windows
        supportedWindows_ = (supportedWindows_ | CONFIGURATIONWINDOW | CONNECTIONWINDOW | INTERFACEWINDOW |
            INSTANCEWINDOW | ADHOC_WINDOW | DESIGNPARAMETERSWINDOW);

        setDiagram(new HWDesignDiagramEx(designInterface,
            libraryInterface,
            getEditProvider(),
            designAndIsntancesParameterFinder,
            designParameterFinder,
            this));
        //    getDiagram()->setProtection(false);
        getDiagram()->setMode(MODE_SELECT);

        QSharedPointer<AL_KactusAPI::ComponentParameterFinder> parameterFinder(new AL_KactusAPI::ComponentParameterFinder(getEditedComponent()));
        expressionParser_ = QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser>(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder));
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::~HWDesignWidgetEx()
    //-----------------------------------------------------------------------------
    HWDesignWidgetEx::~HWDesignWidgetEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::setDesign()
    //-----------------------------------------------------------------------------
    bool HWDesignWidgetEx::setDesign(VLNV const& vlnv, QString const& viewName)
    {
        // Changed: 14.10.2026 — contentChanged stays on DesignDiagramEx. The receiver is TabDocument::signalContentChanged.
        disconnect(getDiagram(), &DesignDiagramEx::contentChanged, this, &HWDesignWidgetEx::signalContentChanged);

        // if vlnv and view name was defined which means that an existing component is opened
        if (vlnv.isValid() && !viewName.isEmpty())
        {
            // if vlnv is writeSucceeded and the type is component
            if (vlnv.isValid() && vlnv.getType() == VLNV::COMPONENT) {

                // create model
                QSharedPointer<AL_IPXACTModels::Document> libComponent = getDesignInterface()->getModel(vlnv);
                QSharedPointer<AL_IPXACTModels::Component> comp = libComponent.staticCast<AL_IPXACTModels::Component>();

                if (comp == 0 || !setDesign(comp, viewName))
                {
                    return false;
                }
            }
        }
        // if vlnv was writeSucceeded but view is empty then should create a new design for the component
        else if (vlnv.isValid() && viewName.isEmpty())
        {
            Q_ASSERT(getDesignInterface()->contains(vlnv));
            Q_ASSERT(getDesignInterface()->getDocumentType(vlnv) == VLNV::COMPONENT);

            QSharedPointer<AL_IPXACTModels::Document> libComp = getDesignInterface()->getModel(vlnv);
            QSharedPointer<AL_IPXACTModels::Component> comp = libComp.staticCast<AL_IPXACTModels::Component>();

            // get the directory path where the component's xml file is located
            const QString xmlPath = getDesignInterface()->getPath(vlnv);
            QFileInfo xmlInfo(xmlPath);
            const QString dirPath = xmlInfo.absolutePath();

            createDesignForComponent(comp, dirPath);
        }
        // if vlnv was not defined (a new hierarchical component is created)
        else
        {
            if (!createEmptyDesign(vlnv))
            {
                return false;
            }
        }

        // disable the save at startup
        // Changed: 14.10.2026 — contentChanged stays on DesignDiagramEx. The receiver is TabDocument::signalContentChanged.
        connect(getDiagram(), &DesignDiagramEx::contentChanged, this, &HWDesignWidgetEx::signalContentChanged, Qt::UniqueConnection);
        connect(getDiagram(), SIGNAL(modeChanged(DrawMode)), this, SIGNAL(modeChanged(DrawMode)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(false);

        setDocumentType("HW Design");
        //    setDocumentName(QString("[%3] %1 (%2)").arg(getIdentifyingVLNV().getName()).arg(getIdentifyingVLNV().getVersion()).arg(designInterface_->getType()));
        setDocumentName(QString("%1 (%2)").arg(getIdentifyingVLNV().getName()).arg(getIdentifyingVLNV().getVersion()));

        emit clearItemSelection();

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::setDesign()
    //-----------------------------------------------------------------------------
    bool HWDesignWidgetEx::setDesign(QSharedPointer<AL_IPXACTModels::Component> component, QString const& viewName)
    {
        QSharedPointer<AL_IPXACTModels::View> openView(0);
        foreach(QSharedPointer<AL_IPXACTModels::View> view, *component->getViews())
        {
            if (view->name() == viewName)
            {
                openView = view;
                break;
            }
        }

        if (!openView || !openView->isHierarchical())
        {
            return false;
        }

        QSharedPointer<AL_IPXACTModels::Design> design;
        QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConfiguration;

        if (!openView->getDesignConfigurationInstantiationRef().isEmpty())
        {
            VLNV configurationVLNV;

            foreach(QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> configuration, *component->getDesignConfigurationInstantiations())
            {
                if (configuration->name() == openView->getDesignConfigurationInstantiationRef())
                {
                    configurationVLNV = *configuration->getDesignConfigurationReference();
                }
            }

            designConfiguration = getDesignInterface()->getModel(configurationVLNV).dynamicCast<AL_IPXACTModels::DesignConfiguration>();
            if (designConfiguration)
            {
                design = getDesignInterface()->getModel(designConfiguration->getDesignRef()).dynamicCast<AL_IPXACTModels::Design>();
            }

            if (!design)
            {
                //            emit errorMessage(tr("Component %1 did not contain a hierarchical view").arg(component->getVlnv().getName()));
                return false;
            }
        }
        else if (!openView->getDesignInstantiationRef().isEmpty())
        {
            VLNV designVLNV;

            foreach(QSharedPointer<AL_IPXACTModels::DesignInstantiation> designInstantiation, *component->getDesignInstantiations())
            {
                if (designInstantiation->name() == openView->getDesignInstantiationRef())
                {
                    designVLNV = *designInstantiation->getDesignReference();
                }
            }

            design = getDesignInterface()->getModel(designVLNV).dynamicCast<AL_IPXACTModels::Design>();
            if (!design)
            {
                //            emit errorMessage(tr("VLNV %1 was not found in library.").arg(designVLNV.toString()));
                return false;
            }
        }

        if (!getDiagram()->setDesign(component, viewName, design, designConfiguration))
        {
            return false;
        }

        DesignWidgetEx::setDesign(component, viewName);
        //    setDocumentName(QString("[%3] %1 (%2)").arg(getIdentifyingVLNV().getName()).arg(getIdentifyingVLNV().getVersion()).arg(designInterface_->getType()));
        setDocumentName(QString("%1 (%2)").arg(getIdentifyingVLNV().getName()).arg(getIdentifyingVLNV().getVersion()));

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::saveAs()
    //-----------------------------------------------------------------------------
    bool HWDesignWidgetEx::saveAs()
    {
        VLNV oldVLNV = getEditedComponent()->getVlnv();

        // Ask the user for a new VLNV along with attributes and directory.
        AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier = getEditedComponent()->getHierarchy();
        AL_IPXACTModels::KactusAttribute::Firmness firmness = getEditedComponent()->getFirmness();
        QVector<AL_IPXACTModels::TagData> tags = getEditedComponent()->getTags();

        VLNV vlnv;

        QString directory;
        if (!NewObjectDialog::saveAsDialog(
            this, getDesignInterface(), oldVLNV, prodHier, firmness, tags, vlnv, directory))
        {
            return false;
        }

        // create the vlnv for design and design configuration
        VLNV designVLNV(VLNV::DESIGN, vlnv.getVendor(), vlnv.getLibrary(),
            vlnv.getName().remove(".comp") + ".design", vlnv.getVersion());
        VLNV desConfVLNV(VLNV::DESIGNCONFIGURATION, vlnv.getVendor(), vlnv.getLibrary(),
            vlnv.getName().remove(".comp") + ".designcfg", vlnv.getVersion());

        // create the design
        QSharedPointer<AL_IPXACTModels::Design> design;
        QSharedPointer<AL_IPXACTModels::Component> oldComponent = getEditedComponent();

        // make a copy of the hierarchical component
        QSharedPointer<AL_IPXACTModels::Component> topComponent(new AL_IPXACTModels::Component(*oldComponent));
        setEditedComponent(topComponent);

        // set the new vlnv for the component
        topComponent->setVlnv(vlnv);

        QSharedPointer<AL_IPXACTModels::View> openView(0);
        foreach(QSharedPointer<AL_IPXACTModels::View> view, *topComponent->getViews())
        {
            if (view->name() == getOpenViewName())
            {
                openView = view;
                break;
            }
        }

        QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConf = getDiagram()->getDesignConfiguration();

        // if design configuration is used
        if (designConf)
        {
            // make a copy of the design configuration
            designConf = QSharedPointer<AL_IPXACTModels::DesignConfiguration>(new AL_IPXACTModels::DesignConfiguration(*designConf));
            designConf->setVlnv(desConfVLNV);
            designConf->setDesignRef(designVLNV);

            foreach(QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> configuration,
                *topComponent->getDesignConfigurationInstantiations())
            {
                if (configuration->name() == openView->getDesignConfigurationInstantiationRef())
                {
                    configuration->setDesignConfigurationReference(QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(
                        new AL_IPXACTModels::ConfigurableVLNVReference(desConfVLNV)));
                }
            }

            design = getDiagram()->getDesign();
        }
        // if component does not use design configuration then it references directly to design
        else
        {
            foreach(QSharedPointer<AL_IPXACTModels::DesignInstantiation> designInstantiation, *topComponent->getDesignInstantiations())
            {
                if (designInstantiation->name() == openView->getDesignInstantiationRef())
                {
                    designInstantiation->setDesignReference(QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(
                        new AL_IPXACTModels::ConfigurableVLNVReference(designVLNV)));
                }
            }

            design = getDiagram()->getDesign();
        }

        if (design == 0)
        {
            return false;
        }

        design = QSharedPointer<AL_IPXACTModels::Design>(new AL_IPXACTModels::Design(*design));
        design->setVlnv(designVLNV);

        // update the hierarchical bus interfaces of the top-component
        getDiagram()->updateHierComponent();

        // get the paths to the original xml file
        QFileInfo sourceInfo(getDesignInterface()->getPath(oldComponent->getVlnv()));
        QString sourcePath = sourceInfo.absolutePath();

        // update the file paths and copy necessary files
        updateFiles(topComponent, sourcePath, directory);

        // create the files for the documents

        bool writeSucceeded = true;

        getDesignInterface()->beginSave();

        // if design configuration is used then write it.
        if (designConf && !getDesignInterface()->writeModelToFile(directory, designConf))
        {
            writeSucceeded = false;
        }

        if (!getDesignInterface()->writeModelToFile(directory, design))
        {
            writeSucceeded = false;
        }

        if (!getDesignInterface()->writeModelToFile(directory, topComponent))
        {
            writeSucceeded = false;
        }

        getDesignInterface()->endSave();

        if (writeSucceeded)
        {
            //        setDocumentName("[" + designInterface_->getType() + "] }" +getEditedComponent()->getVlnv().getName() + " (" +
            //            getEditedComponent()->getVlnv().getVersion() + ")");

            setDocumentName(getEditedComponent()->getVlnv().getName() + " (" +
                getEditedComponent()->getVlnv().getVersion() + ")");

            return TabDocument::saveAs();
        }
        else
        {
            //		emit errorMessage(tr("Error saving design to disk."));
            return false;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::keyPressEvent()
    //-----------------------------------------------------------------------------
    void HWDesignWidgetEx::keyPressEvent(QKeyEvent* event)
    {
        // Handler delete events if the document is not protected.
        if (!isProtected() && event->key() == Qt::Key_Delete)
        {
            onDeleteSelectedItems();
        }
        else
        {
            TabDocument::keyPressEvent(event);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::onDeleteSelectedItems()
    //-----------------------------------------------------------------------------
    void HWDesignWidgetEx::onDeleteSelectedItems()
    {
        QList<QGraphicsItem*> selectedItems = getDiagram()->selectionItemsByAuthority();

        if (selectedItems.empty())
        {
            return;
        }

        int type = getDiagram()->getCommonItemType(selectedItems);

        if (type == HWComponentItemEx::Type)
        {
            deleteSelectedComponentItems(selectedItems);
        }
        else if (type == HierarchicalBusInterfaceItemEx::Type)
        {
            deleteSelectedBusInterfaceItems(selectedItems);
        }
        else if (type == ActiveBusInterfaceItemEx::Type)
        {
            deleteSelectedBusPortItems(selectedItems);
        }
        else if (type == HWConnectionEx::Type)
        {
            deleteSelectedHWConnectionItems(selectedItems);
        }
        else if (type == AdHocConnectionItemEx::Type)
        {
            deleteSelectedAdHocConnectionItems(selectedItems);
        }
        else if (type == HierarchicalPortItemEx::Type)
        {
            deleteSelectedAdhocInterfaces(selectedItems);
        }
        else if (type == ActivePortItemEx::Type)
        {
            deleteSelectedAdHocPorts(selectedItems);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::deleteSelectedComponentItems()
    //-----------------------------------------------------------------------------
    void HWDesignWidgetEx::deleteSelectedComponentItems(QList<QGraphicsItem*> selectedItems)
    {
        HWDesignDiagramEx* hwDiagram = dynamic_cast<HWDesignDiagramEx*>(getDiagram());
        if (hwDiagram == 0)
        {
            return;
        }

        hwDiagram->clearSelection();

        QSharedPointer<QUndoCommand> deleteCommand(new QUndoCommand());

        foreach(QGraphicsItem * selected, selectedItems)
        {
            HWComponentItemEx* component = static_cast<HWComponentItemEx*>(selected);

            if (component == 0)
            {
                continue;
            }

            ComponentDeleteCommandEx* componentDeleteCommand = new ComponentDeleteCommandEx(
                hwDiagram,
                component,
                deleteCommand.data());

            connect(componentDeleteCommand, SIGNAL(componentInstanceRemoved(ComponentItemEx*)),
                this, SIGNAL(componentInstanceRemoved(ComponentItemEx*)), Qt::UniqueConnection);
            connect(componentDeleteCommand, SIGNAL(componentInstantiated(ComponentItemEx*)),
                this, SIGNAL(componentInstantiated(ComponentItemEx*)), Qt::UniqueConnection);

            componentDeleteCommand->redo();

            foreach(Association * association, component->getAssociations())
            {
                QUndoCommand* associationDeleteCommand =
                    new AssociationRemoveCommand(association, hwDiagram, componentDeleteCommand);
                associationDeleteCommand->redo();
            }
        }

        if (deleteCommand->childCount() > 0)
        {
            getEditProvider()->addCommand(deleteCommand);
        }

        finalizeDiagramSelectionAfterDelete();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::deleteSelectedBusInterfaceItems()
    // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox (port list in body).
    //-----------------------------------------------------------------------------
    void HWDesignWidgetEx::deleteSelectedBusInterfaceItems(QList<QGraphicsItem*> selectedItems)
    {
        // Enumerate all ports that are part of the selected bus interfaces.
        QStringList ports;

        foreach(QGraphicsItem * selected, selectedItems)
        {
            HierarchicalBusInterfaceItemEx* diagIf = static_cast<HierarchicalBusInterfaceItemEx*>(selected);

            foreach(QString portName, diagIf->getBusInterface()->getAllMappedPhysicalPorts())
            {
                if (!ports.contains(portName))
                {
                    ports.append(portName);
                }
            }
        }

        // Ask confirmation for port deletion from the user if there were ports in any of the bus interfaces.
        bool removePorts = false;

        if (!ports.isEmpty())
        {
            QWidget* const owner = window() != nullptr ? window() : this;
            QStringList textList(tr("Interface ports:"));
            foreach (QString port, ports)
            {
                textList.append("* " + port);
            }
            // Changed: 14.09.2026 — Metro ShowYesNo; former QMessageBox details are the body.
            removePorts = (MetroMessageDialog::ShowYesNo(
                owner,
                tr("Do you want to delete also the ports that are part of the interfaces?"),
                textList.join("\n")) == EMessageDialogResult::Affirmative);
        }

        // Delete the interfaces.
        getDiagram()->clearSelection();
        QSharedPointer<QUndoCommand> cmd(new QUndoCommand());

        foreach(QGraphicsItem * selected, selectedItems)
        {
            HierarchicalBusInterfaceItemEx* diagIf = static_cast<HierarchicalBusInterfaceItemEx*>(selected);

            InterfaceDeleteCommandEx* childCmd = new InterfaceDeleteCommandEx(getDiagram(), diagIf, removePorts, cmd.data());

            connect(childCmd, SIGNAL(interfaceDeleted()), this, SIGNAL(clearItemSelection()), Qt::UniqueConnection);

            childCmd->redo();
        }

        getEditProvider()->addCommand(cmd);
        finalizeDiagramSelectionAfterDelete();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::deleteSelectedBusPortItems()
    // Changed: 24.10.2026 — Existing bus ports use PortDeleteCommandEx. Mapped
    // physical ports are deleted only after the same confirmation as Top I/O.
    //-----------------------------------------------------------------------------
    void HWDesignWidgetEx::deleteSelectedBusPortItems(QList<QGraphicsItem*> selectedItems)
    {
        QStringList ports;
        bool hasPersistentPort = false;

        foreach(QGraphicsItem * selected, selectedItems)
        {
            ActiveBusInterfaceItemEx* port = static_cast<ActiveBusInterfaceItemEx*>(selected);
            if (port->isTemporary() || port->getBusInterface().isNull())
            {
                continue;
            }

            hasPersistentPort = true;
            foreach(QString portName, port->getBusInterface()->getAllMappedPhysicalPorts())
            {
                if (!ports.contains(portName))
                {
                    ports.append(portName);
                }
            }
        }

        bool removePorts = false;
        if (hasPersistentPort && !ports.isEmpty())
        {
            QWidget* const owner = window() != nullptr ? window() : this;
            QStringList textList(tr("Interface ports:"));
            foreach(QString port, ports)
            {
                textList.append("* " + port);
            }

            // Changed: 24.10.2026 — Ask before deleting mapped physical ports.
            removePorts = (MetroMessageDialog::ShowYesNo(
                owner,
                tr("Do you want to delete also the ports that are part of the interfaces?"),
                textList.join("\n")) == EMessageDialogResult::Affirmative);
        }

        getDiagram()->clearSelection();
        QSharedPointer<QUndoCommand> cmd(new QUndoCommand());

        foreach(QGraphicsItem * selected, selectedItems)
        {
            ActiveBusInterfaceItemEx* port = static_cast<ActiveBusInterfaceItemEx*>(selected);

            // Changed: 24.10.2026 — Temporary ports keep mapped-port deletion.
            // Persistent ports delete mapped ports only when the user confirms.
            bool const removeMappedPorts = port->isTemporary() || removePorts;
            QUndoCommand* childCmd = new PortDeleteCommandEx(getDiagram(), port, cmd.data(), removeMappedPorts);
            childCmd->redo();
        }

        getEditProvider()->addCommand(cmd);
        finalizeDiagramSelectionAfterDelete();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::deleteSelectedHWConnectionItems()
    //-----------------------------------------------------------------------------
    void HWDesignWidgetEx::deleteSelectedHWConnectionItems(QList<QGraphicsItem*> selectedItems)
    {
        getDiagram()->clearSelection();
        QSharedPointer<QUndoCommand> cmd(new QUndoCommand());

        foreach(QGraphicsItem * selected, selectedItems)
        {
            HWConnectionEx* conn = static_cast<HWConnectionEx*>(selected);
            HWConnectionEndPointEx* endpoint1 = static_cast<HWConnectionEndPointEx*>(conn->endpoint1());
            HWConnectionEndPointEx* endpoint2 = static_cast<HWConnectionEndPointEx*>(conn->endpoint2());

            QUndoCommand* childCmd = new ConnectionDeleteCommandEx(getDiagram(), conn, cmd.data());
            childCmd->redo();

            if (endpoint1->isInvalid())
            {
                QUndoCommand* childCmd = 0;

                if (endpoint1->type() == ActiveBusInterfaceItemEx::Type)
                {
                    childCmd = new PortDeleteCommandEx(getDiagram(), endpoint1, cmd.data());
                }
                else
                {
                    childCmd = new InterfaceDeleteCommandEx(
                        getDiagram(), static_cast<HierarchicalBusInterfaceItemEx*>(endpoint1), false, cmd.data());
                }

                childCmd->redo();
            }

            if (endpoint2->isInvalid())
            {
                QUndoCommand* childCmd = 0;

                if (endpoint2->type() == ActiveBusInterfaceItemEx::Type)
                {
                    childCmd = new PortDeleteCommandEx(getDiagram(), endpoint2, cmd.data());
                }
                else
                {
                    childCmd = new InterfaceDeleteCommandEx(
                        getDiagram(), static_cast<HierarchicalBusInterfaceItemEx*>(endpoint2), false, cmd.data());
                }

                childCmd->redo();
            }
        }

        getEditProvider()->addCommand(cmd);
        finalizeDiagramSelectionAfterDelete();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::deleteSelectedAdHocConnectionItems()
    //-----------------------------------------------------------------------------
    void HWDesignWidgetEx::deleteSelectedAdHocConnectionItems(QList<QGraphicsItem*> selectedItems)
    {
        getDiagram()->clearSelection();
        QSharedPointer<QUndoCommand> cmd(new QUndoCommand());

        foreach(QGraphicsItem * selected, selectedItems)
        {
            AdHocConnectionItemEx* conn = static_cast<AdHocConnectionItemEx*>(selected);

            QUndoCommand* childCmd = new AdHocConnectionDeleteCommandEx(getDiagram(), conn, cmd.data());
            childCmd->redo();
        }

        getEditProvider()->addCommand(cmd);
        finalizeDiagramSelectionAfterDelete();
    }

    // Changed: 22.10.2026 — Hide hierarchical ad-hoc ports that still exist on the
    // component, and delete a sole tie-off that references the port. The component
    // port definition is kept.
    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::deleteSelectedAdhocInterfaces()
    //-----------------------------------------------------------------------------
    void HWDesignWidgetEx::deleteSelectedAdhocInterfaces(QList<QGraphicsItem*> selectedItems)
    {
        QList<HierarchicalPortItemEx*> adhocDeleteList;

        foreach(QGraphicsItem * selected, selectedItems)
        {
            HierarchicalPortItemEx* adhocItem = static_cast<HierarchicalPortItemEx*>(selected);
            // Changed: 22.10.2026 — A port that exists on the component is still removed
            // from this design canvas.
            if (adhocItem != 0)
            {
                adhocDeleteList.append(adhocItem);
            }
        }

        if (!adhocDeleteList.isEmpty())
        {
            getDiagram()->clearSelection();

            QSharedPointer<QUndoCommand> parentCommand(new QUndoCommand());
            // Design that owns tie-off ad-hoc connections for these top-level ports. Added: 22.10.2026
            QSharedPointer<AL_IPXACTModels::Design> containingDesign = getDiagram()->getDesign();

            foreach(HierarchicalPortItemEx * interfaceItem, adhocDeleteList)
            {
                QUndoCommand* visibilityCommand = new AdHocVisibilityChangeCommandEx(
                    getDiagram(), interfaceItem->name(), false, parentCommand.data());

                // Changed: 22.10.2026 — Remove a tie-off whose only port reference is this port.
                if (containingDesign && containingDesign->getAdHocConnections())
                {
                    foreach (QSharedPointer<AL_IPXACTModels::AdHocConnection> connection,
                        *containingDesign->getAdHocConnections())
                    {
                        if (!connection || connection->getTiedValue().isEmpty())
                        {
                            continue;
                        }

                        // Tie-off stored on the single internal port reference. Added: 22.10.2026
                        const bool matchesInternal =
                            connection->getInternalPortReferences() &&
                            connection->getInternalPortReferences()->size() == 1 &&
                            connection->getExternalPortReferences() &&
                            connection->getExternalPortReferences()->isEmpty() &&
                            connection->getInternalPortReferences()->first()->getPortRef() == interfaceItem->name();

                        // Tie-off stored on the single external (top-level) port reference. Added: 22.10.2026
                        const bool matchesExternal =
                            connection->getExternalPortReferences() &&
                            connection->getExternalPortReferences()->size() == 1 &&
                            connection->getInternalPortReferences() &&
                            connection->getInternalPortReferences()->isEmpty() &&
                            connection->getExternalPortReferences()->first()->getPortRef() == interfaceItem->name();

                        if (matchesInternal || matchesExternal)
                        {
                            new AdHocTieOffConnectionDeleteCommand(
                                containingDesign, connection, visibilityCommand);
                        }
                    }
                }
            }

            parentCommand->redo();

            getEditProvider()->addCommand(parentCommand);
            finalizeDiagramSelectionAfterDelete();
        }
    }

    // Changed: 22.10.2026 — Hide component ad-hoc ports that still exist on the
    // component. Instance visibility is cleared by the existing hide command.
    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::deleteSelectedAdHocPorts()
    //-----------------------------------------------------------------------------
    void HWDesignWidgetEx::deleteSelectedAdHocPorts(QList<QGraphicsItem*> selectedItems)
    {
        QList<ActivePortItemEx*> adhocDeleteList;
        foreach(QGraphicsItem * selected, selectedItems)
        {
            ActivePortItemEx* adHocItem = static_cast<ActivePortItemEx*>(selected);
            // Changed: 22.10.2026 — A port that exists on the component is still hidden
            // on this component instance.
            if (adHocItem != 0)
            {
                adhocDeleteList.append(adHocItem);
            }
        }

        if (!adhocDeleteList.isEmpty())
        {
            HWComponentItemEx* containingItem = dynamic_cast<HWComponentItemEx*>(adhocDeleteList.first()->parentItem());
            if (containingItem)
            {
                getDiagram()->clearSelection();

                QSharedPointer<QUndoCommand> parentCommand(new QUndoCommand());
                foreach(ActivePortItemEx * portItem, adhocDeleteList)
                {
                    new AdHocVisibilityChangeCommandEx(containingItem, portItem->name(), false, parentCommand.data());
                }

                parentCommand->redo();

                getEditProvider()->addCommand(parentCommand);
                finalizeDiagramSelectionAfterDelete();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::createEmptyDesign()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Component> HWDesignWidgetEx::createEmptyDesign(VLNV const& prevlnv)
    {
        VLNV vlnv;
        QString path;

        if (prevlnv.isValid() && getDesignInterface()->contains(prevlnv))
        {
            vlnv = prevlnv;
            path = getDesignInterface()->getPath(prevlnv);

            QFileInfo info(path);
            path = info.absolutePath();
        }
        else
        {
            NewObjectDialog newDesignDialog(getDesignInterface(), VLNV::COMPONENT, true, parentWidget());
            newDesignDialog.setVLNV(prevlnv);
            newDesignDialog.exec();

            if (newDesignDialog.result() == QDialog::Rejected)
            {
                return QSharedPointer<AL_IPXACTModels::Component>();
            }

            vlnv = newDesignDialog.getVLNV();
            path = newDesignDialog.getPath();
        }

        QSharedPointer<AL_IPXACTModels::Component> newComponent;

        if (getDesignInterface()->contains(prevlnv))
        {
            // find the component
            QSharedPointer<AL_IPXACTModels::Document> libComp = getDesignInterface()->getModel(prevlnv);
            newComponent = libComp.staticCast<AL_IPXACTModels::Component>();

            Q_ASSERT_X(newComponent, "HWDesignWidgetEx::createEmptyDesign",
                "The selected library item has to be component");
        }
        else
        {
            // create the component
            newComponent = QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component(vlnv));
        }

        getDesignInterface()->writeModelToFile(path, newComponent);

        createDesignForComponent(newComponent, path);

        return newComponent;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::createDesignForComponent()
    //-----------------------------------------------------------------------------
    void HWDesignWidgetEx::createDesignForComponent(QSharedPointer<AL_IPXACTModels::Component> component, const QString& dirPath)
    {
        VLNV vlnv = component->getVlnv();

        // create a unique vlnv for the design
        VLNV designVLNV(VLNV::DESIGN, vlnv.getVendor(), vlnv.getLibrary(),
            vlnv.getName().remove(".comp") + ".design", vlnv.getVersion());

        int runningNumber = 1;
        QString version = designVLNV.getVersion();

        // if vlnv is reserved then add "(<number>)" to end of version field
        while (getDesignInterface()->contains(designVLNV))
        {
            ++runningNumber;
            designVLNV.setVersion(version + "(" + QString::number(runningNumber) + ")");
        }

        // create a unique vlnv for the design configuration
        VLNV desConfVLNV(VLNV::DESIGNCONFIGURATION, vlnv.getVendor(), vlnv.getLibrary(),
            vlnv.getName().remove(".comp") + ".designcfg", vlnv.getVersion());

        runningNumber = 1;
        version = desConfVLNV.getVersion();

        // if vlnv is reserved then add "(<number>)" to end of version field
        while (getDesignInterface()->contains(desConfVLNV))
        {
            ++runningNumber;
            desConfVLNV.setVersion(version + "(" + QString::number(runningNumber) + ")");
        }

        // the name of the view to create
        QString viewName = AL_Comm::NameGenerationPolicy::hierarchicalViewName();
        QString configurationName = AL_Comm::NameGenerationPolicy::designConfigurationInstantiationName(viewName);

        // and a hierarchical view for it
        QSharedPointer<AL_IPXACTModels::Model> model = component->getModel();
        Q_ASSERT(model);

        QSharedPointer<AL_IPXACTModels::View> hierView(new AL_IPXACTModels::View(viewName));
        hierView->setDesignConfigurationInstantiationRef(configurationName);

        QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> configuration(new AL_IPXACTModels::DesignConfigurationInstantiation());
        configuration->setName(configurationName);
        configuration->setDesignConfigurationReference(
            QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(new AL_IPXACTModels::ConfigurableVLNVReference(desConfVLNV)));

        model->getViews()->append(hierView);

        // create the design configuration
        QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConf(new AL_IPXACTModels::DesignConfiguration(desConfVLNV));
        designConf->setDesignRef(designVLNV);

        QSharedPointer<AL_IPXACTModels::Design> newDesign = QSharedPointer<AL_IPXACTModels::Design>(new AL_IPXACTModels::Design(designVLNV));

        getDesignInterface()->writeModelToFile(dirPath, newDesign);
        getDesignInterface()->writeModelToFile(dirPath, designConf);
        getDesignInterface()->writeModelToFile(component);

        setDesign(component, viewName);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::updateFiles()
    //-----------------------------------------------------------------------------
    void HWDesignWidgetEx::updateFiles(QSharedPointer<AL_IPXACTModels::Component> topComponent, QString const& sourcePath, QString const& targetPath) const
    {
        QDir sourceDirectory(sourcePath);

        foreach(QSharedPointer<AL_IPXACTModels::FileSet> fileSet, *topComponent->getFileSets())
        {
            foreach(QSharedPointer<AL_IPXACTModels::File> componentFile, *fileSet->getFiles())
            {
                QString filePath = componentFile->name();
                QString absoluteSource = sourceDirectory.absoluteFilePath(filePath);

                // If file is located under the source directory.
                if (!filePath.contains(QLatin1String("../")))
                {
                    QDir targetDirectory(targetPath);
                    QString absoluteTarget = targetDirectory.absoluteFilePath(filePath);

                    QFileInfo targetInfo(absoluteTarget);

                    targetDirectory.mkpath(targetInfo.absolutePath());
                    QFile::copy(absoluteSource, absoluteTarget);

                }
                // if file is higher in directory hierarchy than the source directory.
                else
                {
                    componentFile->setName(absoluteSource);
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::finalizeDiagramSelectionAfterDelete()
    //-----------------------------------------------------------------------------
    void HWDesignWidgetEx::finalizeDiagramSelectionAfterDelete()
    {
        HWDesignDiagramEx* hwDiagram = dynamic_cast<HWDesignDiagramEx*>(getDiagram());

        if (hwDiagram != 0)
        {
            hwDiagram->commitSelection();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::getSupportedDrawModes()
    //-----------------------------------------------------------------------------
    unsigned int HWDesignWidgetEx::getSupportedDrawModes() const
    {
        if (isProtected())
        {
            // Force to selection mode in read-only mode.
            return MODE_SELECT;
        }
        else
        {
            return (MODE_SELECT | MODE_CONNECT | MODE_INTERFACE | MODE_DRAFT | MODE_TOGGLE_OFFPAGE | MODE_LABEL);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidgetEx::getImplementation()
    //-----------------------------------------------------------------------------
    AL_IPXACTModels::KactusAttribute::Implementation HWDesignWidgetEx::getImplementation() const
    {
        return AL_IPXACTModels::KactusAttribute::HW;
    }
}