//-----------------------------------------------------------------------------
// File: designwidget.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: 
// Date: 
//
// Description:
// HWDesignWidget is used to edit and view one design
//-----------------------------------------------------------------------------
#include <UI/BuildOptions.h>

#include "HWDesignWidget.h"

#include "HWDesignDiagram.h"
#include "HWComponentItem.h"
#include "HWConnection.h"
#include "AdHocConnectionItem.h"

#include <AL_Comm/NameGenerationPolicy.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>

#include <UI/HWDesign/columnview/ColumnEditDialog.h>
#include <UI/HWDesign/columnview/HWColumn.h>
#include <UI/Common/GenericEditProvider.h>

#include <UI/Common/graphicsItems/GraphicsColumn.h>
#include <UI/Common/graphicsItems/GraphicsColumnLayout.h>
#include <UI/Common/graphicsItems/GraphicsColumnConstants.h>

#include <UI/Common/Association/Association.h>
#include <UI/Common/StickyNote/StickyNote.h>
#include <UI/Common/Association/AssociationRemoveCommand.h>

#include <UI/Dialogs/newObjectDialog/NewObjectDialog.h>

#include <UI/HWDesign/HierarchicalBusInterfaceItem.h>
#include <UI/HWDesign/ActiveBusInterfaceItem.h>
#include <UI/HWDesign/HierarchicalPortItem.h>
#include <UI/HWDesign/ActivePortItem.h>
#include <UI/HWDesign/HWComponentItem.h>

#include <UI/HWDesign/undoCommands/ColumnDeleteCommand.h>
#include <UI/HWDesign/undoCommands/ComponentDeleteCommand.h>
#include <UI/HWDesign/undoCommands/ConnectionDeleteCommand.h>
#include <UI/HWDesign/undoCommands/InterfaceDeleteCommand.h>
#include <UI/HWDesign/undoCommands/PortDeleteCommand.h>
#include <UI/HWDesign/undoCommands/AdHocConnectionDeleteCommand.h>
#include <UI/HWDesign/undoCommands/AdHocVisibilityChangeCommand.h>
#include <UI/HWDesign/undoCommands/TopAdHocVisibilityChangeCommand.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::HWDesignWidget()
    //-----------------------------------------------------------------------------
    HWDesignWidget::HWDesignWidget(AL_KactusAPI::LibraryInterface *designInterface,
                                   AL_KactusAPI::LibraryInterface *libraryInterface,
                                   QSharedPointer<AL_KactusAPI::MultipleParameterFinder> designAndIsntancesParameterFinder,
                                   QSharedPointer<AL_KactusAPI::ListParameterFinder> designParameterFinder, QWidget *parent):
        DesignWidget(designInterface, libraryInterface, parent),
        designInterface_(designInterface),
        libraryInterface_(libraryInterface),
        expressionParser_()
    {
	    // update the supported windows 
	    supportedWindows_ = (supportedWindows_ | CONFIGURATIONWINDOW | CONNECTIONWINDOW | INTERFACEWINDOW |
            INSTANCEWINDOW | ADHOC_WINDOW | DESIGNPARAMETERSWINDOW);

        setDiagram(new HWDesignDiagram(designInterface,
                                       libraryInterface,
                                       getEditProvider(),
                                       designAndIsntancesParameterFinder,
                                       designParameterFinder, this));
        getDiagram()->setProtection(false);
        getDiagram()->setMode(EDrawMode::MODE_SELECT);
    
        QSharedPointer<AL_KactusAPI::ComponentParameterFinder> parameterFinder (new AL_KactusAPI::ComponentParameterFinder(getEditedComponent()));
        expressionParser_ = QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser>(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder));
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::~HWDesignWidget()
    //-----------------------------------------------------------------------------
    HWDesignWidget::~HWDesignWidget()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::setDesign()
    //-----------------------------------------------------------------------------
    bool HWDesignWidget::setDesign(VLNV const& vlnv, QString const& viewName)
    {	
	    // Changed: 14.10.2026 — contentChanged stays on DesignDiagram. The receiver is TabDocument::signalContentChanged.
	    disconnect(getDiagram(), &DesignDiagram::contentChanged, this, &HWDesignWidget::signalContentChanged);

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
	    // Changed: 14.10.2026 — contentChanged stays on DesignDiagram. The receiver is TabDocument::signalContentChanged.
	    connect(getDiagram(), &DesignDiagram::contentChanged, this, &HWDesignWidget::signalContentChanged, Qt::UniqueConnection);
	    
	    // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
	    slotSetModified(false);
	
	    setDocumentType("HW Design");
    //    setDocumentName(QString("[%3] %1 (%2)").arg(getIdentifyingVLNV().getName()).arg(getIdentifyingVLNV().getVersion()).arg(designInterface_->getType()));
        setDocumentName(QString("%1 (%2)").arg(getIdentifyingVLNV().getName()).arg(getIdentifyingVLNV().getVersion()));

	    emit clearItemSelection();

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::setDesign()
    //-----------------------------------------------------------------------------
    bool HWDesignWidget::setDesign(QSharedPointer<AL_IPXACTModels::Component> component, QString const& viewName)
    {
        QSharedPointer<AL_IPXACTModels::View> openView(0);
        foreach (QSharedPointer<AL_IPXACTModels::View> view, *component->getViews())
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

            foreach (QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> configuration, 
                *component->getDesignConfigurationInstantiations())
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

            foreach (QSharedPointer<AL_IPXACTModels::DesignInstantiation> designInstantiation, *component->getDesignInstantiations())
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

        DesignWidget::setDesign(component, viewName);
    //    setDocumentName(QString("[%3] %1 (%2)").arg(getIdentifyingVLNV().getName()).arg(getIdentifyingVLNV().getVersion()).arg(designInterface_->getType()));
        setDocumentName(QString("%1 (%2)").arg(getIdentifyingVLNV().getName()).arg(getIdentifyingVLNV().getVersion()));

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::saveAs()
    //-----------------------------------------------------------------------------
    bool HWDesignWidget::saveAs()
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
        foreach (QSharedPointer<AL_IPXACTModels::View> view, *topComponent->getViews())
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

            foreach (QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> configuration, 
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
            foreach (QSharedPointer<AL_IPXACTModels::DesignInstantiation> designInstantiation, *topComponent->getDesignInstantiations())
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
    // Function: HWDesignWidget::keyPressEvent()
    //-----------------------------------------------------------------------------
    void HWDesignWidget::keyPressEvent(QKeyEvent *event)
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
    // Function: HWDesignWidget::onDeleteSelectedItems()
    //-----------------------------------------------------------------------------
    void HWDesignWidget::onDeleteSelectedItems()
    {
        QList<QGraphicsItem*> selectedItems = getDiagram()->selectedItems();

        if (selectedItems.empty())
        {
            return;
        }

        int type = getDiagram()->getCommonItemType(selectedItems);
        if (type == HWComponentItem::Type)
        {
            deleteSelectedComponentItems(selectedItems);
        }
        else if (type == HierarchicalBusInterfaceItem::Type)
        {
            deleteSelectedBusInterfaceItems(selectedItems);
        }
        else if (type == ActiveBusInterfaceItem::Type)
        {
            deleteSelectedBusPortItems(selectedItems);
        }
        else if (type == HWConnection::Type)
        {
            deleteSelectedHWConnectionItems(selectedItems);
        }
        else if (type == AdHocConnectionItem::Type)
        {
            deleteSelectedAdHocConnectionItems(selectedItems);
        }
        else if (type == HWColumn::Type)
        {
            deleteSelectedHWColumns(selectedItems);
        }
        else if (type == HierarchicalPortItem::Type)
        {
            deleteSelectedAdhocInterfaces(selectedItems);
        }
        else if (type == ActivePortItem::Type)
        {
            deleteSelectedAdHocPorts(selectedItems);
        }
        else if (type == StickyNote::Type)
        {
            removeSelectedNotes();
        }
        else if (type == Association::Type)
        {
            removeSelectedAssociations();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::deleteSelectedComponentItems()
    //-----------------------------------------------------------------------------
    void HWDesignWidget::deleteSelectedComponentItems(QList<QGraphicsItem*> selectedItems)
    {
        getDiagram()->clearSelection();

        QSharedPointer<QUndoCommand> deleteCommand(new QUndoCommand());

        foreach (QGraphicsItem* selected, selectedItems)
        {
            HWComponentItem* component = static_cast<HWComponentItem*>(selected);
            getDiagram()->clearSelection();

            ComponentDeleteCommand* componentDeleteCommand = new ComponentDeleteCommand(
                getDiagram(), getDiagram()->getLayout()->findColumnAt(component->scenePos()),
                component, deleteCommand.data());

            connect(componentDeleteCommand, SIGNAL(componentInstanceRemoved(ComponentItem*)),
                this, SIGNAL(componentInstanceRemoved(ComponentItem*)), Qt::UniqueConnection);
            connect(componentDeleteCommand, SIGNAL(componentInstantiated(ComponentItem*)),
                this, SIGNAL(componentInstantiated(ComponentItem*)), Qt::UniqueConnection);

            componentDeleteCommand->redo();

            foreach(Association* association, component->getAssociations())
            {
                QUndoCommand* associationDeleteCommand = new AssociationRemoveCommand(association,
                    getDiagram(), componentDeleteCommand);
                associationDeleteCommand->redo();
            }
        }

        getEditProvider()->addCommand(deleteCommand);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::deleteSelectedBusInterfaceItems()
    // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox (port list in body).
    //-----------------------------------------------------------------------------
    void HWDesignWidget::deleteSelectedBusInterfaceItems(QList<QGraphicsItem*> selectedItems)
    {
        // Enumerate all ports that are part of the selected bus interfaces.
        QStringList ports;

        foreach (QGraphicsItem* selected, selectedItems)
        {
            HierarchicalBusInterfaceItem* diagIf = static_cast<HierarchicalBusInterfaceItem*>(selected);

            foreach (QString portName, diagIf->getBusInterface()->getAllMappedPhysicalPorts())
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

        foreach (QGraphicsItem* selected, selectedItems)
        {
            HierarchicalBusInterfaceItem* diagIf = static_cast<HierarchicalBusInterfaceItem*>(selected);

            InterfaceDeleteCommand* childCmd =
                new InterfaceDeleteCommand(getDiagram(), diagIf, removePorts, cmd.data());
            connect(childCmd, SIGNAL(interfaceDeleted()), this, SIGNAL(clearItemSelection()), Qt::UniqueConnection);            

            childCmd->redo();
        }

        getEditProvider()->addCommand(cmd);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::deleteSelectedBusPortItems()
    //-----------------------------------------------------------------------------
    void HWDesignWidget::deleteSelectedBusPortItems(QList<QGraphicsItem*> selectedItems)
    {
        getDiagram()->clearSelection();
        QSharedPointer<QUndoCommand> cmd(new QUndoCommand());

        foreach (QGraphicsItem* selected, selectedItems)
        {
            ActiveBusInterfaceItem* port = static_cast<ActiveBusInterfaceItem*>(selected);

            // Ports can be removed only if they are temporary.
            if (port->isTemporary())
            {
                // Delete the port.
                QUndoCommand* childCmd = new PortDeleteCommand(getDiagram(), port, cmd.data());
                childCmd->redo();
            }
        }

        getEditProvider()->addCommand(cmd);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::deleteSelectedHWConnectionItems()
    //-----------------------------------------------------------------------------
    void HWDesignWidget::deleteSelectedHWConnectionItems(QList<QGraphicsItem*> selectedItems)
    {
        getDiagram()->clearSelection();
        QSharedPointer<QUndoCommand> cmd(new QUndoCommand());

        foreach (QGraphicsItem* selected, selectedItems)
        {
            // Delete the interconnection.
            HWConnection* conn = static_cast<HWConnection*>(selected);
            HWConnectionEndpoint* endpoint1 = static_cast<HWConnectionEndpoint*>(conn->endpoint1());
            HWConnectionEndpoint* endpoint2 = static_cast<HWConnectionEndpoint*>(conn->endpoint2());

            QUndoCommand* childCmd = new ConnectionDeleteCommand(getDiagram(), conn, cmd.data());
            childCmd->redo();

            // If the bus ports are invalid, delete them too.
            if (endpoint1->isInvalid())
            {
                QUndoCommand* childCmd = 0;

                if (endpoint1->type() == ActiveBusInterfaceItem::Type)
                {
                    childCmd = new PortDeleteCommand(getDiagram(), endpoint1, cmd.data());
                }
                else
                {
                    childCmd = new InterfaceDeleteCommand(
                        getDiagram(), static_cast<HierarchicalBusInterfaceItem*>(endpoint1), false, cmd.data());
                }

                childCmd->redo();
            }

            if (endpoint2->isInvalid())
            {
                QUndoCommand* childCmd = 0;

                if (endpoint2->type() == ActiveBusInterfaceItem::Type)
                {
                    childCmd = new PortDeleteCommand(getDiagram(), endpoint2, cmd.data());
                }
                else
                {
                    childCmd = new InterfaceDeleteCommand(
                        getDiagram(), static_cast<HierarchicalBusInterfaceItem*>(endpoint2), false, cmd.data());
                }

                childCmd->redo();
            }
        }

        getEditProvider()->addCommand(cmd);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::deleteSelectedAdHocConnectionItems()
    //-----------------------------------------------------------------------------
    void HWDesignWidget::deleteSelectedAdHocConnectionItems(QList<QGraphicsItem*> selectedItems)
    {
        getDiagram()->clearSelection();
        QSharedPointer<QUndoCommand> cmd(new QUndoCommand());

        foreach (QGraphicsItem* selected, selectedItems)
        {
            AdHocConnectionItem* conn = static_cast<AdHocConnectionItem*>(selected);

            QUndoCommand* childCmd = new AdHocConnectionDeleteCommand(getDiagram(), conn, cmd.data());
            childCmd->redo();
        }

        getEditProvider()->addCommand(cmd);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::deleteSelectedHWColumns()
    // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
    //-----------------------------------------------------------------------------
    void HWDesignWidget::deleteSelectedHWColumns(QList<QGraphicsItem*> selectedItems)
    {
        // Ask a confirmation if the user really wants to delete the entire column if it is not empty.
        foreach (QGraphicsItem* selected, selectedItems)
        {
            HWColumn* column = static_cast<HWColumn*>(selected);
            if (!column->isEmpty())
            {
                QWidget* const owner = window() != nullptr ? window() : this;
                // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
                if (MetroMessageDialog::ShowYesNo(
                    owner,
                    tr("The columns are not empty. Do you want to delete the columns and all of their contents?"),
                    QString()) == EMessageDialogResult::Negative)
                {
                    return;
                }

                break;
            }
        }

        // Delete the columns.
        getDiagram()->clearSelection();
        QSharedPointer<QUndoCommand> parentCommand(new QUndoCommand());

        foreach (QGraphicsItem* selected, selectedItems)
        {
            HWColumn* column = static_cast<HWColumn*>(selected);
            QUndoCommand* columnRemoveCommand = new ColumnDeleteCommand(getDiagram(), 
                getDiagram()->getLayout().data(), column, parentCommand.data());
            columnRemoveCommand->redo();
        }

        getEditProvider()->addCommand(parentCommand);
    }

    // Changed: 22.10.2026 — Hide IO-column ad-hoc ports that still exist on the
    // component. TopAdHocVisibilityChangeCommand also drops a sole tie-off.
    // The component port definition is kept.
    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::deleteSelectedAdhocInterfaces()
    //-----------------------------------------------------------------------------
    void HWDesignWidget::deleteSelectedAdhocInterfaces(QList<QGraphicsItem*> selectedItems)
    {
        QList<HierarchicalPortItem*> adhocDeleteList;

        foreach (QGraphicsItem* selected, selectedItems)
        {
            HierarchicalPortItem* adhocItem = static_cast<HierarchicalPortItem*>(selected);
            // Changed: 22.10.2026 — A port that exists on the component is still
            // removed from the IO column.
            if (adhocItem != 0)
            {
                adhocDeleteList.append(adhocItem);
            }
        }

        if (!adhocDeleteList.isEmpty())
        {
            // Column diagram opened by HWDesignWidget. Added: 22.10.2026
            HWDesignDiagram* hwDiagram = dynamic_cast<HWDesignDiagram*>(getDiagram());
            if (hwDiagram == 0)
            {
                return;
            }

            getDiagram()->clearSelection();

            QSharedPointer<QUndoCommand> parentCommand(new QUndoCommand());
            foreach (HierarchicalPortItem* interfaceItem, adhocDeleteList)
            {
                new TopAdHocVisibilityChangeCommand(
                    hwDiagram, interfaceItem->name(), false, parentCommand.data());
            }

            parentCommand->redo();

            getEditProvider()->addCommand(parentCommand);
        }
    }

    // Changed: 22.10.2026 — Hide component-instance ad-hoc ports that still exist
    // on the component. The existing visibility command clears instance visibility.
    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::deleteSelectedAdHocPorts()
    //-----------------------------------------------------------------------------
    void HWDesignWidget::deleteSelectedAdHocPorts(QList<QGraphicsItem*> selectedItems)
    {
        QList<ActivePortItem*> adhocDeleteList;
        foreach (QGraphicsItem* selected, selectedItems)
        {
            ActivePortItem* adHocItem = static_cast<ActivePortItem*>(selected);
            // Changed: 22.10.2026 — A port that exists on the component is still
            // hidden on this component instance.
            if (adHocItem != 0)
            {
                adhocDeleteList.append(adHocItem);
            }
        }

        if (!adhocDeleteList.isEmpty())
        {
            HWComponentItem* containingItem = dynamic_cast<HWComponentItem*>(adhocDeleteList.first()->parentItem());
            if (containingItem)
            {
                getDiagram()->clearSelection();

                QSharedPointer<QUndoCommand> parentCommand (new QUndoCommand());
                foreach (ActivePortItem* portItem, adhocDeleteList)
                {
                    new AdHocVisibilityChangeCommand(containingItem, portItem->name(), false, parentCommand.data());
                }

                parentCommand->redo();

                getEditProvider()->addCommand(parentCommand);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::createEmptyDesign()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Component> HWDesignWidget::createEmptyDesign(VLNV const& prevlnv)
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

		    Q_ASSERT_X(newComponent, "HWDesignWidget::createEmptyDesign",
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
    // Function: HWDesignWidget::createDesignForComponent()
    //-----------------------------------------------------------------------------
    void HWDesignWidget::createDesignForComponent(QSharedPointer<AL_IPXACTModels::Component> component, const QString& dirPath)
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
    // Function: HWDesignWidget::updateFiles()
    //-----------------------------------------------------------------------------
    void HWDesignWidget::updateFiles(QSharedPointer<AL_IPXACTModels::Component> topComponent, QString const& sourcePath,
        QString const& targetPath) const
    {
        QDir sourceDirectory(sourcePath);

        foreach (QSharedPointer<AL_IPXACTModels::FileSet> fileSet, *topComponent->getFileSets())
        {
            foreach (QSharedPointer<AL_IPXACTModels::File> componentFile, *fileSet->getFiles())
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
    // Function: HWDesignWidget::addColumn()
    //-----------------------------------------------------------------------------
    void HWDesignWidget::addColumn()
    {
        ColumnEditDialog dialog(this, false);

        if (dialog.exec() == QDialog::Accepted)
        {
            int columnWidth = GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH;

            if (dialog.getContentType() == ColumnTypes::IO)
            {
                columnWidth = GraphicsColumnConstants::IO_COLUMN_WIDTH;
            }

            QSharedPointer<AL_IPXACTModels::ColumnDesc> desc(new AL_IPXACTModels::ColumnDesc(dialog.name(), dialog.getContentType(), 
                dialog.getAllowedItems(), columnWidth));

            getDiagram()->addColumn(desc);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::isSupportedDrawModes()
    //-----------------------------------------------------------------------------
    bool HWDesignWidget::isSupportedDrawModes(EDrawMode mode)
    {
        bool bret;

        if (isProtected())
        {
            // Force to selection mode in read-only mode.
            bret = (EDrawMode::MODE_SELECT == mode) ? true:false;
        }
        else
        {
            

            switch (mode) {
            case EDrawMode::MODE_SELECT:
            case EDrawMode::MODE_CONNECT:
            case EDrawMode::MODE_INTERFACE:
            case EDrawMode::MODE_DRAFT:
            case EDrawMode::MODE_TOGGLE_OFFPAGE:
            case EDrawMode::MODE_LABEL:
                bret = true;
                break;

            default:
                bret = false;
                break;
            }

            //return (EDrawMode::MODE_SELECT | EDrawMode::MODE_CONNECT | EDrawMode::MODE_INTERFACE | EDrawMode::MODE_DRAFT | EDrawMode::MODE_TOGGLE_OFFPAGE | EDrawMode::MODE_LABEL);
        }

        return bret;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignWidget::getImplementation()
    //-----------------------------------------------------------------------------
    AL_IPXACTModels::KactusAttribute::Implementation HWDesignWidget::getImplementation() const
    {
        return AL_IPXACTModels::KactusAttribute::HW;
    }

}; // end of 'namespace AL_UI'