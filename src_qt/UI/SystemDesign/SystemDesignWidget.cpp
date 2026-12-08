#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: SystemDesignWidget.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 23.4.2012
//
// Description:
// System design widget.
//-----------------------------------------------------------------------------

#include "SystemDesignWidget.h"

#include "SystemColumn.h"
#include "SystemDesignDiagram.h"
#include "SWComponentItem.h"
#include "SWInterfaceItem.h"
#include "HWMappingItem.h"










#include <UI/LibraryUtils.h>

#include <UI/Common/GenericEditProvider.h>
#include <UI/Common/graphicsItems/GraphicsConnection.h>
#include <UI/Common/graphicsItems/GraphicsColumnConstants.h>

#include <UI/Common/Association/Association.h>
#include <UI/Common/StickyNote/StickyNote.h>
#include <UI/Common/Association/AssociationRemoveCommand.h>

#include <UI/Dialogs/newObjectDialog/NewObjectDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>

#include <UI/HWDesign/columnview/ColumnEditDialog.h>

#include <UI/SystemDesign/ApiGraphicsConnection.h>
#include <UI/SystemDesign/ComGraphicsConnection.h>
#include <UI/SystemDesign/UndoCommands/ComConnectionDeleteCommand.h>
#include <UI/SystemDesign/UndoCommands/SWPortDeleteCommand.h>
#include <UI/SystemDesign/UndoCommands/SWInterfaceDeleteCommand.h>
#include <UI/SystemDesign/UndoCommands/ApiConnectionDeleteCommand.h>
#include <UI/SystemDesign/UndoCommands/SystemMoveCommands.h>
#include <UI/SystemDesign/UndoCommands/SystemDeleteCommands.h>
#include <UI/SystemDesign/UndoCommands/SystemComponentDeleteCommand.h>







namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: SystemDesignWidget()
//-----------------------------------------------------------------------------
SystemDesignWidget::SystemDesignWidget(bool onlySW,
                                       AL_KactusAPI::LibraryInterface* designInterface,
                                       AL_KactusAPI::LibraryInterface *libraryInterface,
                                       QWidget* parent):
    DesignWidget(designInterface, libraryInterface, parent),
    onlySW_(onlySW)
{
    supportedWindows_ |= INSTANCEWINDOW | INTERFACEWINDOW | CONNECTIONWINDOW | CONFIGURATIONWINDOW;

    if (!onlySW_)
    {
        supportedWindows_ |= SYSTEM_DETAILS_WINDOW;
    }

    setDiagram(new SystemDesignDiagram(onlySW, designInterface, libraryInterface, getEditProvider(), this));
}

//-----------------------------------------------------------------------------
// Function: ~SystemDesignWidget()
//-----------------------------------------------------------------------------
SystemDesignWidget::~SystemDesignWidget()
{
}

//-----------------------------------------------------------------------------
// Function: setDesign()
//-----------------------------------------------------------------------------
bool SystemDesignWidget::setDesign(VLNV const& vlnv, QString const& viewName)
{
    // Changed: 14.10.2026 — contentChanged stays on DesignDiagram. The receiver is TabDocument::signalContentChanged.
    disconnect(getDiagram(), &DesignDiagram::contentChanged, this, &SystemDesignWidget::signalContentChanged);

    // Check if the vlnv is not valid.
    if (!vlnv.isValid() || vlnv.getType() != VLNV::COMPONENT)
    {
        return false;
    }

    // Retrieve the model.
    QSharedPointer<AL_IPXACTModels::Component> system = getLibraryInterface()->getModel(vlnv).staticCast<AL_IPXACTModels::Component>();

    if (system == 0)
    {
        return false;
    }

    // Open the design to the diagram.
    if (!setDesign(system, viewName))
    {
        return false;
    }

    // Changed: 14.10.2026 — contentChanged stays on DesignDiagram. The receiver is TabDocument::signalContentChanged.
    connect(getDiagram(), &DesignDiagram::contentChanged, this, &SystemDesignWidget::signalContentChanged, Qt::UniqueConnection);
    
/*    setDocumentName(system->getVlnv().getName() + " (" + system->getVlnv().getVersion() + ")");*/
	setDocumentName(QString("%1 (%2)").arg(getIdentifyingVLNV().getName()).arg(getIdentifyingVLNV().getVersion()));
    if (onlySW_)
    {
        setDocumentType("SW Design");
    }
    else
    {
        setDocumentType("System Design");
    }

    // Open in unlocked mode by default only if the version is draft.
    setProtection(vlnv.getVersion() != "draft");

    return true;
}

//-----------------------------------------------------------------------------
// Function: DesignWidget::setDesign()
//-----------------------------------------------------------------------------
bool SystemDesignWidget::setDesign(QSharedPointer<AL_IPXACTModels::Component> comp, const QString& viewName)
{
    VLNV designVLNV;
    QString hwViewRef = "";

    if (onlySW_)
    {
        QSharedPointer<AL_IPXACTModels::View> view = comp->getModel()->findView(viewName);

        if (!view)
        {
            return false;
        }

        designVLNV = comp->getHierRef(viewName);
    }
    else
    {
		QSharedPointer<AL_IPXACTModels::SystemView> view = comp->findSystemView(viewName);

        if (!view)
        {
            return false;
        }

        designVLNV = comp->getHierSystemRef(viewName);
        hwViewRef = view->getHWViewRef();
    }

    // Check for a valid VLNV type.
    designVLNV.setType(getLibraryInterface()->getDocumentType(designVLNV));

    if (!designVLNV.isValid())
    {
//        emit errorMessage(tr("Component %1 did not contain a view").arg(comp->getVlnv().getName()));
        return false;
    }

    QSharedPointer<AL_IPXACTModels::Design> design;
    QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConf;

    // if the component contains a direct reference to a design
    if (designVLNV.getType() == VLNV::DESIGN)
    {
        QSharedPointer<AL_IPXACTModels::Document> libComp = getLibraryInterface()->getModel(designVLNV);	
        design = libComp.staticCast<AL_IPXACTModels::Design>();
    }
    // if component had reference to a design configuration
    else if (designVLNV.getType() == VLNV::DESIGNCONFIGURATION)
    {
        QSharedPointer<AL_IPXACTModels::Document> libComp = getLibraryInterface()->getModel(designVLNV);
        designConf = libComp.staticCast<AL_IPXACTModels::DesignConfiguration>();

        designVLNV = designConf->getDesignRef();

        if (designVLNV.isValid())
        {
            QSharedPointer<AL_IPXACTModels::Document> libComp = getLibraryInterface()->getModel(designVLNV);	
            design = libComp.staticCast<AL_IPXACTModels::Design>();
        }

        // if design configuration did not contain a reference to a design.
        if (!design)
        {
//            emit errorMessage(tr("Component %1 did not contain a view").arg(
//                comp->getVlnv().getName()));
            return false;
        }
    }

    if (!onlySW_)
    {
        // Update the design.
        updateSystemDesignV2(getLibraryInterface(), comp->getHierRef(hwViewRef), *design, designConf);
    }

    if (!getDiagram()->setDesign(comp, viewName, design, designConf))
    {
        return false;
    }

    return DesignWidget::setDesign(comp, viewName);
}

//-----------------------------------------------------------------------------
// Function: isSupportedDrawModes()
//-----------------------------------------------------------------------------
bool SystemDesignWidget::isSupportedDrawModes(EDrawMode mode)
{
    if (isProtected())
    {
        return (EDrawMode::MODE_SELECT == mode);
    }
    else
    {
        bool bret;

        switch (mode) {
            case EDrawMode::MODE_SELECT:
            case EDrawMode::MODE_CONNECT:
            case EDrawMode::MODE_DRAFT:
            case EDrawMode::MODE_TOGGLE_OFFPAGE:
            case EDrawMode::MODE_LABEL:
                bret = true;
                break;

            default:
                bret = false;
                break;
        }

        return bret;
        //return (EDrawMode::MODE_SELECT | EDrawMode::MODE_CONNECT | EDrawMode::MODE_DRAFT | EDrawMode::MODE_TOGGLE_OFFPAGE | EDrawMode::MODE_LABEL);
    }
}

//-----------------------------------------------------------------------------
// Function: keyPressEvent()
//-----------------------------------------------------------------------------
void SystemDesignWidget::keyPressEvent(QKeyEvent* event)
{
    // If the document is protected, skip all delete events.
    if (isProtected())
    {
        return;
    }

    if (event->key() == Qt::Key_Delete)
    {
        onDeleteSelectedItems();
    }
}

//-----------------------------------------------------------------------------
// Function: SystemDesignWidget::onDeleteSelectedItems()
//-----------------------------------------------------------------------------
void SystemDesignWidget::onDeleteSelectedItems()
{
    if (getDiagram()->selectedItems().empty())
    {
        return;
    }

    QList<QGraphicsItem*> selectedItems = getDiagram()->selectedItems();
    int type = getDiagram()->getCommonItemType(selectedItems);

    if (type == SystemColumn::Type)
    {
        deleteSelectedSystemColumns(selectedItems);
    }
    else if (type == SWComponentItem::Type)
    {
        deleteSelectedSWComponentItems(selectedItems);
    }
    else if (type == SWPortItem::Type)
    {
        deleteSelectedSWPortItems(selectedItems);
    }
    else if (type == SWInterfaceItem::Type)
    {
        deleteSelectedSWInterfaceItems(selectedItems);
    }
    else if (type == ComGraphicsConnection::Type)
    {
        deleteSelectedComConnectionItems(selectedItems);
    }
    else if (type == ApiGraphicsConnection::Type)
    {
        deleteSelectedApiConnectionItems(selectedItems);
    }
    else if (type == GraphicsConnection::Type)
    {
        deleteSelectedGraphicsConnectionItems(selectedItems);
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
// Function: SystemDesignWidget::deleteSelectedSystemColumns()
// Changed: 14.09.2026 — Metro ShowYesNo for non-empty column delete, not QMessageBox.
//-----------------------------------------------------------------------------
void SystemDesignWidget::deleteSelectedSystemColumns(QList<QGraphicsItem*> selectedItems)
{
    // Ask a confirmation if the user really wants to delete the entire column if it is not empty.
    foreach (QGraphicsItem* selected, selectedItems)
    {
        SystemColumn* column = static_cast<SystemColumn*>(selected);

        if (!column->isEmpty())
        {
            // Column cannot be deleted if it contains HW mapping items.
            foreach (QGraphicsItem* childItem, column->getItems())
            {
                if (childItem->type() == HWMappingItem::Type)
                {
                    QMessageBox msgBox(QMessageBox::Warning, QCoreApplication::applicationName(),
                        tr("The columns cannot be removed because they contain underlying HW. "
                        "Move underlying HW components to another column before deletion."),
                        QMessageBox::Ok, this);
                    msgBox.exec();
                    return;
                }
            }

            QWidget* const owner = window() != nullptr ? window() : this;
            // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
            if (MetroMessageDialog::ShowYesNo(
                owner,
                tr("The columns are not empty. Do you want to "
                "delete the columns and all of their contents?"),
                QString()) == EMessageDialogResult::Negative)
            {
                return;
            }

            break;
        }
    }

    // Delete the columns.
    getDiagram()->clearSelection();
    QSharedPointer<QUndoCommand> cmd(new QUndoCommand());

    foreach (QGraphicsItem* selected, selectedItems)
    {
        SystemColumn* column = static_cast<SystemColumn*>(selected);
        QUndoCommand* childCmd = new SystemColumnDeleteCommand(getDiagram(), column, cmd.data());
        childCmd->redo();
    }

    getEditProvider()->addCommand(cmd);
}

//-----------------------------------------------------------------------------
// Function: SystemDesignWidget::deleteSelectedSWComponentItems()
//-----------------------------------------------------------------------------
void SystemDesignWidget::deleteSelectedSWComponentItems(QList<QGraphicsItem*> selectedItems)
{
    getDiagram()->clearSelection();
    QSharedPointer<QUndoCommand> cmd(new QUndoCommand());

    foreach (QGraphicsItem* selected, selectedItems)
    {
        SWComponentItem* component = static_cast<SWComponentItem*>(selected);

        // Only non-imported SW component instances can be deleted.
        if (!component->isImported())
        {
            QSharedPointer<AL_IPXACTModels::Design> containingDesign = getDiagram()->getDesign();

            SystemComponentDeleteCommand* childCmd = new SystemComponentDeleteCommand(component,
                getDiagram()->getDesign(), cmd.data());

            connect(childCmd, SIGNAL(componentInstanceRemoved(ComponentItem*)),
                this, SIGNAL(componentInstanceRemoved(ComponentItem*)), Qt::UniqueConnection);
            connect(childCmd, SIGNAL(componentInstantiated(ComponentItem*)),
                this, SIGNAL(componentInstantiated(ComponentItem*)), Qt::UniqueConnection);

            childCmd->redo();

            foreach(Association* association, component->getAssociations())
            {
                QUndoCommand* associationRemoveCmd =
                    new AssociationRemoveCommand(association, getDiagram(), childCmd);
                associationRemoveCmd->redo();
            }
        }
    }

    getEditProvider()->addCommand(cmd);
}

//-----------------------------------------------------------------------------
// Function: SystemDesignWidget::deleteSelectedSWPortItems()
//-----------------------------------------------------------------------------
void SystemDesignWidget::deleteSelectedSWPortItems(QList<QGraphicsItem*> selectedItems)
{
    getDiagram()->clearSelection();
    QSharedPointer<QUndoCommand> cmd(new QUndoCommand());

    foreach (QGraphicsItem* selected, selectedItems)
    {
        SWPortItem* port = static_cast<SWPortItem*>(selected);

        // Ports can be removed only if they are temporary.
        if (port->isTemporary())
        {
            // Delete the port.
            QUndoCommand* childCmd = new SWPortDeleteCommand(port, getDiagram()->getDesign(), cmd.data());
            childCmd->redo();
        }
    }

    getEditProvider()->addCommand(cmd);
}

//-----------------------------------------------------------------------------
// Function: SystemDesignWidget::deleteSelectedSWInterfaceItems()
//-----------------------------------------------------------------------------
void SystemDesignWidget::deleteSelectedSWInterfaceItems(QList<QGraphicsItem*> selectedItems)
{
    getDiagram()->clearSelection();
    QSharedPointer<QUndoCommand> cmd(new QUndoCommand());

    foreach (QGraphicsItem* selected, selectedItems)
    {
        SWInterfaceItem* interface = static_cast<SWInterfaceItem*>(selected);

        QUndoCommand* childCmd = new SWInterfaceDeleteCommand(
            interface, getDiagram()->getDesign(), getDiagram()->getEditedComponent(), cmd.data());
        childCmd->redo();
    }

    getEditProvider()->addCommand(cmd);
}

//-----------------------------------------------------------------------------
// Function: SystemDesignWidget::deleteSelectedComConnectionItems()
//-----------------------------------------------------------------------------
void SystemDesignWidget::deleteSelectedComConnectionItems(QList<QGraphicsItem*> selectedItems)
{
    getDiagram()->clearSelection();
    QSharedPointer<QUndoCommand> undoCommand(new QUndoCommand());

    foreach (QGraphicsItem* selected, selectedItems)
    {
        ComGraphicsConnection* comConnection = static_cast<ComGraphicsConnection*>(selected);
        SWConnectionEndpoint* endPoint1 = static_cast<SWConnectionEndpoint*>(comConnection->endpoint1());
        SWConnectionEndpoint* endPoint2 = static_cast<SWConnectionEndpoint*>(comConnection->endpoint2());

        QUndoCommand* childCommand =
            new ComConnectionDeleteCommand(comConnection, getDiagram()->getDesign(), undoCommand.data());
        childCommand->redo();

        deleteConnectedEndPoint(endPoint1, undoCommand);
        deleteConnectedEndPoint(endPoint2, undoCommand);
    }

    getEditProvider()->addCommand(undoCommand);
}

//-----------------------------------------------------------------------------
// Function: SystemDesignWidget::deleteSelectedApiConnectionItems()
//-----------------------------------------------------------------------------
void SystemDesignWidget::deleteSelectedApiConnectionItems(QList<QGraphicsItem*> selectedItems)
{
    getDiagram()->clearSelection();
    QSharedPointer<QUndoCommand> undoCommand(new QUndoCommand());

    foreach (QGraphicsItem* selected, selectedItems)
    {
        ApiGraphicsConnection* apiConnection = static_cast<ApiGraphicsConnection*>(selected);
        SWConnectionEndpoint* endPoint1 = static_cast<SWConnectionEndpoint*>(apiConnection->endpoint1());
        SWConnectionEndpoint* endPoint2 = static_cast<SWConnectionEndpoint*>(apiConnection->endpoint2());

        QUndoCommand* childCommand =
            new ApiConnectionDeleteCommand(apiConnection, getDiagram()->getDesign(), undoCommand.data());
        childCommand->redo();

        deleteConnectedEndPoint(endPoint1, undoCommand);
        deleteConnectedEndPoint(endPoint2, undoCommand);
    }

    getEditProvider()->addCommand(undoCommand);
}

//-----------------------------------------------------------------------------
// Function: SystemDesignWidget::deleteSelectedGraphicsConnectionItems()
//-----------------------------------------------------------------------------
void SystemDesignWidget::deleteSelectedGraphicsConnectionItems(QList<QGraphicsItem*> selectedItems)
{
    getDiagram()->clearSelection();
    QSharedPointer<QUndoCommand> undoCommand(new QUndoCommand());

    foreach (QGraphicsItem* selected, selectedItems)
    {
        GraphicsConnection* connection = static_cast<GraphicsConnection*>(selected);
        SWConnectionEndpoint* endPoint1 = static_cast<SWConnectionEndpoint*>(connection->endpoint1());
        SWConnectionEndpoint* endPoint2 = static_cast<SWConnectionEndpoint*>(connection->endpoint2());

        QUndoCommand* childCommand = new QUndoCommand(undoCommand.data());
        childCommand->redo();

        deleteConnectedEndPoint(endPoint1, undoCommand);
        deleteConnectedEndPoint(endPoint2, undoCommand);
    }

    getEditProvider()->addCommand(undoCommand);
}

//-----------------------------------------------------------------------------
// Function: SystemDesignWidget::deleteConnectedEndPoint()
//-----------------------------------------------------------------------------
void SystemDesignWidget::deleteConnectedEndPoint(SWConnectionEndpoint* endPoint,
    QSharedPointer<QUndoCommand> parentCommand)
{
    if (endPoint->isInvalid())
    {
        QUndoCommand* endPointCommand = 0;
        if (endPoint->type() == SWPortItem::Type)
        {
            endPointCommand = new SWPortDeleteCommand(
                static_cast<SWPortItem*>(endPoint), getDiagram()->getDesign(), parentCommand.data());
        }
        else
        {
            endPointCommand = new SWInterfaceDeleteCommand(static_cast<SWInterfaceItem*>(endPoint),
                getDiagram()->getDesign(), getDiagram()->getEditedComponent(), parentCommand.data());
        }

        endPointCommand->redo();
    }
}

//-----------------------------------------------------------------------------
// Function: addColumn()
//-----------------------------------------------------------------------------
void SystemDesignWidget::addColumn()
{
    if (onlySW_)
    {
        ColumnEditDialog dialog(this, true);

        if (dialog.exec() == QDialog::Accepted)
        {
            if (dialog.getContentType() == AL_IPXACTModels::ColumnTypes::IO)
            {
                QSharedPointer<AL_IPXACTModels::ColumnDesc> desc(new AL_IPXACTModels::ColumnDesc(
                    dialog.name(), dialog.getContentType(), 0, GraphicsColumnConstants::IO_COLUMN_WIDTH));
                getDiagram()->addColumn(desc);
            }
            else
            {
                QSharedPointer<AL_IPXACTModels::ColumnDesc> desc(new AL_IPXACTModels::ColumnDesc(
                    dialog.name(), dialog.getContentType(), 0, GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH));
                getDiagram()->addColumn(desc);
            }
        }
    }
    else
    {
        ColumnEditDialog dialog(this, true);
        dialog.hideContentSettings();

        if (dialog.exec() == QDialog::Accepted)
        {
            getDiagram()->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(dialog.name(),
                AL_IPXACTModels::ColumnTypes::COMPONENTS, 0, GraphicsColumnConstants::SYSTEM_COLUMN_WIDTH)));
        }
    }
}

//-----------------------------------------------------------------------------
// Function: SystemDesignWidget::getImplementation()
//-----------------------------------------------------------------------------
AL_IPXACTModels::KactusAttribute::Implementation SystemDesignWidget::getImplementation() const
{
    if (onlySW_)
    {
        return AL_IPXACTModels::KactusAttribute::SW;
    }
    else
    {
        return AL_IPXACTModels::KactusAttribute::Implementation::SYSTEM;
    }
}

//-----------------------------------------------------------------------------
// Function: SystemDesignWidget::saveAs()
//-----------------------------------------------------------------------------
bool SystemDesignWidget::saveAs()
{
    VLNV oldVLNV = getEditedComponent()->getVlnv();

    // Ask the user for a new VLNV and directory.

    VLNV vlnv;
    QString directory;

    if (!NewObjectDialog::saveAsDialog(this, getLibraryInterface(), oldVLNV, vlnv, directory))
    {
        return false;
    }

    // create the vlnv for design and design configuration
    VLNV designVLNV(VLNV::DESIGN, vlnv.getVendor(), vlnv.getLibrary(),
                    vlnv.getName().remove(".comp") + ".design", vlnv.getVersion());
    VLNV desConfVLNV(VLNV::DESIGNCONFIGURATION, vlnv.getVendor(), vlnv.getLibrary(),
                     vlnv.getName().remove(".comp") + ".designcfg", vlnv.getVersion());

    // Make a copy of the hierarchical component.
    QSharedPointer<AL_IPXACTModels::Component> oldComponent = getEditedComponent();

    setEditedComponent(QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component(*getEditedComponent())));
    getEditedComponent()->setVlnv(vlnv);

    QSharedPointer<AL_IPXACTModels::Design> design;
    QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConf = getDiagram()->getDesignConfiguration();

	// Find the open view.
	QSharedPointer<AL_IPXACTModels::SystemView> openView;

	foreach ( QSharedPointer<AL_IPXACTModels::SystemView> currentView, getEditedComponent()->getSystemViews() )
	{
		if ( getOpenViewName() == currentView->name() )
		{
			openView = currentView;
			break;
		}
	}

    // If design configuration is used.
    if (designConf)
    {
        // Make a copy of the design configuration with the new VLNVs.
        designConf = QSharedPointer<AL_IPXACTModels::DesignConfiguration>(new AL_IPXACTModels::DesignConfiguration(*designConf));
        designConf->setVlnv(desConfVLNV);
        designConf->setDesignRef(designVLNV);

		openView->setHierarchyRef( desConfVLNV );

        // Create design with new design vlnv.
        design = getDiagram()->getDesign();
        design->setVlnv(designVLNV);
    }
    // If component does not use design configuration then it references directly to design.
    else
    {
		// Set component to reference new design.
		openView->setHierarchyRef( designVLNV );
        design = getDiagram()->getDesign();
        design->setVlnv(designVLNV);
    }

    if (design == 0)
    {
        return false;
    }

    getDiagram()->updateHierComponent();

    // get the paths to the original xml file
    QFileInfo sourceInfo(getLibraryInterface()->getPath(oldComponent->getVlnv()));
    QString sourcePath = sourceInfo.absolutePath();

	// Update the file paths and copy necessary files.
	foreach (QSharedPointer<AL_IPXACTModels::FileSet> fileSet, *oldComponent->getFileSets())
	{
		foreach (QSharedPointer<AL_IPXACTModels::File> file, *fileSet->getFiles())
		{
			// Get the absolute path to the file.
			QDir source(sourcePath);
			QString absoluteSource = source.absoluteFilePath(file->name());

			// If file is located under the source directory.
			if (!file->name().contains(QString("../")))
			{
				QDir target(directory);
				QString absoluteTarget = target.absoluteFilePath(file->name());

				QFileInfo targetInfo(absoluteTarget);

				target.mkpath(targetInfo.absolutePath());
				QFile::copy(absoluteSource, absoluteTarget);

			}
			// If file is higher in directory hierarchy than the source directory.
			else
			{
				// Update the file name.
				fileSet->changeFileName(file->name(), absoluteSource);
			}
		}
	}


    // create the files for the documents

    bool writeSucceeded = true;

    getLibraryInterface()->beginSave();

    // if design configuration is used then write it.
    if (designConf)
    {
        if (!getLibraryInterface()->writeModelToFile(directory, designConf))
        {
            writeSucceeded = false;
        }
    }

    if (!getLibraryInterface()->writeModelToFile(directory, design))
    {
        writeSucceeded = false;
    }
    if (!getLibraryInterface()->writeModelToFile(directory, getEditedComponent()))
    {
        writeSucceeded = false;
    }

    getLibraryInterface()->endSave();

    if (writeSucceeded)
    {
        setDocumentName(getEditedComponent()->getVlnv().getName() + " (" + 
            getEditedComponent()->getVlnv().getVersion() + ")");
        return TabDocument::saveAs();
    }
    else
    {
//        emit errorMessage(tr("Error saving design to disk."));
        return false;
    }
}

//-----------------------------------------------------------------------------
// Function: SystemDesignWidget::getIdentifyingVLNV()
//-----------------------------------------------------------------------------
VLNV SystemDesignWidget::getIdentifyingVLNV() const
{
    const QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConf = getDiagram()->getDesignConfiguration();

    if (designConf)
    {
        return designConf->getDesignRef();
    }
    else
    {
        return getEditedComponent()->getHierRef(getOpenViewName());
    }
}

}; // end of 'namespace AL_UI'
