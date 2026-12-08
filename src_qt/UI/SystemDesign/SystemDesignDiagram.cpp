#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

//-----------------------------------------------------------------------------
// File: SystemDesignDiagram.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 26.2.2011
//
// Description:
// System design diagram to work as a drawing canvas.
//-----------------------------------------------------------------------------

#include "SystemDesignDiagram.h"

#include "SystemColumn.h"
#include "HWMappingItem.h"
#include "SWComponentItem.h"
#include "SystemDesignWidget.h"
#include "SWPortItem.h"
#include "SWInterfaceItem.h"


















#include <UI/Common/GenericEditProvider.h>
#include <UI/Common/graphicsItems/GraphicsColumn.h>
#include <UI/Common/graphicsItems/GraphicsColumnLayout.h>
#include <UI/Common/graphicsItems/CommonGraphicsUndoCommands.h>
#include <UI/Common/graphicsItems/ComponentItem.h>
#include <UI/Common/graphicsItems/GraphicsColumnUndoCommands.h>
#include <UI/Common/graphicsItems/GraphicsColumnAddCommand.h>
#include <UI/Common/graphicsItems/GraphicsConnection.h>
#include <UI/Common/graphicsItems/ConnectionUndoCommands.h>
#include <UI/Common/graphicsItems/GraphicsColumnConstants.h>

#include <UI/Common/DiagramUtil.h>
#include <UI/Common/StickyNote/StickyNote.h>
#include <UI/Common/Association/Association.h>

#include <UI/Dialogs/newObjectDialog/NewObjectDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>

#include <UI/HWDesign/columnview/ColumnEditDialog.h>
#include <UI/HWDesign/HWChangeCommands.h>
#include <UI/HWDesign/OffPageConnectorItem.h>

#include <UI/SystemDesign/SystemDetailsEditor/SwitchHWDialog.h>
#include <UI/SystemDesign/ComGraphicsConnection.h>
#include <UI/SystemDesign/ApiGraphicsConnection.h>
#include <UI/SystemDesign/UndoCommands/ApiConnectionAddCommand.h>
#include <UI/SystemDesign/UndoCommands/ComConnectionAddCommand.h>
#include <UI/SystemDesign/UndoCommands/SWInterfaceAddCommand.h>
#include <UI/SystemDesign/UndoCommands/SystemChangeCommands.h>
#include <UI/SystemDesign/UndoCommands/SystemMoveCommands.h>
#include <UI/SystemDesign/UndoCommands/SystemAddCommands.h>
#include <UI/SystemDesign/UndoCommands/SystemComponentAddCommand.h>
#include <UI/SystemDesign/UndoCommands/ReplaceSystemComponentCommand.h>









    Q_DECLARE_METATYPE(AL_UI::SystemDesignDiagram::PortCollectionCopyData)
    Q_DECLARE_METATYPE(AL_UI::SystemDesignDiagram::ComponentCollectionCopyData)
    Q_DECLARE_METATYPE(AL_UI::SystemDesignDiagram::ColumnCollectionCopyData)


namespace AL_UI
{


    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::SystemDesignDiagram()
    //-----------------------------------------------------------------------------
    SystemDesignDiagram::SystemDesignDiagram(bool onlySW,
                                             AL_KactusAPI::LibraryInterface* designInterface,
                                             AL_KactusAPI::LibraryInterface *libraryInterface,
                                             QSharedPointer<IEditProvider> editProvider,
                                             SystemDesignWidget* parent):
        ComponentDesignDiagram(designInterface, libraryInterface, editProvider, parent),
        onlySW_(onlySW),
        dragType_(DRAG_TYPE_NONE),
        dragEndPoint_(0)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::~SystemDesignDiagram()
    //-----------------------------------------------------------------------------
    SystemDesignDiagram::~SystemDesignDiagram()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::createDesign()
    //-----------------------------------------------------------------------------
    /*QSharedPointer<AL_IPXACTModels::Design> SystemDesignDiagram::createDesign(VLNV const& vlnv) const
    {
        QSharedPointer<AL_IPXACTModels::Design> design = DesignDiagram::createDesign(vlnv);
    
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > > instances(new QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> >());
        QList<QSharedPointer<SWInstance> > swInstances;
        QList<QSharedPointer<AL_IPXACTModels::ApiInterconnection> > apiDependencies;
        QList<QSharedPointer<HierApiInterconnection> > hierApiDependencies;
        QList<QSharedPointer<AL_IPXACTModels::ComInterconnection> > comConnections;
        QList<QSharedPointer<HierComInterconnection> > hierComConnections;
        QList<QSharedPointer<AL_IPXACTModels::ColumnDesc> > columns;

        foreach (QGraphicsItem const* item, items())
        {
            if (item->type() == HWMappingItem::Type)
            {
                HWMappingItem const* mappingItem = static_cast<HWMappingItem const*>(item);

                QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> vlnvReference 
                    (new ConfigurableVLNVReference(mappingItem->componentModel()->getVlnv()));

                QSharedPointer<AL_IPXACTModels::ComponentInstance> instance (new AL_IPXACTModels::ComponentInstance(mappingItem->name(),
                    mappingItem->displayName(), mappingItem->description(), vlnvReference, mappingItem->scenePos(),
                    mappingItem->getUuid()));

                QMap<QString, QString> mappedElements = mappingItem->getConfigurableElements();
                QMapIterator<QString, QString> iterator(mappedElements);
                while (iterator.hasNext())
                {
                    iterator.next();
                    QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> element (new AL_IPXACTModels::ConfigurableElementValue());
                    element->setReferenceId(iterator.key());
                    element->setConfigurableValue(iterator.value());

                    instance->getConfigurableElementValues()->append(element);
                }

                instance->setImported(mappingItem->isImported());
                instance->setImportRef(mappingItem->getImportRef());
                instance->setPropertyValues(mappingItem->getPropertyValues());

                // Save API and COM interface positions.
                QListIterator<QSharedPointer<AL_IPXACTModels::ApiInterface> >
                    itrApiIf(mappingItem->componentModel()->getApiInterfaces());

                while (itrApiIf.hasNext())
                {
                    QSharedPointer<AL_IPXACTModels::ApiInterface> apiIf = itrApiIf.next();
                    instance->updateApiInterfacePosition(apiIf->name(),
                        mappingItem->getSWPort(apiIf->name(), SWConnectionEndpoint::ENDPOINT_TYPE_API)->pos());
                }

                QListIterator<QSharedPointer<AL_IPXACTModels::ComInterface> >
                    itrComIf(mappingItem->componentModel()->getComInterfaces());

                while (itrComIf.hasNext())
                {
                    QSharedPointer<AL_IPXACTModels::ComInterface> comIf = itrComIf.next();
                    instance->updateComInterfacePosition(comIf->name(),
                        mappingItem->getSWPort(comIf->name(), SWConnectionEndpoint::ENDPOINT_TYPE_COM)->pos());
                }

                instances->append(instance);
            }
            else if (item->type() == SWComponentItem::Type)
            {
                SWComponentItem const* swCompItem = static_cast<SWComponentItem const*>(item);

                QSharedPointer<SWInstance> instance(new SWInstance());
                instance->setInstanceName(swCompItem->name());
                instance->setDisplayName(swCompItem->displayName());
                instance->setDescription(swCompItem->description());

                QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> vlnvReference
                    (new ConfigurableVLNVReference(swCompItem->componentModel()->getVlnv()));

                instance->setComponentRef(vlnvReference);
                instance->setPropertyValues(swCompItem->getPropertyValues());
                instance->setFileSetRef(swCompItem->getFileSetRef());
                instance->setImported(swCompItem->isImported());
                instance->setImportRef(swCompItem->getImportRef());

                if (swCompItem->isDraft())
                {
                    instance->setDraft(true);
                }

                if (swCompItem->parentItem()->type() == HWMappingItem::Type)
                {
                    HWMappingItem const* parent = static_cast<HWMappingItem*>(swCompItem->parentItem());
                    instance->setMapping(parent->getUuid());
                    instance->setPosition(swCompItem->pos());
                }
                else
                {
                    instance->setPosition(swCompItem->scenePos());
                }

                // Save API and COM interface positions.
                QListIterator<QSharedPointer<AL_IPXACTModels::ApiInterface> >
                    itrApiIf(swCompItem->componentModel()->getApiInterfaces());

                while (itrApiIf.hasNext())
                {
                    QSharedPointer<AL_IPXACTModels::ApiInterface> apiIf = itrApiIf.next();
                    instance->updateApiInterfacePosition(apiIf->name(),
                        swCompItem->getSWPort(apiIf->name(), SWConnectionEndpoint::ENDPOINT_TYPE_API)->pos());
                }

                QListIterator<QSharedPointer<AL_IPXACTModels::ComInterface> >
                    itrComIf(swCompItem->componentModel()->getComInterfaces());

                while (itrComIf.hasNext())
                {
                    QSharedPointer<AL_IPXACTModels::ComInterface> comIf = itrComIf.next();
                    instance->updateComInterfacePosition(comIf->name(),
                        swCompItem->getSWPort(comIf->name(), SWConnectionEndpoint::ENDPOINT_TYPE_COM)->pos());
                }

                // Hack: Save undefined interfaces as COM interfaces.
                foreach (QGraphicsItem* childItem, item->childItems())
                {
                    SWPortItem* portItem = dynamic_cast<SWPortItem*>(childItem);

                    if (portItem != 0 && portItem->getType() == SWConnectionEndpoint::ENDPOINT_TYPE_UNDEFINED)
                    {
                        instance->updateComInterfacePosition(portItem->name(),
                            swCompItem->getSWPort(portItem->name(), SWConnectionEndpoint::ENDPOINT_TYPE_COM)->pos());
                    }
                }

                swInstances.append(instance);
            }
            else if (item->type() == GraphicsConnection::Type)
            {
                GraphicsConnection const* conn = static_cast<GraphicsConnection const*>(item);

                ConnectionEndpoint* endpoint1 = conn->endpoint1();
                ConnectionEndpoint* endpoint2 = conn->endpoint2();

                if (conn->getConnectionType() == SWConnectionEndpoint::ENDPOINT_TYPE_API)
                {
                    if (endpoint1->encompassingComp() != 0 && endpoint2->encompassingComp() != 0)
                    {
                        QSharedPointer<AL_IPXACTModels::ActiveInterface> providerRef(new ActiveInterface(endpoint1->encompassingComp()->name(), endpoint1->name()));
                        QSharedPointer<AL_IPXACTModels::ActiveInterface> requesterRef(new ActiveInterface(endpoint2->encompassingComp()->name(), endpoint2->name()));

                        QSharedPointer<AL_IPXACTModels::ApiInterconnection> dependency(new ApiInterconnection(
                            conn->name(), QString(), conn->description(),
                            providerRef, requesterRef, conn->route()));
                        dependency->setImported(conn->isImported());
                        dependency->setOffPage(conn->endpoint1()->type() == SWOffPageConnectorItem::Type);

                        apiDependencies.append(dependency);
                    }
                    else
                    {
                       //TODO: ConnectionEndpoint* compPort = endpoint1;
                        ConnectionEndpoint* compPort = endpoint1;
                        ConnectionEndpoint* hierPort = endpoint2;

                        if (compPort->encompassingComp() == 0)
                        {
                            std::swap(compPort, hierPort);
                        }

                        QSharedPointer<AL_IPXACTModels::ActiveInterface> ref
                            (new ActiveInterface(compPort->encompassingComp()->name(), compPort->name()));

                        QSharedPointer<HierApiInterconnection> hierDependency(new HierApiInterconnection(
                            conn->name(), QString(), conn->description(), hierPort->name(), ref, hierPort->scenePos(),
                            hierPort->getDirection(), conn->route()));
                        hierDependency->setOffPage(conn->endpoint1()->type() == SWOffPageConnectorItem::Type);


                        hierApiDependencies.append(hierDependency);
                    }
                }
                else// if (conn->getConnectionType() == SWConnectionEndpoint::ENDPOINT_TYPE_COM)
                {
               
                    if (endpoint1->encompassingComp() != 0 && endpoint2->encompassingComp() != 0)
                    {
                        QSharedPointer<AL_IPXACTModels::ActiveInterface> ref1(
                            new ActiveInterface(endpoint1->encompassingComp()->name(), endpoint1->name()));
                        QSharedPointer<AL_IPXACTModels::ActiveInterface> ref2(
                            new ActiveInterface(endpoint2->encompassingComp()->name(), endpoint2->name()));

                        QSharedPointer<AL_IPXACTModels::ComInterconnection> comConnection(
                            new ComInterconnection(conn->name(), QString(), conn->description(), ref1, ref2, conn->route()));
                        comConnection->setOffPage(conn->endpoint1()->type() == SWOffPageConnectorItem::Type);

                        comConnections.append(comConnection);
                    }
                    else
                    {
                        ConnectionEndpoint* compPort = endpoint1;
                        ConnectionEndpoint* hierPort = endpoint2;

                        if (compPort->encompassingComp() == 0)
                        {
                            std::swap(compPort, hierPort);
                        }

                        if (endpoint2->getComInterface() != 0)
                        {
                            QSharedPointer<AL_IPXACTModels::ActiveInterface> ref(
                                new ActiveInterface(compPort->encompassingComp()->name(), compPort->name()));

                            QSharedPointer<HierComInterconnection> hierComConnection(
                                new HierComInterconnection(conn->name(), QString(), conn->description(),
                                hierPort->name(), ref, hierPort->scenePos(), hierPort->getDirection(), conn->route()));

                            hierComConnection->setOffPage(conn->endpoint1()->type() == SWOffPageConnectorItem::Type);

                            hierComConnections.append(hierComConnection);
                        }
                    }
                }
            }
        }

        foreach (GraphicsColumn* column, getLayout()->getColumns())
        {
            columns.append(column->getColumnDesc());
        }

        design->setComponentInstances(instances);
        design->setSWInstances(swInstances);
        design->setApiConnections(apiDependencies);
        design->setHierApiDependencies(hierApiDependencies);
        design->setComConnections(comConnections);
        design->setHierComConnections(hierComConnections);
        design->setColumns(columns);

        return design;
    }*/

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::updateHierComponent()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::updateHierComponent()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::addColumn()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc> desc)
    {
        SystemColumn* column = new SystemColumn(desc, getLayout().data());

        QSharedPointer<QUndoCommand> cmd(new GraphicsColumnAddCommand(getLayout().data(), column, this));
        getEditProvider()->addCommand(cmd);
        cmd->redo();
    }


    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::onCopyAction()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::onCopyAction()
    {
        if (!isProtected())
        {
            QList<QGraphicsItem*> items = selectedItems();
            int type = getCommonItemType(items);

            if (type == SWPortItem::Type || type == SWInterfaceItem::Type)
            {
                PortCollectionCopyData collection;
                copyInterfaces(items, collection);

                QMimeData* mimeData = new QMimeData();
                mimeData->setImageData(QVariant::fromValue(collection));
                QApplication::clipboard()->setMimeData(mimeData);
            }
            else if (type == SWComponentItem::Type)
            {
                ComponentCollectionCopyData collection;
                copySWInstances(items, collection);

                QMimeData* mimeData = new QMimeData();
                mimeData->setImageData(QVariant::fromValue(collection));
                QApplication::clipboard()->setMimeData(mimeData);
            }
            else if (type == SystemColumn::Type)
            {
                std::sort(items.begin(), items.end(), &sortByX);

                ColumnCollectionCopyData collection;

                foreach (QGraphicsItem* item, items)
                {
                    SystemColumn* column = static_cast<SystemColumn*>(item);

                    collection.columns.append(ColumnCopyData());
                    ColumnCopyData& columnData = collection.columns.back();

                    columnData.desc = column->getColumnDesc();

                    copySWInstances(column->getItems(), columnData.components);
                    copyInterfaces(column->getItems(), columnData.interfaces);
                }

                QMimeData* mimeData = new QMimeData();
                mimeData->setImageData(QVariant::fromValue(collection));
                QApplication::clipboard()->setMimeData(mimeData);
            }
        }

        prepareContextMenuActions();
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::onPasteAction()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::onPasteAction()
    {
        if (!isProtected())
        {
            QList<QGraphicsItem*> items = selectedItems();
            int type = getCommonItemType(items);

            if (type == SWComponentItem::Type)
            {
                SWComponentItem* targetComp = static_cast<SWComponentItem*>(items[0]);

                // Paste only to draft components.
                if (!targetComp->componentModel()->getVlnv().isValid())
                {
                    QMimeData const* mimedata = QApplication::clipboard()->mimeData();

                    if (mimedata->hasImage() && mimedata->imageData().canConvert<PortCollectionCopyData>())
                    {				
                        PortCollectionCopyData collection = mimedata->imageData().value<PortCollectionCopyData>();

                        QSharedPointer<QUndoCommand> parentCmd(new QUndoCommand());
                        pasteInterfaces(collection, targetComp, parentCmd.data());
                        getEditProvider()->addCommand(parentCmd);

                        // Update sidebar view.
                        //emit componentSelected(targetComp);
                        emit AwmSignal::GetInst()->signalHelpUrlRequested("swsysdesign/swinstance.html");
                        emit AwmSignal::GetInst()->signalDesignDiagramNotifyUserComponentSelected(this, targetComp);
                    }
                }
            }
            else
            {
                // Check the mime data.
                QMimeData const* mimeData = QApplication::clipboard()->mimeData();

                if (mimeData->hasImage())
                {
                    // Allow pasting interfaces to empty design space (columns).
                    if (mimeData->imageData().canConvert<PortCollectionCopyData>() && items.empty())
                    {
                        // Find a valid column for the interfaces.
                        IGraphicsItemStack* stack = getLayout()->findColumnAt(contextMenuPosition());

                        if (stack && stack->getContentType() != AL_IPXACTModels::ColumnTypes::IO)
                        {
                            foreach (GraphicsColumn* col, getLayout()->getColumns())
                            {
                                if (col->getContentType() == AL_IPXACTModels::ColumnTypes::IO)
                                {
                                    stack = col;
                                    break;
                                }
                            }
                        }

                        if (stack != 0)
                        {
                            PortCollectionCopyData collection = mimeData->imageData().value<PortCollectionCopyData>();

                            QSharedPointer<QUndoCommand> cmd(new QUndoCommand());
                            pasteInterfaces(collection, stack, cmd.data(), true);
                            getEditProvider()->addCommand(cmd);
                        }
                    }
                    // Allow pasting components to either empty design space (column) or to parent HW.
                    else if (mimeData->imageData().canConvert<ComponentCollectionCopyData>() &&
                        (items.empty() || type == HWMappingItem::Type))
                    {
                        IGraphicsItemStack* stack = 0;

                        if (type == HWMappingItem::Type)
                        {
                            stack = dynamic_cast<IGraphicsItemStack*>(items[0]);
                        }
                        else
                        {
                            stack = getLayout()->findColumnAt(findCursorPositionMappedToScene());
                        }

                        if (stack != 0)
                        {
                            ComponentCollectionCopyData collection = mimeData->imageData().value<ComponentCollectionCopyData>();

                            QSharedPointer<QUndoCommand> cmd(new QUndoCommand());
                            pasteSWInstances(collection, stack, cmd.data(), true);
                            getEditProvider()->addCommand(cmd);
                            cmd->redo();
                        }
                    }
                    else if (mimeData->imageData().canConvert<ColumnCollectionCopyData>() &&
                        (items.empty() || type == SystemColumn::Type))
                    {
                        ColumnCollectionCopyData collection = mimeData->imageData().value<ColumnCollectionCopyData>();

                        pasteColumns(collection);
                    }
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::pasteColumns()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::pasteColumns(ColumnCollectionCopyData const collection)
    {
        QSharedPointer<QUndoCommand> parentCmd(new QUndoCommand());

        foreach (ColumnCopyData const& columnData, collection.columns)
        {
            QSharedPointer<AL_IPXACTModels::ColumnDesc> copiedColumnDescription (new AL_IPXACTModels::ColumnDesc(*columnData.desc.data()));
            QString newName = createColumnName(columnData.desc->name());
            copiedColumnDescription->setName(newName);

            SystemColumn* column = new SystemColumn(copiedColumnDescription, getLayout().data());

            GraphicsColumnAddCommand* addCommand =
                new GraphicsColumnAddCommand(getLayout().data(), column, this, parentCmd.data());

            pasteSWInstances(columnData.components, column, parentCmd.data(), false);
            pasteInterfaces(columnData.interfaces, column, parentCmd.data(), false);

            QPointF columnOldPosition (copiedColumnDescription->getPosition(), 0);
            column->setPos(findCursorPositionMappedToScene());

            new GraphicsColumnMoveCommand(getLayout().data(), column, columnOldPosition, addCommand);
        }

        getEditProvider()->addCommand(parentCmd);
        parentCmd->redo();
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::createColumnName()
    //-----------------------------------------------------------------------------
    QString SystemDesignDiagram::createColumnName(QString const& baseName)
    {
        // Determine a unique name by using a running number.
        int runningNumber = 0;

        QStringList columnNames;
        foreach (QSharedPointer<AL_IPXACTModels::ColumnDesc> column, getDesign()->getColumns())
        {
            columnNames.append(column->name());
        }

        QString format = "$ComponentName$_$InstanceNumber$";
        QString name = baseName;

        while (columnNames.contains(name))
        {
            name = format;
            name.replace("$ComponentName$", baseName);
            name.replace("$InstanceNumber$", QString::number(runningNumber));

            runningNumber++;
        }

        return name;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::onAddAction()
    // Changed: 14.09.2026 — Continue/Skip uses MetroMessageDialog::Ask.
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::onAddToLibraryAction()
    {
        if (singleSelection())
        {
            QGraphicsItem *item = selectedItems().first();
            if (item != 0 && item->type() == SWComponentItem::Type)
            {
                SystemComponentItem* comp = static_cast<SystemComponentItem*>(item);
                // Request the user to set the vlnv.
                NewObjectDialog dialog(getDesignInterface(), VLNV::COMPONENT, false, getParent());
                dialog.setVLNV(comp->componentModel()->getVlnv());
                dialog.setWindowTitle(tr("Add Component to Library"));

                if (dialog.exec() == QDialog::Rejected)
                {
                    return;
                }

                VLNV vlnv = dialog.getVLNV();
                comp->componentModel()->setVlnv(vlnv);
                comp->componentModel()->setHierarchy(dialog.getProductHierarchy());
                comp->componentModel()->setFirmness(dialog.getFirmness());
                comp->componentModel()->setTags(dialog.getTags());

                if (comp->type() == HWMappingItem::Type)
                {
				    // create new view
				    QSharedPointer<AL_IPXACTModels::View> newView( new AL_IPXACTModels::View() );

				    // depending on the hierarchy level select the name for the view
				    AL_IPXACTModels::KactusAttribute::ProductHierarchy hier = comp->componentModel()->getHierarchy();

				    switch (hier) 
				    {
    #if PRODUCTHIERARCHY_IP_ONLY_20231229 == 0
                    case AL_IPXACTModels::KactusAttribute::IP:
                    case AL_IPXACTModels::KactusAttribute::SOC:
                    {
                        // set the name
                        newView->setName("rtl");
                        break;
                    }
                    default:
                    {
                        newView->setName("flat");
                        break;
                    }
    #else
                    case AL_IPXACTModels::KactusAttribute::IP:
                    {
                        // set the name
                        newView->setName("rtl");
                        break;
                    }
                    default:
                    {
                        newView->setName("flat");
                        break;
                    }
    #endif
				    }

				    comp->componentModel()->getModel()->getViews()->append(newView);
                }

                // Write the model to file.
                getDesignInterface()->writeModelToFile(dialog.getPath(), comp->componentModel());

                // Create an undo command.
                QSharedPointer<ComponentPacketizeCommand> cmd(new ComponentPacketizeCommand(this, comp, vlnv));
                getEditProvider()->addCommand(cmd);
                cmd->redo();

                // Changed: 14.09.2026 — Metro Continue/Skip (MetroMessageDialog::Ask), not QMessageBox.
                if (MetroMessageDialog::Ask(
                        getParent(),
                        tr("Do you want to continue packaging the component completely?"),
                        tr("Pressing Continue opens up the component editor."),
                        tr("Continue"),
                        tr("Skip")) == EMessageDialogResult::Affirmative)
                {
                    // Changed: 12.10.2026 — Same AwmSignal routing as Open Component.
                    openInComponentEditor(comp);
                }
            }
        }
    }


    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::openDesignForComponent()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::openDesignForComponent(ComponentItem* component, QString const& viewName)
    {
        if (component->componentModel()->hasView(viewName))
        {
            emit openSWDesign(component->componentModel()->getVlnv(), viewName);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::mouseDoubleClickEvent()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event)
    {
        // Allow double click only when the mode is select.
        if (getMode() != EDrawMode::MODE_SELECT)
        {
            return;
        }

        // Find the item under the cursor.
        QGraphicsItem *item = itemAt(snapPointToGrid(event->scenePos()), QTransform());

        if (item == 0)
        {
            return;
        }

        item = getBaseItemOf(item);

        if (dynamic_cast<SystemComponentItem*>(item) != 0)
        {
            item->setSelected(true);
            SystemComponentItem* comp = static_cast<SystemComponentItem*>(item);

            if (getDesignInterface()->contains(comp->componentModel()->getVlnv()))
            {
                openComponentItem(comp);
            }
            else if (!isProtected())
            {
                // Otherwise this is an unpackaged component.
                onAddToLibraryAction();
            }
        }
        else if (item->type() == SystemColumn::Type)
        {
            if (!isProtected())
            {
                item->setSelected(true);
                SystemColumn* column = qgraphicsitem_cast<SystemColumn*>(item);

                ColumnEditDialog dialog(getParent(), onlySW_, column);

                // System design columns don't have adjustable content settings.
                if (!onlySW_)
                {
                    dialog.hideContentSettings();
                }

                if (dialog.exec() == QDialog::Accepted)
                {
                    int columnWidth = GraphicsColumnConstants::SYSTEM_COLUMN_WIDTH;

                    if (onlySW_)
                    {
                        columnWidth = GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH;

                        if (dialog.getContentType() == AL_IPXACTModels::ColumnTypes::IO)
                        {
                            columnWidth = GraphicsColumnConstants::IO_COLUMN_WIDTH;
                        }
                    }

                    QSharedPointer<AL_IPXACTModels::ColumnDesc> desc(new AL_IPXACTModels::ColumnDesc(dialog.name(), dialog.getContentType(),
                        dialog.getAllowedItems(), columnWidth));

                    // Keep the previous width if the content type did not change.
                    if (dialog.getContentType() == column->getColumnDesc()->getContentType())
                    {
                        desc->setWidth(column->getColumnDesc()->getWidth());
                    }

                    QSharedPointer<QUndoCommand> cmd(new GraphicsColumnChangeCommand(column, desc, this));
                    getEditProvider()->addCommand(cmd);
                    cmd->redo();
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: dragEnterEvent()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::dragEnterEvent(QGraphicsSceneDragDropEvent * event)
    {
        dragType_ = DRAG_TYPE_NONE;

        if (!isProtected() && event->mimeData()->hasImage())
        {
            event->acceptProposedAction();

		    QVariant data = event->mimeData()->imageData();
		    if (!data.canConvert<VLNV>()) {
			    return;
		    }

		    VLNV vlnv = data.value<VLNV>();

            if (vlnv.getType() == VLNV::COMPONENT)
            {
                // Determine the component type.
                QSharedPointer<AL_IPXACTModels::Document> libComp = getDesignInterface()->getModel(vlnv);
                QSharedPointer<AL_IPXACTModels::Component> comp = libComp.staticCast<AL_IPXACTModels::Component>();

                // component with given vlnv was not found
                if (!comp) {
    //                emit errorMessage(tr("Component with the VLNV %1:%2:%3:%4 was not found in the library.").arg(
    //                    vlnv.getVendor()).arg(
    //                    vlnv.getLibrary()).arg(
    //                    vlnv.getName()).arg(
    //                    vlnv.getVersion()));
                    return;
                }

                // Only SW and HW is allowed.
                if (comp->getImplementation() == AL_IPXACTModels::KactusAttribute::SW)
                {
                    dragType_ = DRAG_TYPE_SW;
                }
                else if (comp->getImplementation() == AL_IPXACTModels::KactusAttribute::HW)
                {
                    dragType_ = DRAG_TYPE_HW;
                }

            }
            else if (vlnv.getType() == VLNV::COMDEFINITION || vlnv.getType() == VLNV::APIDEFINITION)
            {
                dragType_ = DRAG_TYPE_DEFINITION;
            }
            else if (vlnv.getType() == VLNV::DESIGN)
            {
                dragType_ = DRAG_TYPE_DESIGN;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: dragLeaveEvent()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::dragLeaveEvent(QGraphicsSceneDragDropEvent*)
    {
        dragType_ = DRAG_TYPE_NONE;

        if (dragEndPoint_)
        {
            dragEndPoint_->setHighlight(ConnectionEndpoint::HIGHLIGHT_OFF);
            dragEndPoint_ = 0;
        }    
    }

    //-----------------------------------------------------------------------------
    // Function: dropEvent()
    // Changed: 14.09.2026 — Metro ShowYesNo for instance replace, not QMessageBox.
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::dropEvent(QGraphicsSceneDragDropEvent *event)
    {
        if (dragType_ == DRAG_TYPE_NONE)
        {
            return;
        }

        QVariant data = event->mimeData()->imageData();
	    if (!data.canConvert<VLNV>())
        {
		    return;
	    }

	    VLNV droppedVLNV = data.value<VLNV>();
        updateDropAction(event);

        // Check if the dragged item was a valid one.
        if (dragType_ == DRAG_TYPE_SW)
        {
            // Disallow self-instantiation.
            if (droppedVLNV == getEditedComponent()->getVlnv())
            {
                QMessageBox msgBox(QMessageBox::Warning, QCoreApplication::applicationName(),
                    tr("Component cannot be instantiated to its own design."),
                    QMessageBox::Ok, getParent());
                msgBox.exec();
                return;
            }

            // Retrieve the component model.
            QSharedPointer<AL_IPXACTModels::Document> libComp = getDesignInterface()->getModel(droppedVLNV);
            QSharedPointer<AL_IPXACTModels::Component> comp = libComp.staticCast<AL_IPXACTModels::Component>();

            // Set the instance name for the new component instance.
            QString instanceName = createInstanceName(comp->getVlnv().getName());

            // Act based on the selected drop action.
            if (event->dropAction() == Qt::CopyAction)
            {
                // Determine the component stack who gets the component (either HW mapping item or a system column).
                IGraphicsItemStack* stack = 0;

                QList<QGraphicsItem*> itemList = items(event->scenePos());

                if (!itemList.empty())
                {
                    QGraphicsItem* item = itemList.back();

                    if (item != 0 && item->type() == HWMappingItem::Type)
                    {
                        stack = static_cast<HWMappingItem*>(item);
                    }
                }

                if (stack == 0)
                {
                    stack = getLayout()->findColumnAt(snapPointToGrid(event->scenePos()));
                }
            
                if (stack != 0)
			    {
				    // Create the diagram component.
				    QSharedPointer<AL_IPXACTModels::ComponentInstance> swInstance = createSWInstance(comp);

                    // Create the SW component item.
                    SWComponentItem* item = new SWComponentItem(getDesignInterface(), getLibraryInterface(), comp, swInstance);
                
                    item->setPos(stack->mapStackFromScene(snapPointToGrid(event->scenePos())));
                    connect(item, SIGNAL(openCSource(ComponentItem*)), this, SIGNAL(openCSource(ComponentItem*)));
                    connect(item, SIGNAL(errorMessage(QString const&)), this, SIGNAL(errorMessage(QString const&)));

                    // Create the undo command and execute it.
                    QSharedPointer<SystemComponentAddCommand> cmd(new SystemComponentAddCommand(stack, item, this));

                    connect(cmd.data(), SIGNAL(componentInstantiated(ComponentItem*)),
                        this, SIGNAL(componentInstantiated(ComponentItem*)), Qt::UniqueConnection);
                    connect(cmd.data(), SIGNAL(componentInstanceRemoved(ComponentItem*)),
                        this, SIGNAL(componentInstanceRemoved(ComponentItem*)), Qt::UniqueConnection);

                    getEditProvider()->addCommand(cmd);
                    cmd->redo();
                }
            }
            else if (event->dropAction() == Qt::MoveAction)
            {
                // Replace the underlying component with the new one.

                // Retrieve the old component (top-most component under the cursor).
                SystemComponentItem* oldCompItem =
                    dynamic_cast<SystemComponentItem*>(getTopmostComponent(event->scenePos()));

                Q_ASSERT(oldCompItem != 0);

                // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
                if (MetroMessageDialog::ShowYesNo(
                    getParent(),
                    tr("Component instance '%1' is about to be replaced "
                    "with an instance of %2. Continue and replace?").arg(oldCompItem->name(), droppedVLNV.toString()),
                    QString()) == EMessageDialogResult::Negative)
                {
                    return;
                }

			    // Create the diagram component.
			    QSharedPointer<AL_IPXACTModels::ComponentInstance> swInstance = createSWInstance(comp);

			    // Create the SW component item.
                SWComponentItem* newCompItem = new SWComponentItem(getDesignInterface(), getLibraryInterface(), comp, swInstance);

                // Perform the replacement.
                QSharedPointer<ReplaceSystemComponentCommand> cmd(new ReplaceSystemComponentCommand(
                    oldCompItem, newCompItem, false, oldCompItem->type() == HWMappingItem::Type, getDesign(), this));

                connect(cmd.data(), SIGNAL(componentInstantiated(ComponentItem*)),
                    this, SIGNAL(componentInstantiated(ComponentItem*)), Qt::UniqueConnection);
                connect(cmd.data(), SIGNAL(componentInstanceRemoved(ComponentItem*)),
                    this, SIGNAL(componentInstanceRemoved(ComponentItem*)), Qt::UniqueConnection);

                getEditProvider()->addCommand(cmd);
                cmd->redo();
            }
        }
        else if (dragType_ == DRAG_TYPE_HW)
        {
            // Retrieve the component.
            QSharedPointer<AL_IPXACTModels::Document> libComp = getDesignInterface()->getModel(droppedVLNV);
            QSharedPointer<AL_IPXACTModels::Component> newComponent = libComp.staticCast<AL_IPXACTModels::Component>();

            // Check if the component does not have any hierarchical views.
            if (newComponent->getHierViews().isEmpty())
            {
                QMessageBox msgBox(QMessageBox::Warning, QCoreApplication::applicationName(),
                                   tr("HW component '%1' does not contain any hierarchical views.\n"
                                   "In order to add new HW components to the system design, the HW components must "
                                   "be added to the HW design.").arg(droppedVLNV.toString()),
     QMessageBox::Ok, getParent());
                msgBox.exec();
                return;
            }

            // Determine a default suggestion for the view name.
            QSettings settings;
            QStringList suggestions = settings.value("Policies/SysViewNames").toStringList();
        
            QString baseViewName = "";
            QString viewName = "";

            if (!suggestions.isEmpty())
            {
                baseViewName = suggestions.first();

                viewName = baseViewName;
                unsigned int runningNumber = 1;

                while (newComponent->findSystemView(viewName) != 0)
                {
                    ++runningNumber;
                    viewName = baseViewName + QString::number(runningNumber);
                }
            }

            // Ask the user whether to move or copy the design under the given HW.
            SwitchHWDialog dialog(newComponent, viewName, getDesignInterface(), getParent());
            dialog.setViewNameSuggestions(suggestions);
            dialog.showHWViewSelector();

            if (dialog.exec() == QDialog::Rejected)
            {
                return;
            }

            // Based on the action, either perform copy or move.
            QSharedPointer<AL_IPXACTModels::SystemView> newView( new AL_IPXACTModels::SystemView(dialog.getSystemViewName()) );
            newView->setHWViewRef(dialog.getHWViewRef());

            if (dialog.isCopyActionSelected())
            {
                // Save copies of the design and design configuration.
                VLNV vlnv = dialog.getVLNV();

                VLNV designVLNV(VLNV::DESIGN, vlnv.getVendor(), vlnv.getLibrary(),
                    vlnv.getName() + ".sysdesign", vlnv.getVersion());
                VLNV desConfVLNV(VLNV::DESIGNCONFIGURATION, vlnv.getVendor(), vlnv.getLibrary(),
                    vlnv.getName() + ".sysdesigncfg", vlnv.getVersion());

                QSharedPointer<AL_IPXACTModels::DesignConfiguration> desConf(new AL_IPXACTModels::DesignConfiguration(*getDesignConfiguration()));
                desConf->setVlnv(desConfVLNV);
                desConf->setDesignRef(designVLNV);

                QSharedPointer<AL_IPXACTModels::Design> design = getDesign();
                design->setVlnv(designVLNV);

                getDesignInterface()->writeModelToFile(dialog.getPath(), design);
                getDesignInterface()->writeModelToFile(dialog.getPath(), desConf);

                // Set the new system view to point to the newly-saved design configuration.
                newView->setHierarchyRef(desConfVLNV);
            }
            else
            {
                // Move is performed by removing the system view from the previous HW component and using
                // the existing VLNV for the hierarchy reference.
                newView->setHierarchyRef(getEditedComponent()->findSystemView(getParent()->getOpenViewName())->getHierarchyRef());

			    foreach ( QSharedPointer<AL_IPXACTModels::VendorExtension> extension, *getEditedComponent()->getVendorExtensions() )
			    {
				    QSharedPointer<AL_IPXACTModels::SystemView> currentView = extension.dynamicCast<AL_IPXACTModels::SystemView>();

				    if ( currentView && currentView->name() == getParent()->getOpenViewName() )
				    {
					    getEditedComponent()->getVendorExtensions()->removeOne(currentView);
					    break;
				    }
			    }

                getDesignInterface()->writeModelToFile(getEditedComponent());
            }

            // Add the system view to the new HW component and save.
            newComponent->getVendorExtensions()->append(newView);
            getDesignInterface()->writeModelToFile(newComponent);

            // Refresh the design widget.
            getParent()->setDesign(droppedVLNV, dialog.getSystemViewName());
            getParent()->setProtection(false);
            getParent()->refresh();
        }
        else if (dragType_ == DRAG_TYPE_DEFINITION)
        {
            if (dragEndPoint_ != 0)
            {
                Q_ASSERT(getDesignInterface()->contains(droppedVLNV));

                VLNV vlnv = droppedVLNV;
                vlnv.setType(getDesignInterface()->getDocumentType(droppedVLNV));

                // Save old type and set the new one.
                VLNV oldType = dragEndPoint_->getTypeDefinition();
                dragEndPoint_->setTypeDefinition(vlnv);

                // Create an undo command.
                QSharedPointer<QUndoCommand> cmd(new TypeDefinitionChangeCommand(dragEndPoint_, oldType));
                getEditProvider()->addCommand(cmd);

                dragEndPoint_->setHighlight(ConnectionEndpoint::HIGHLIGHT_OFF);
                dragEndPoint_ = 0;
            }
        }
        else if (dragType_ == DRAG_TYPE_DESIGN)
        {
            // Retrieve the design.
            QSharedPointer<AL_IPXACTModels::Document> libComp = getDesignInterface()->getModel(droppedVLNV);
            QSharedPointer<AL_IPXACTModels::Design> design = libComp.dynamicCast<AL_IPXACTModels::Design>();

            // Import elements to the column under cursor.
            IGraphicsItemStack* column = getLayout()->findColumnAt(snapPointToGrid(event->scenePos()));
            importDesign(design, column, event->scenePos());
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::createSWInstance()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::ComponentInstance> SystemDesignDiagram::createSWInstance(QSharedPointer<AL_IPXACTModels::Component> comp)
    {
	    QSharedPointer<AL_IPXACTModels::ComponentInstance> swInstance(new AL_IPXACTModels::ComponentInstance());
	    QString instanceName = createInstanceName(comp->getVlnv().getName());
	    swInstance->setInstanceName(instanceName);
	    swInstance->setComponentRef( QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(
		    new AL_IPXACTModels::ConfigurableVLNVReference(comp->getVlnv()) ) );

	    return swInstance;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::getUsedInstanceNames()
    //-----------------------------------------------------------------------------
    QStringList SystemDesignDiagram::getUsedInstanceNames() const
    {
        QStringList usedNames;

        foreach (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance, *getDesign()->getComponentInstances())
        {
            usedNames.append(instance->getInstanceName());
        }

        return usedNames;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::updateDropAction()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::updateDropAction(QGraphicsSceneDragDropEvent* event)
    {
        if (dragType_ == DRAG_TYPE_SW)
        {
            // Find the top-most component under the cursor.
            ComponentItem* item = getTopmostComponent(event->scenePos());

            // If the underlying object is a HW mapping item, accept the drag here.
            // TODO: Alt modifier for MoveAction?
            if (item != 0 && item->type() == HWMappingItem::Type)
            {
                HWMappingItem* mappingItem = static_cast<HWMappingItem*>(item);

                if (mappingItem->componentModel()->isCpu())
                {
                    event->setDropAction(Qt::CopyAction);
                }
                else
                {
                    event->setDropAction(Qt::MoveAction);
                }
            }
            else if (item != 0 && item->type() == SWComponentItem::Type)
            {
                SWComponentItem* swCompItem = static_cast<SWComponentItem*>(item);

                if (!swCompItem->isImported())
                {
                    event->setDropAction(Qt::MoveAction);
                }
                else
                {
                    event->setDropAction(Qt::IgnoreAction);
                }
            }
            else
            {
                // Otherwise check which column should receive the SW component.
                GraphicsColumn* column = getLayout()->findColumnAt(snapPointToGrid(event->scenePos()));

                if (column != 0)
                {
                    event->setDropAction(Qt::CopyAction);
                }
                else
                {
                    event->setDropAction(Qt::IgnoreAction);
                }
            }

            event->accept();
        }
        else if (dragType_ == DRAG_TYPE_HW)
        {
            QVariant data = event->mimeData()->imageData();

            if (!data.canConvert<VLNV>())
            {
                return;
            }

            VLNV vlnv = data.value<VLNV>();

            if (vlnv != getEditedComponent()->getVlnv())
            {
                event->setDropAction(Qt::LinkAction);
            }
            else
            {
                event->setDropAction(Qt::IgnoreAction);
            }

            event->accept();
        }
        else if (dragType_ == DRAG_TYPE_DEFINITION)
        {
            if (dragEndPoint_)
            {
                dragEndPoint_->setHighlight(ConnectionEndpoint::HIGHLIGHT_OFF);
                dragEndPoint_ = 0;
            }

            // Check if there is an endpoint close enough the cursor.
            SWConnectionEndpoint* endpoint =
                DiagramUtil::snapToItem<SWConnectionEndpoint>(event->scenePos(), this, AL_UI::GridSize);

            if (endpoint != 0 && !endpoint->isInvalid())
            {
                dragEndPoint_ = endpoint;
            }

            // Allow the drop event if the end point is undefined or there are no connections
            // and the encompassing component is unpackaged.
            if (dragEndPoint_ != 0 &&
                (dragEndPoint_->getType() == SWConnectionEndpoint::ENDPOINT_TYPE_UNDEFINED ||
                (!dragEndPoint_->isConnected() && dragEndPoint_->getOwnerComponent() != 0)))
            {
                event->setDropAction(Qt::CopyAction);
                dragEndPoint_->setHighlight(SWConnectionEndpoint::HIGHLIGHT_HOVER);
            }
            else
            {
                event->setDropAction(Qt::IgnoreAction);
            }
        }
        else if (dragType_ == DRAG_TYPE_DESIGN)
        {
            event->setDropAction(Qt::CopyAction);
        }
        else
        {
            event->setDropAction(Qt::IgnoreAction);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::openComponentActionEnabled()
    //-----------------------------------------------------------------------------
    bool SystemDesignDiagram::openComponentActionEnabled() const
    {
        if (!singleSelection())
        {
            return false;
        }

        bool openEnabled = false;

        QGraphicsItem* selectedItem = selectedItems().first();
        if (selectedItem->type() == SWComponentItem::Type || selectedItem->type() == HWMappingItem::Type)
        {
            openEnabled = dynamic_cast<ComponentItem*>(selectedItem)->componentModel()->getVlnv().isValid();
        }

        return openEnabled;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::selectedItemIsCorrectType()
    //-----------------------------------------------------------------------------
    bool SystemDesignDiagram::selectedItemIsCorrectType() const
    {
        int type = selectedItems().first()->type();

        return type == SystemColumn::Type || type == SWComponentItem::Type || type == SWPortItem::Type ||
            type == SWInterfaceItem::Type || type == ComGraphicsConnection::Type ||
            type == ApiGraphicsConnection::Type || type == GraphicsConnection::Type || type == StickyNote::Type ||
            type == Association::Type;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::isHierarchicalComponent()
    //-----------------------------------------------------------------------------
    bool SystemDesignDiagram::isHierarchicalComponent(QGraphicsItem* item) const
    {
        SWComponentItem* component = qgraphicsitem_cast<SWComponentItem*>(item);
        if (component)
        {
            return component->componentModel()->isHierarchical();
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::copyActionEnabled()
    //-----------------------------------------------------------------------------
    bool SystemDesignDiagram::copyActionEnabled() const
    {
        QList<QGraphicsItem*> items = selectedItems();    
        if (items.empty())
        {
            return false;
        }

        int itemType = getCommonItemType(items);
        return !isProtected() && (itemType == SWPortItem::Type || itemType == SWInterfaceItem::Type || 
            itemType == SWComponentItem::Type || itemType == SystemColumn::Type);     
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::pasteActionEnabled()
    //-----------------------------------------------------------------------------
    bool SystemDesignDiagram::pasteActionEnabled() const
    {
        QMimeData const* mimeData = QApplication::clipboard()->mimeData();
    
        if (isProtected() || !mimeData || !mimeData->hasImage())
        {
            return false;
        }

        bool pasteEnabled = false;

        QList<QGraphicsItem*> items = selectedItems();    
        if (items.empty())
        {
            pasteEnabled = mimeData->imageData().canConvert<ComponentCollectionCopyData>() ||
                mimeData->imageData().canConvert<ColumnCollectionCopyData>() ||
                (onlySW_ && mimeData->imageData().canConvert<PortCollectionCopyData>());
        }
        else
        {
            int type = getCommonItemType(items);

            if (type == SWComponentItem::Type)
            {
                pasteEnabled = singleSelection() && draftSelected() && 
                    mimeData->imageData().canConvert<PortCollectionCopyData>();
            }
            else if (type == SystemColumn::Type)
            {
                pasteEnabled = mimeData->imageData().canConvert<ColumnCollectionCopyData>();
            }
            else if (type == HWMappingItem::Type)
            {
                pasteEnabled = singleSelection() && mimeData->imageData().canConvert<ComponentCollectionCopyData>();
            }
        }

        return pasteEnabled;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::openComponentByActiveView()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::openComponentByActiveView(ComponentItem* comp)
    {
        QString viewName = getActiveViewOf(comp);

        // if view was found
        if (comp->componentModel()->hasView(viewName) && hierarchicalViewsOf(comp).contains(viewName))
        {
            openDesignForComponent(comp, viewName);
        }
        else
        {
            openInComponentEditor(comp);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::hierarchicalViewsOf()
    //-----------------------------------------------------------------------------
    QStringList SystemDesignDiagram::hierarchicalViewsOf(ComponentItem* component) const
    {
        return component->componentModel()->getHierViews();
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::componentType()
    //-----------------------------------------------------------------------------
    int SystemDesignDiagram::componentType() const
    {
        return SWComponentItem::Type;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::offpageConnectorType()
    //-----------------------------------------------------------------------------
    int SystemDesignDiagram::offpageConnectorType() const
    {
        return OffPageConnectorItem::Type;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::connectionType()
    //-----------------------------------------------------------------------------
    int SystemDesignDiagram::connectionType() const
    {
        return GraphicsConnection::Type;
    }

    //-----------------------------------------------------------------------------
    // Function: onSelected()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::onSelected(QGraphicsItem* newSelection)
    {
        // Activate the correct views when something has been selected.
        if (newSelection)
        { 
            // Check if the selected item was a component.
            if (dynamic_cast<ComponentItem*>(newSelection) != 0)
            {
                ComponentItem* item = static_cast<ComponentItem*>(newSelection);
                //emit componentSelected(item);
                emit AwmSignal::GetInst()->signalDesignDiagramNotifyUserComponentSelected(this, item);

                if (item->componentModel()->getImplementation() == AL_IPXACTModels::KactusAttribute::HW)
                {
                    emit AwmSignal::GetInst()->signalHelpUrlRequested("swsysdesign/hwmappinginstance.html");
                }
                else
                {
                    emit AwmSignal::GetInst()->signalHelpUrlRequested("swsysdesign/swinstance.html");
                }
            }
            else if (dynamic_cast<ConnectionEndpoint*>(newSelection) != 0)
            {
                emit interfaceSelected(static_cast<ConnectionEndpoint*>(newSelection));
                emit AwmSignal::GetInst()->signalDesignDiagramNotifyUserInterfaceSelected(this, static_cast<ConnectionEndpoint*>(newSelection));

            }
            else if (dynamic_cast<GraphicsConnection*>(newSelection) != 0)
            {
                GraphicsConnection* conn = static_cast<GraphicsConnection*>(newSelection);
                emit connectionSelected(conn);
                emit AwmSignal::GetInst()->signalDesignDiagramNotifyUserConnectionSelected(this, conn);

                if (conn->getConnectionType() == ConnectionEndpoint::ENDPOINT_TYPE_API)
                {
                    emit AwmSignal::GetInst()->signalHelpUrlRequested("swsysdesign/apiconnection.html");
                }
                else if (conn->getConnectionType() == ConnectionEndpoint::ENDPOINT_TYPE_COM)
                {
                    emit AwmSignal::GetInst()->signalHelpUrlRequested("swsysdesign/comconnection.html");
                }
                else
                {
                    emit AwmSignal::GetInst()->signalHelpUrlRequested("swsysdesign/undefinedconnection.html");
                }
            }
            else
            {
                // Otherwise inform others that nothing is currently selected.
                emit clearItemSelection();

                if (onlySW_)
                {
                    emit AwmSignal::GetInst()->signalHelpUrlRequested("swsysdesign/swdesign.html");
                }
                else
                {
                    emit AwmSignal::GetInst()->signalHelpUrlRequested("swsysdesign/systemdesign.html");
                }
            }
        }
        else
        {
            // Clear the selection.
            emit clearItemSelection();

            if (onlySW_)
            {
                emit AwmSignal::GetInst()->signalHelpUrlRequested("swsysdesign/swdesign.html");
            }
            else
            {
                emit AwmSignal::GetInst()->signalHelpUrlRequested("swsysdesign/systemdesign.html");
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::loadDesign()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::loadDesign(QSharedPointer<AL_IPXACTModels::Design> design)
    {
        if (design->getColumns().isEmpty())
        {
            if (onlySW_)
            {
                design->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
                    "Low-level", AL_IPXACTModels::ColumnTypes::COMPONENTS, 0, GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH)));
                design->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
                    "Middle-level", AL_IPXACTModels::ColumnTypes::COMPONENTS, 0, GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH)));
                design->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
                    "High-level", AL_IPXACTModels::ColumnTypes::COMPONENTS, 0, GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH)));
                design->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
                    "Out", AL_IPXACTModels::ColumnTypes::IO, 0, GraphicsColumnConstants::IO_COLUMN_WIDTH)));
            }
            else
            {
                design->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
                    "SW Components", AL_IPXACTModels::ColumnTypes::COMPONENTS, 0, GraphicsColumnConstants::SYSTEM_COLUMN_WIDTH)));
                design->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
                    "SW Components", AL_IPXACTModels::ColumnTypes::COMPONENTS, 0, GraphicsColumnConstants::SYSTEM_COLUMN_WIDTH)));
            }
        }

        QMultiMap<unsigned int, QSharedPointer<AL_IPXACTModels::ColumnDesc> > orderedColumns;
        for (QSharedPointer<AL_IPXACTModels::ColumnDesc> desc : design->getColumns())
        {
            orderedColumns.insert(desc->getPosition(), desc);
        }

        for (QSharedPointer<AL_IPXACTModels::ColumnDesc> containedColumn : orderedColumns)
        {
            SystemColumn* column = new SystemColumn(containedColumn, getLayout().data());
            getLayout()->addColumn(column, true);
        }

        unsigned int colIndex = 0;

        // Create (HW) component instances.
        if (!onlySW_)
        {
            for (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance : *design->getComponentInstances())
            {
                QSharedPointer<AL_IPXACTModels::Document> libComponent = getDesignInterface()->getModel(*instance->getComponentRef());
                QSharedPointer<AL_IPXACTModels::Component> component = libComponent.staticCast<AL_IPXACTModels::Component>();

                // Only hardware components are applicable in this loop.
                if (instance->isDraft() || component->getImplementation() != AL_IPXACTModels::KactusAttribute::HW)
                {
                    continue;
                }

                if (!component)
                {
    //                emit errorMessage(tr("The component '%1' instantiated in the design '%2' was not found in "
    //                    "the library").arg(instance->getComponentRef()->getName(), design->getVlnv().getName()));

                    // Create an unpackaged component so that we can still visualize the component instance->
                    component = QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component(*instance->getComponentRef()));
                    component->setImplementation(AL_IPXACTModels::KactusAttribute::HW);
                }

                HWMappingItem* item = new HWMappingItem(getDesignInterface(), getLibraryInterface(), component, instance); //instance->getConfigurableElementValues());
                item->setImported(instance->isImported());
                item->setImportRef(instance->getImportRef());
                item->setPropertyValues(instance->getPropertyValues());

                connect(item, SIGNAL(errorMessage(QString const&)), this, SIGNAL(errorMessage(QString const&)));

                // Check if the position is not found.
                if (instance->getPosition().isNull())
                {
                    getLayout()->getColumns().at(colIndex)->addItem(item);
                    colIndex = (colIndex + 1) % getLayout()->getColumns().size();
                }
                else
                {
                    item->setPos(instance->getPosition());

                    GraphicsColumn* column = getLayout()->findColumnAt(instance->getPosition());

                    if (column != 0 && column->isItemAllowed(item))
                    {
                        column->addItem(item, true);
                    }
                    else
                    {
                        getLayout()->getColumns().at(colIndex)->addItem(item);
                        colIndex = (colIndex + 1) % getLayout()->getColumns().size();
                    }
                }

                onComponentInstanceAdded(item);
            }
        }

        // Create SW instances.
        foreach (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance, *design->getComponentInstances())
        {
            QSharedPointer<AL_IPXACTModels::Component> component;

            if (!instance->getComponentRef()->isEmpty())
            {
                 component = getDesignInterface()->getModel(*instance->getComponentRef()).dynamicCast<AL_IPXACTModels::Component>();

                 if (!component && instance->getComponentRef()->isValid())
                 {
    //                 emit errorMessage(tr("The SW component '%1' instantiated in the design '%2' was not found in "
    //                     "the library").arg(instance->getComponentRef()->getName(), design->getVlnv().getName()));
                 }           
            }
        
            if(!component)
            {
                // Create an unpackaged component so that we can still visualize the component instance->
                component = QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component(*instance->getComponentRef()));
                component->setImplementation(AL_IPXACTModels::KactusAttribute::SW);
            }

            // Only software components are applicable in this loop.
            if (component->getImplementation() != AL_IPXACTModels::KactusAttribute::SW)
            {
                continue;
            }

            SWComponentItem* item = new SWComponentItem(getDesignInterface(), getLibraryInterface(), component, instance);
            connect(item, SIGNAL(openCSource(ComponentItem*)), this, SIGNAL(openCSource(ComponentItem*)));
            connect(item, SIGNAL(errorMessage(QString const&)), this, SIGNAL(errorMessage(QString const&)));

            item->setImported(instance->isImported());
            item->setImportRef(instance->getImportRef());
            item->setPos(instance->getPosition());
            item->setPropertyValues(instance->getPropertyValues());
            item->setFileSetRef(instance->getFileSetRef());

            if (instance->isDraft())
            {
                item->setDraft();
            }

            if (instance->getMapping().isEmpty())
            {
                // Check if the position is not found.
                if (instance->getPosition().isNull())
                {
                    getLayout()->getColumns().at(colIndex)->addItem(item);
                    colIndex = (colIndex + 1) % getLayout()->getColumns().size();
                }
                else
                {
                    GraphicsColumn* column = getLayout()->findColumnAt(instance->getPosition());

                    if (column != 0 && column->isItemAllowed(item))
                    {
                        column->addItem(item, true);
                    }
                    else
                    {
                        getLayout()->getColumns().at(colIndex)->addItem(item);
                        colIndex = (colIndex + 1) % getLayout()->getColumns().size();
                    }
                }
            }
            else
            {
                // Otherwise the mapping has been specified. Find the corresponding HW component instance->
                HWMappingItem* mappingItem = getHWComponentByUUID(instance->getMapping());

                if (mappingItem != 0)
                {
                    mappingItem->addItem(item, true);
                }
                else
                {
                    getLayout()->getColumns().at(colIndex)->addItem(item);
                    colIndex = (colIndex + 1) % getLayout()->getColumns().size();
                }
            }

            onComponentInstanceAdded(item);
        }

        if (onlySW_)
        {
            loadInterfaces(design);
        }

        loadApiDependencies(design);
        loadComConnections(design);

        // Refresh the layout of all HW mapping items.
        if (!onlySW_)
        {
            foreach (QGraphicsItem* item, items())
            {
                if (item->type() == HWMappingItem::Type)
                {
                    HWMappingItem* mappingItem = static_cast<HWMappingItem*>(item);
                    mappingItem->updateItemPositions();
                }
            }
        }

        // Refresh the layout so that all components are placed in correct positions according to the stacking.
        getLayout()->updatePositions();
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::loadInterfaces()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::loadInterfaces(QSharedPointer<AL_IPXACTModels::Design> design)
    {
        QStringList componentInterfaceNames;

        // Create SW interface items for the top-level API and COM interfaces.
        foreach (QSharedPointer<AL_IPXACTModels::ApiInterface> apiIf, getEditedComponent()->getApiInterfaces())
        {
            QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> graphicsData = findOrCreateInterfaceGraphicsData(design, apiIf->name());

            SWInterfaceItem* item (new SWInterfaceItem(getEditedComponent(), apiIf, graphicsData));

            // Add the interface to the first column where it is allowed to be placed.
            addInterfaceItemToLayout(item);

            componentInterfaceNames.append(apiIf->name());
        }

        foreach (QSharedPointer<AL_IPXACTModels::ComInterface> comIf, getEditedComponent()->getComInterfaces())
        {
            QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> graphicsData = findOrCreateInterfaceGraphicsData(design, comIf->name());

            SWInterfaceItem* item (new SWInterfaceItem(getEditedComponent(), comIf, graphicsData));

            // Add the interface to the first column where it is allowed to be placed.
            addInterfaceItemToLayout(item);

            componentInterfaceNames.append(comIf->name());
        }

        foreach (QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> graphicsData, design->getInterfaceGraphicsData())
        {
            if (!componentInterfaceNames.contains(graphicsData->getName()))
            {
                SWInterfaceItem* draftInterfaceItem (
                    new SWInterfaceItem(getEditedComponent(), graphicsData->getName(), graphicsData, 0));

                addInterfaceItemToLayout(draftInterfaceItem);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::findOrCreateInterfaceGraphicsData()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> SystemDesignDiagram::findOrCreateInterfaceGraphicsData(
        QSharedPointer<AL_IPXACTModels::Design> design, QString const& interfaceName)
    {
        foreach (QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> graphicsData, design->getInterfaceGraphicsData())
        {
            if (interfaceName == graphicsData->getName())
            {
                return graphicsData;
            }
        }

        QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> newGraphicsData (new AL_IPXACTModels::InterfaceGraphicsData(interfaceName));
        design->getVendorExtensions()->append(newGraphicsData);
        return newGraphicsData;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::addInterfaceItemToLayout()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::addInterfaceItemToLayout(SWInterfaceItem* item)
    {
        GraphicsColumn* targetColumn = getLayout()->findColumnAt(item->scenePos());
        if (targetColumn && targetColumn->isItemAllowed(item))
        {
            targetColumn->addItem(item);
        }
        else
        {
            getLayout()->addItem(item);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::loadComConnections()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::loadComConnections(QSharedPointer<AL_IPXACTModels::Design> design)
    {
        foreach (QSharedPointer<AL_IPXACTModels::ComInterconnection> conn, design->getComConnections())
        {
            ConnectionEndpoint* startPoint = findOrCreateEndpointItem(
                conn->getStartInterface(), ConnectionEndpoint::ENDPOINT_TYPE_COM, conn->name(), design);
            ConnectionEndpoint* endPoint = findOrCreateEndpointItem(
                conn->getEndInterface(), ConnectionEndpoint::ENDPOINT_TYPE_COM, conn->name(), design);

            if (startPoint && endPoint)
            {
                if (conn->isOffPage())
                {
                    startPoint = startPoint->getOffPageConnector();
                    endPoint = endPoint->getOffPageConnector();
                }

                QSharedPointer<AL_IPXACTModels::ConnectionRoute> comRoute = getInterconnectionRoute(conn->name());

                ComGraphicsConnection* connection =
                    new ComGraphicsConnection(startPoint, endPoint, conn, comRoute, true, this);

                if (comRoute->isOffpage())
                {
                    connection->setVisible(false);
                }

                connect(connection, SIGNAL(errorMessage(QString const&)),
                    this, SIGNAL(errorMessage(QString const&)));

                addItem(connection);
                connection->updatePosition();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::findOrCreateInterfaceItem()
    //-----------------------------------------------------------------------------
    ConnectionEndpoint* SystemDesignDiagram::findOrCreateEndpointItem(QSharedPointer<AL_IPXACTModels::HierInterface> endpointInterface,
        SWConnectionEndpoint::EndpointType type, QString const& connectionName,
        QSharedPointer<AL_IPXACTModels::Design> containingDesign)
    {
        QString interfaceReference = endpointInterface->getBusReference();
        QSharedPointer<AL_IPXACTModels::ActiveInterface> activeReference = endpointInterface.dynamicCast<AL_IPXACTModels::ActiveInterface>();
        if (activeReference)
        {
            QString componentReference = activeReference->getComponentReference();
            SystemComponentItem* componentItem = getComponent(componentReference);
            if (!componentItem)
            {
                emit errorMessage(
                    tr("Component '%1' containing interface '%2' in connection '%3' was not found in the design.")
                    .arg(componentReference).arg(endpointInterface->getBusReference()).arg(connectionName));
            }
            else
            {
                return findOrCreateSWPortItem(componentItem, interfaceReference, type, containingDesign);
            }
        }
        else
        {
            SWInterfaceItem* interfaceEndpoint = getSWInterfaceItem(interfaceReference);
            if (interfaceEndpoint->getType() == ConnectionEndpoint::ENDPOINT_TYPE_COM)
            {
                QSharedPointer<AL_IPXACTModels::ComInterface> componentCom = getEditedComponent()->getComInterface(interfaceReference);
                if (!componentCom)
                {
                    return createDummyInterface("COM", interfaceReference);
                }
            }
            else if (interfaceEndpoint->getType() == ConnectionEndpoint::ENDPOINT_TYPE_API)
            {
                QSharedPointer<AL_IPXACTModels::ApiInterface> componentApi = getEditedComponent()->getApiInterface(interfaceReference);
                if (!componentApi)
                {
                    return createDummyInterface("API", interfaceReference);
                }
            }

            return interfaceEndpoint;
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::getSWInterfaceItem()
    //-----------------------------------------------------------------------------
    SWInterfaceItem* SystemDesignDiagram::getSWInterfaceItem(QString const& interfaceName) const
    {
        SWInterfaceItem* endPoint = 0;

        foreach (QGraphicsItem* graphicsItem, items())
        {
            if (graphicsItem->type() == SWInterfaceItem::Type)
            {
                SWInterfaceItem* interfaceItem = qgraphicsitem_cast<SWInterfaceItem*>(graphicsItem);
                if (interfaceItem && interfaceName == interfaceItem->name())
                {
                    endPoint = interfaceItem;
                    break;
                }
            }
        }

        return endPoint;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::createDummyInterface()
    //-----------------------------------------------------------------------------
    ConnectionEndpoint* SystemDesignDiagram::createDummyInterface(QString const& itemType,
        QString const& interfaceReference)
    {
    //    emit errorMessage(tr("%1 interface '%2' was not found within the top component").
    //        arg(itemType).arg(interfaceReference));

        QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> graphicsData (new AL_IPXACTModels::InterfaceGraphicsData(interfaceReference));
        getDesign()->getVendorExtensions()->append(graphicsData);

        ConnectionEndpoint* hierarchicalInterface =
            new SWInterfaceItem(getEditedComponent(), interfaceReference, graphicsData, 0);
        hierarchicalInterface->setTemporary(true);
        hierarchicalInterface->updateInterface();

        return hierarchicalInterface;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::findOrCreatePortItem()
    //-----------------------------------------------------------------------------
    ConnectionEndpoint* SystemDesignDiagram::findOrCreateSWPortItem(SystemComponentItem* containingItem,
        QString const& interfaceReference, SWConnectionEndpoint::EndpointType type,
        QSharedPointer<AL_IPXACTModels::Design> containingDesign)
    {
        ConnectionEndpoint* portEndpoint = containingItem->getSWPort(interfaceReference, type);

        if (!portEndpoint)
        {
            QString interfaceType = "API";
            if (type == SWConnectionEndpoint::ENDPOINT_TYPE_COM)
            {
                interfaceType = "COM";
            }

    //        emit errorMessage(tr("%1 interface '%2' was not found in the component '%3'").
    //            arg(interfaceType).arg(interfaceReference).arg(containingItem->name()));

            portEndpoint = createMissingPort(interfaceReference, ConnectionEndpoint::ENDPOINT_TYPE_UNDEFINED,
                containingItem, containingDesign);
        }

        return portEndpoint;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::getInterconnectionRoute()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::ConnectionRoute> SystemDesignDiagram::getInterconnectionRoute(QString const& interconnectionName)
        const
    {
        foreach (QSharedPointer<AL_IPXACTModels::ConnectionRoute> route, getDesign()->getRoutes())
        {
            if (route->name() == interconnectionName)
            {
                return route;
            }
        }

        return QSharedPointer<AL_IPXACTModels::ConnectionRoute> (new AL_IPXACTModels::ConnectionRoute(interconnectionName));
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::loadApiDependencies()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::loadApiDependencies(QSharedPointer<AL_IPXACTModels::Design> design)
    {
        foreach (QSharedPointer<AL_IPXACTModels::ApiInterconnection> dependency, design->getApiConnections())
        {
            ConnectionEndpoint* startPoint = findOrCreateEndpointItem(
                dependency->getStartInterface(), ConnectionEndpoint::ENDPOINT_TYPE_API, dependency->name(), design);
            ConnectionEndpoint* endPoint = findOrCreateEndpointItem(
                dependency->getEndInterface(), ConnectionEndpoint::ENDPOINT_TYPE_API, dependency->name(), design);

            if (dependency->isOffPage())
            {
                startPoint = startPoint->getOffPageConnector();
                endPoint = endPoint->getOffPageConnector();
            }

            QSharedPointer<AL_IPXACTModels::ConnectionRoute> apiRoute = getInterconnectionRoute(dependency->name());
            ApiGraphicsConnection* connection =
                new ApiGraphicsConnection(startPoint, endPoint, dependency, apiRoute, true, this);

            connection->setImported(dependency->isImported());

            if (apiRoute->isOffpage())
            {
                connection->setVisible(false);
            }

            connect(connection, SIGNAL(errorMessage(QString const&)),
                this, SIGNAL(errorMessage(QString const&)));

            addItem(connection);
            connection->updatePosition();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: getHWComponent()
    //-----------------------------------------------------------------------------
    HWMappingItem* SystemDesignDiagram::getHWComponent(QString const& instanceName)
    {
        foreach (QGraphicsItem *item, items())
        {
            if (item->type() == HWMappingItem::Type)
            {
                HWMappingItem* comp = qgraphicsitem_cast<HWMappingItem*>(item);

                if (comp->name() == instanceName)
                {
                    return comp;
                }
            }
        }

    //    emit errorMessage(tr("Component %1 was not found in the design").arg(instanceName));
        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: getHWComponent()
    //-----------------------------------------------------------------------------
    HWMappingItem* SystemDesignDiagram::getHWComponentByUUID(QString const& uuid)
    {
        foreach (QGraphicsItem *item, items())
        {
            if (item->type() == HWMappingItem::Type)
            {
                HWMappingItem* comp = qgraphicsitem_cast<HWMappingItem*>(item);

                if (comp->getUuid() == uuid)
                {
                    return comp;
                }
            }
        }

    //    emit errorMessage(tr("Component with UUID %1 was not found in the design").arg(uuid));
        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::getComponent()
    //-----------------------------------------------------------------------------
    SystemComponentItem* SystemDesignDiagram::getComponent(QString const& instanceName)
    {
        foreach (QGraphicsItem *item, items())
        {
            SystemComponentItem* comp = dynamic_cast<SystemComponentItem*>(item);

            if (comp != 0 && comp->name() == instanceName)
            {
                return comp;
            }
        }

    //    emit errorMessage(tr("Component %1 was not found in the design").arg(instanceName));
        return nullptr;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::createMissingPort()
    //-----------------------------------------------------------------------------
    SWPortItem* SystemDesignDiagram::createMissingPort(QString const& portName, ConnectionEndpoint::EndpointType type,
                                                       SystemComponentItem* component, QSharedPointer<AL_IPXACTModels::Design> design)
    {
        SWPortItem* port = new SWPortItem(portName, component->componentModel(), component);
        component->addPort(port);

        foreach (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance, *design->getComponentInstances())
        {
            if (instance->getInstanceName() == component->name())
            {
                if (type == ConnectionEndpoint::ENDPOINT_TYPE_API)
                {
                    port->setPos(instance->getApiInterfacePositions().value(portName));
                }
                else if (type == ConnectionEndpoint::ENDPOINT_TYPE_COM)
                {
                    port->setPos(instance->getComInterfacePositions().value(portName));
                }

                component->onMovePort(port);
                return port;
            }
        }

        return port;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::importDesign()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::importDesign(QSharedPointer<AL_IPXACTModels::Design> design, IGraphicsItemStack* stack,
                                           QPointF const& guidePos)
    {
        // Map which hold name mappings for SW instances.
        QMap<QString, QString> nameMappings;

        // Import SW instances.
        foreach (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance, *design->getComponentInstances())
        {
            QSharedPointer<AL_IPXACTModels::Document> libComponent = getDesignInterface()->getModel(*instance->getComponentRef());
            QSharedPointer<AL_IPXACTModels::Component> component = libComponent.staticCast<AL_IPXACTModels::Component>();

            if (!component)
            {
    //            emit errorMessage(tr("SW component %1 instantiated in the imported design was not "
    //                                 "found in the library").arg(instance->getComponentRef()->toString()));

                // Create an unpackaged component so that we can still visualize the component instance->
                component = QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component(*instance->getComponentRef()));
                component->setImplementation(AL_IPXACTModels::KactusAttribute::SW);
            }

            // Only software components are applicable in this loop.
            if (component->getImplementation() != AL_IPXACTModels::KactusAttribute::SW)
            {
                continue;
            }

            // Determine a unique name for the instance->
            QString instanceName = instance->getInstanceName();

            if (getComponent(instanceName) != 0)
            {
                instanceName = createInstanceName(instanceName);
            }

            nameMappings.insert(instance->getInstanceName(), instanceName);

            SWComponentItem* item = new SWComponentItem(getDesignInterface(), getLibraryInterface(), component, instance);
            item->setImported(instance->isImported());
            item->setImportRef(instance->getImportRef());
            item->setPos(stack->mapStackFromScene(guidePos));
            item->setPropertyValues(instance->getPropertyValues());
            item->setFileSetRef(instance->getFileSetRef());

            connect(item, SIGNAL(openCSource(ComponentItem*)), this, SIGNAL(openCSource(ComponentItem*)));
            connect(item, SIGNAL(errorMessage(QString const&)), this, SIGNAL(errorMessage(QString const&)));
        
            // Add the instance to the specified stack.
            stack->addItem(item);
        }

        // Import API dependencies.
        foreach (QSharedPointer<AL_IPXACTModels::ApiInterconnection> dependency, design->getApiConnections())
        {
            // Find the referenced components.
            QString startComponentReference = dependency->getStartInterface()->getComponentReference();
            QString startApiReference = dependency->getStartInterface()->getBusReference();

            SystemComponentItem* comp1 = getComponent(nameMappings.value(startComponentReference));

            if (comp1 == 0)
            {
    //            emit errorMessage(tr("Component '%1' was not found in the design").
    //                arg(nameMappings.value(startComponentReference)));
                continue;
            }

            QString endComponentReference = "";
            QString endApiReference = dependency->getEndInterface()->getBusReference();

            SystemComponentItem* comp2 = nullptr;

            QSharedPointer<AL_IPXACTModels::ActiveInterface> activeEndInterface =
                dependency->getEndInterface().dynamicCast<AL_IPXACTModels::ActiveInterface>();
            if (activeEndInterface)
            {
                endComponentReference = activeEndInterface->getComponentReference();

                comp2 = getComponent(nameMappings.value(endComponentReference));
                if (comp2 == 0)
                {
    //                emit errorMessage(tr("Component '%1' was not found in the design").
    //                    arg(nameMappings.value(endComponentReference)));
                    continue;
                }
            }

            // Find the connected ports in the components.
            ConnectionEndpoint* port1 = static_cast<SWPortItem*>(comp1->getSWPort(startApiReference,
                SWConnectionEndpoint::ENDPOINT_TYPE_API));

            if (port1 == 0)
            {
    //            emit errorMessage(tr("API interface '%1' was not found in the component '%2'").
    //                arg(startApiReference).arg(startComponentReference));

                port1 = createMissingPort(startApiReference, SWConnectionEndpoint::ENDPOINT_TYPE_API, comp1, design);
            }

            ConnectionEndpoint* port2 = static_cast<SWPortItem*>(comp2->getSWPort(endApiReference,
                SWConnectionEndpoint::ENDPOINT_TYPE_API));

            if (port2 == 0)
            {
    //            emit errorMessage(tr("API interface '%1' was not found in the component '%2'").
    //                arg(endApiReference).arg(endComponentReference));

                port2 = createMissingPort(endApiReference, SWConnectionEndpoint::ENDPOINT_TYPE_API, comp2, design);
            }

            if (dependency->isOffPage())
            {
                port1 = port1->getOffPageConnector();
                port2 = port2->getOffPageConnector();
            }

            GraphicsConnection* connection = new GraphicsConnection(port1, port2, true,
                dependency->name(), dependency->displayName(), dependency->description(), this);
            connection->setImported(dependency->isImported());

            if (dependency->isOffPage())
            {
                connection->setVisible(false);
            }

            connect(connection, SIGNAL(errorMessage(QString const&)),
                this, SIGNAL(errorMessage(QString const&)));

            addItem(connection);
            connection->updatePosition();
        }

        // Import COM connections.
        foreach (QSharedPointer<AL_IPXACTModels::ComInterconnection> conn, design->getComConnections())
        {
            // Find the referenced components.
            QString startComponentReference = conn->getStartInterface()->getComponentReference();
            QString startComReference = conn->getStartInterface()->getBusReference();

            SystemComponentItem* comp1 = getComponent(nameMappings.value(startComponentReference));

            if (comp1 == 0)
            {
    //            emit errorMessage(tr("Component '%1' was not found in the design").
    //                arg(nameMappings.value(startComponentReference)));
                continue;
            }

            SystemComponentItem* comp2 = nullptr;

            QString endComponentReference ="";
            QString endcomReference = conn->getEndInterface()->getBusReference();
            QSharedPointer<AL_IPXACTModels::ActiveInterface> activeEndInterface = conn->getEndInterface().dynamicCast<AL_IPXACTModels::ActiveInterface>();
            if (activeEndInterface)
            {
                endComponentReference = activeEndInterface->getComponentReference();
                comp2 = getComponent(nameMappings.value(endComponentReference));

                if (comp2 == nullptr)
                {
    //                emit errorMessage(tr("Component '%1' was not found in the design").arg(
    //                    nameMappings.value(endComponentReference)));
                    continue;
                }
            }

            // Find the connected ports in the components.
            ConnectionEndpoint* port1 = comp1->getSWPort(startComReference, SWConnectionEndpoint::ENDPOINT_TYPE_COM);

            if (port1 == 0)
            {
    //            emit errorMessage(tr("COM interface '%1' was not found in the component '%2'").
    //                arg(startComReference).arg(startComponentReference));
                continue;
            }

            ConnectionEndpoint* port2 = 0;
            if (comp2 != nullptr)
            {
                port2 = comp2->getSWPort(endcomReference, SWConnectionEndpoint::ENDPOINT_TYPE_COM);
            }

            if (port2 == 0)
            {
    //            emit errorMessage(tr("API interface '%1' was not found in the component '%2'").
    //                arg(endcomReference).arg(endComponentReference));
                continue;
            }

            if (conn->isOffPage())
            {
                port1 = port1->getOffPageConnector();
                port2 = port2->getOffPageConnector();
            }

            GraphicsConnection* connection = new GraphicsConnection(
                port1, port2, true, conn->name(), conn->displayName(), conn->description(), this);

            if (conn->isOffPage())
            {
                connection->setVisible(false);
            }

            connect(connection, SIGNAL(errorMessage(QString const&)),
                this, SIGNAL(errorMessage(QString const&)));

            addItem(connection);
            connection->updatePosition();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::createConnection()
    //-----------------------------------------------------------------------------
    GraphicsConnection* SystemDesignDiagram::createConnection(ConnectionEndpoint* startPoint, 
        ConnectionEndpoint* endPoint)
    {
        QSharedPointer<AL_IPXACTModels::ConnectionRoute> route(new AL_IPXACTModels::ConnectionRoute(""));

        GraphicsConnection* connection;

        if (startPoint->isCom() || endPoint->isCom())
        {
            QSharedPointer<AL_IPXACTModels::ComInterconnection> interconnection(new AL_IPXACTModels::ComInterconnection());

            QSharedPointer<AL_IPXACTModels::HierInterface> startInterface = createEndpointInterface(startPoint);
            interconnection->setInterface(startInterface);

            QSharedPointer<AL_IPXACTModels::HierInterface> endInterface = createEndpointInterface(endPoint);
            interconnection->setInterface(endInterface);

            ComGraphicsConnection* comGraphicsConnection =
                new ComGraphicsConnection(startPoint, endPoint, interconnection, route, false, this);

            QString connectionName = comGraphicsConnection->createDefaultName();
            interconnection->setName(connectionName);
            route->setName(connectionName);

            connection = comGraphicsConnection;
        }
        else
        {
            QSharedPointer<AL_IPXACTModels::ApiInterconnection> interconnection (new AL_IPXACTModels::ApiInterconnection());

            QSharedPointer<AL_IPXACTModels::HierInterface> startInterface = createEndpointInterface(startPoint);
            interconnection->setInterface(startInterface);

            QSharedPointer<AL_IPXACTModels::HierInterface> endInterface = createEndpointInterface(endPoint);
            interconnection->setInterface(endInterface);

            ApiGraphicsConnection* apiGraphicsConnection =
                new ApiGraphicsConnection(startPoint, endPoint, interconnection, route, false, this);

            QString connectionName = apiGraphicsConnection->createDefaultName();
            interconnection->setName(connectionName);
            route->setName(connectionName);

            connection = apiGraphicsConnection;
        }

        return connection;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::createEndpointInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::HierInterface> SystemDesignDiagram::createEndpointInterface(ConnectionEndpoint* connectionPoint)
    {
        QString componentReference ("");
        QString endPointName = connectionPoint->name();

        SWPortItem* portItem = dynamic_cast<SWPortItem*>(connectionPoint);
        if (portItem)
        {
            componentReference = connectionPoint->encompassingComp()->name();
        }
        else
        {
            SWInterfaceItem* interfaceItem = dynamic_cast<SWInterfaceItem*>(connectionPoint);
            if (interfaceItem)
            {
                componentReference = interfaceItem->getOwnerComponent()->getVlnv().getName();
            }
        }

        QSharedPointer<AL_IPXACTModels::HierInterface> endPointInterface;

        QString editedComponentName = getEditedComponent()->getVlnv().getName();
        if (componentReference == editedComponentName)
        {
            endPointInterface = QSharedPointer<AL_IPXACTModels::HierInterface> (new AL_IPXACTModels::HierInterface(endPointName));
        }
        else
        {
            endPointInterface =
                QSharedPointer<AL_IPXACTModels::ActiveInterface> (new AL_IPXACTModels::ActiveInterface(componentReference, endPointName));
        }

        return endPointInterface;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::createConnection()
    //-----------------------------------------------------------------------------
    GraphicsConnection* SystemDesignDiagram::createConnection(ConnectionEndpoint* startPoint, QPointF const& endPoint)
    {
        GraphicsConnection* connection;

        if (startPoint->isCom())
        {
            connection = new ComGraphicsConnection(startPoint->scenePos(), startPoint->getDirection(), endPoint,
                QVector2D(0.0f, 0.0f), this);
        }
        else
        {
            connection = new ApiGraphicsConnection(startPoint->scenePos(), startPoint->getDirection(), endPoint,
                QVector2D(0.0f, 0.0f), this);
        }

        connection->setZValue(1000);

        return connection;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::createAddCommandForConnection()
    //-----------------------------------------------------------------------------
    QSharedPointer<QUndoCommand> SystemDesignDiagram::createAddCommandForConnection(GraphicsConnection* connection)
    {
        ApiGraphicsConnection* apiConnection = dynamic_cast<ApiGraphicsConnection*>(connection);
        if (apiConnection)
        {
            return QSharedPointer<QUndoCommand>(new ApiConnectionAddCommand(this, apiConnection, getDesign()));
        }
        else
        {
            ComGraphicsConnection* comConnection = dynamic_cast<ComGraphicsConnection*>(connection);
            if (comConnection)
            {
                return QSharedPointer<QUndoCommand>(new ComConnectionAddCommand(this, comConnection, getDesign()));
            }
        }

        return QSharedPointer<QUndoCommand>(new QUndoCommand());
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::addTopLevelInterface()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::addTopLevelInterface(GraphicsColumn* column, QPointF const& pos)
    {
        QString interfaceName = createDraftInterfaceName("interface");
        QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> graphicsData (new AL_IPXACTModels::InterfaceGraphicsData(interfaceName));

        SWInterfaceItem* newItem = new SWInterfaceItem(getEditedComponent(), interfaceName, graphicsData, 0);

        newItem->setPos(snapPointToGrid(pos));

        // Save the positions of the other interfaces.
        QMap<SWInterfaceItem*, QPointF> oldPositions;

        foreach (QGraphicsItem* item, column->childItems())
        {
            if (item->type() == SWInterfaceItem::Type)
            {
                SWInterfaceItem* interface = static_cast<SWInterfaceItem*>(item);
                oldPositions.insert(interface, interface->scenePos());
            }
        }

        QSharedPointer<QUndoCommand> cmd(new SWInterfaceAddCommand(column, newItem, getDesign()));
        cmd->redo();

        // Determine if the other interfaces changed their position and create undo commands for them.
        QMap<SWInterfaceItem*, QPointF>::iterator cur = oldPositions.begin();

        while (cur != oldPositions.end())
        {
            if (cur.key()->scenePos() != cur.value())
            {
                new ItemMoveCommand(cur.key(), cur.value(), column, this, cmd.data());
            }

            ++cur;
        }

        getEditProvider()->addCommand(cmd);
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::createDraftInterfaceName()
    //-----------------------------------------------------------------------------
    QString SystemDesignDiagram::createDraftInterfaceName(QString const& baseName) const
    {
        // Determine a unique name by using a running number.
        int runningNumber = 0;

        QStringList interfaceNames;
        foreach (QSharedPointer<AL_IPXACTModels::ApiInterface> apiInterface, getEditedComponent()->getApiInterfaces())
        {
            interfaceNames.append(apiInterface->name());
        }
        foreach (QSharedPointer<AL_IPXACTModels::ComInterface> comInterface, getEditedComponent()->getComInterfaces())
        {
            interfaceNames.append(comInterface->name());
        }
        foreach (QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> graphicsData, getDesign()->getInterfaceGraphicsData())
        {
            if (!interfaceNames.contains(graphicsData->getName()))
            {
                interfaceNames.append(graphicsData->getName());
            }
        }


        QString format = "$InterfaceName$_$InterfaceNumber$";
        QString name = baseName;

        while (interfaceNames.contains(name))
        {
            name = format;
            name.replace("$InterfaceName$", baseName);
            name.replace("$InterfaceNumber$", QString::number(runningNumber));

            runningNumber++;
        }

        return name;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::draftAt()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::draftAt(QPointF const& clickedPosition)
    {
        // Find the bottom-most item under the cursor.
        QGraphicsItem* item = 0;
        QList<QGraphicsItem*> itemList = items(clickedPosition);

        if (!itemList.empty())
        {
            item = itemList.front();

            while (item->parentItem() != 0 && dynamic_cast<SystemComponentItem*>(item) == 0)
            {
                item = item->parentItem();
            }
        }

        // If the item was a SW component, add an undefined interface port to it.
        if (item != 0 && item->type() == SWComponentItem::Type)
        {
            SWComponentItem* comp = static_cast<SWComponentItem*>(item);

            // The component is unpackaged if it has an invalid vlnv.
            if (!comp->componentModel()->getVlnv().isValid())
            {
                QMap<SWPortItem*, QPointF> oldPositions;

                // Save old port positions.
                foreach (QGraphicsItem* item, comp->childItems())
                {
                    if (item->type() == SWPortItem::Type)
                    {
                        SWPortItem* port = static_cast<SWPortItem*>(item);
                        oldPositions.insert(port, port->pos());
                    }
                }

                QSharedPointer<QUndoCommand> cmd(new SWPortAddCommand(comp, snapPointToGrid(clickedPosition), this));
                cmd->redo();

                // Create child undo commands for the changed ports.
                QMap<SWPortItem*, QPointF>::iterator cur = oldPositions.begin();

                while (cur != oldPositions.end())
                {
                    if (cur.key()->pos() != cur.value())
                    {
                        new SWPortMoveCommand(cur.key(), cur.value(), this, cmd.data());
                    }

                    ++cur;
                }

                // Add the command to the edit stack.
                getEditProvider()->addCommand(cmd);
            }
        }
        else if (item == 0 || item->type() == HWMappingItem::Type)
        {
            IGraphicsItemStack* stack = 0;

            if (item != 0)
            {
                stack = dynamic_cast<IGraphicsItemStack*>(item);
            }
            else
            {
                stack = getLayout()->findColumnAt(clickedPosition);
            }

            if (stack != 0)
            {
                if (stack->getContentType() == AL_IPXACTModels::ColumnTypes::COMPONENTS)
                {
                    // Determine an unused name for the component instance.
                    QString name = createInstanceName("instance");

                    // Create a component model without a valid vlnv.
                    QSharedPointer<AL_IPXACTModels::Component> comp = QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component());
                    comp->setVlnv(VLNV());
                    comp->setImplementation(AL_IPXACTModels::KactusAttribute::SW);

				    // Create the corresponding diagram component.
				    QSharedPointer<AL_IPXACTModels::ComponentInstance> swInstance(new AL_IPXACTModels::ComponentInstance());
				    swInstance->setInstanceName(name);
                    swInstance->setDraft(true);

                    // Create the corresponding SW component item.
                    SWComponentItem* swCompItem = new SWComponentItem(getDesignInterface(), getLibraryInterface(), comp, swInstance);
                    swCompItem->setDraft();
                    swCompItem->setPos(snapPointToGrid(clickedPosition));

                    // Add to the design.

                    connect(swCompItem, SIGNAL(openCSource(ComponentItem*)), this, SIGNAL(openCSource(ComponentItem*)));
                    connect(swCompItem, SIGNAL(errorMessage(QString const&)), this, SIGNAL(errorMessage(QString const&)));

                    QSharedPointer<SystemComponentAddCommand> cmd(
                        new SystemComponentAddCommand(stack, swCompItem, this));

                    connect(cmd.data(), SIGNAL(componentInstantiated(ComponentItem*)),
                        this, SIGNAL(componentInstantiated(ComponentItem*)), Qt::UniqueConnection);
                    connect(cmd.data(), SIGNAL(componentInstanceRemoved(ComponentItem*)),
                        this, SIGNAL(componentInstanceRemoved(ComponentItem*)), Qt::UniqueConnection);

                    getEditProvider()->addCommand(cmd);
                    cmd->redo();
                }
                else if (stack->getContentType() == AL_IPXACTModels::ColumnTypes::IO)
                {
                    GraphicsColumn* column = dynamic_cast<GraphicsColumn*>(stack);
                    if (column)
                    {
                        addTopLevelInterface(column, clickedPosition);
                    }
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::replace()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::replace(ComponentItem* destComp, ComponentItem* sourceComp)
    {
        SystemComponentItem* destSystemComponent = dynamic_cast<SystemComponentItem*>(destComp);
        SystemComponentItem* sourceSystemComponent = dynamic_cast<SystemComponentItem*>(sourceComp);

        if (destSystemComponent && sourceSystemComponent)
        {
            // Perform the replacement. 
            QSharedPointer<ReplaceSystemComponentCommand> cmd(new ReplaceSystemComponentCommand(
                destSystemComponent, sourceSystemComponent, true, true, getDesign(), this));

            connect(cmd.data(), SIGNAL(componentInstantiated(ComponentItem*)),
                this, SIGNAL(componentInstantiated(ComponentItem*)), Qt::UniqueConnection);
            connect(cmd.data(), SIGNAL(componentInstanceRemoved(ComponentItem*)),
                this, SIGNAL(componentInstanceRemoved(ComponentItem*)), Qt::UniqueConnection);

            getEditProvider()->addCommand(cmd);
            cmd->redo();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::copySWInstances()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::copySWInstances(QList<QGraphicsItem*> const& items,
                                              ComponentCollectionCopyData &collection)
    {
        // Create instance copies.
        foreach (QGraphicsItem* item, items)
        {
            if (item->type() == SWComponentItem::Type)
            {
                SWComponentItem* comp = dynamic_cast<SWComponentItem*>(item);

                collection.instances.append(ComponentInstanceCopyData());
                ComponentInstanceCopyData& instance = collection.instances.back();

                // Take a copy of the component model so that we are not influenced by any changes to the original.
                instance.component = QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component(*comp->componentModel()));

                QSharedPointer<AL_IPXACTModels::ComponentInstance> copiedSWInstance = comp->getComponentInstance();
                instance.swInstance = QSharedPointer<AL_IPXACTModels::ComponentInstance>(new AL_IPXACTModels::ComponentInstance(*copiedSWInstance));
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::pasteSWInstances()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::pasteSWInstances(ComponentCollectionCopyData const collection, IGraphicsItemStack* stack,
                                               QUndoCommand* cmd, bool useCursorPos)
    {
        foreach (ComponentInstanceCopyData const instanceCopy, collection.instances)
        {
            // Create unique name for the component instance.
            QSharedPointer<AL_IPXACTModels::ComponentInstance> swInstanceCopy (new AL_IPXACTModels::ComponentInstance(*instanceCopy.swInstance.data()));

            QString instanceName = createInstanceName(instanceCopy.swInstance->getInstanceName());
            swInstanceCopy->setInstanceName(instanceName);

            // Take a copy of the component in case of a draft.
            QSharedPointer<AL_IPXACTModels::Component> component = instanceCopy.component;
            if (!component->getVlnv().isValid())
            {
                component = QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component(*instanceCopy.component));
            }

            SWComponentItem* comp = new SWComponentItem(getDesignInterface(), getLibraryInterface(), component, swInstanceCopy);

            if (useCursorPos)
            {
                comp->setPos(findCursorPositionMappedToScene());
            }
            else
            {
                comp->setPos(swInstanceCopy->getPosition());
            }

            if (swInstanceCopy->isDraft())
            {
                comp->setDraft();
            }

            IGraphicsItemStack* targetStack = stack;

            // Check if the stack does not accept the given component.
            if (!stack->isItemAllowed(comp))
            {
                targetStack = 0;

                // Find the first column that accepts the component.
                foreach (GraphicsColumn* otherColumn, getLayout()->getColumns())
                {
                    if (otherColumn->isItemAllowed(comp))
                    {
                        targetStack = otherColumn;
                        break;
                    }
                }
            }

            if (targetStack != 0)
            {
                SystemComponentAddCommand* childCmd = new SystemComponentAddCommand(targetStack, comp,  this, cmd);

                connect(childCmd, SIGNAL(componentInstantiated(ComponentItem*)),
                    this, SIGNAL(componentInstantiated(ComponentItem*)), Qt::UniqueConnection);
                connect(childCmd, SIGNAL(componentInstanceRemoved(ComponentItem*)),
                    this, SIGNAL(componentInstanceRemoved(ComponentItem*)), Qt::UniqueConnection);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::copyInterfaces()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::copyInterfaces(QList<QGraphicsItem*> const& items, PortCollectionCopyData& collection)
    {
        foreach (QGraphicsItem* item, items)
        {
            if (item->type() == SWPortItem::Type || item->type() == SWInterfaceItem::Type)
            {
                SWConnectionEndpoint* endpoint = static_cast<SWConnectionEndpoint*>(item);

                collection.ports.append(PortCopyData());
                PortCopyData& portData = collection.ports.back();
                portData.name = endpoint->name();
                portData.pos = endpoint->pos();

                if (endpoint->getApiInterface() != 0)
                {
                    portData.apiInterface = QSharedPointer<AL_IPXACTModels::ApiInterface>(new AL_IPXACTModels::ApiInterface(*endpoint->getApiInterface()));
                }

                if (endpoint->getComInterface() != 0)
                {
                    portData.comInterface = QSharedPointer<AL_IPXACTModels::ComInterface>(new AL_IPXACTModels::ComInterface(*endpoint->getComInterface()));
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::pasteInterfaces()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::pasteInterfaces(PortCollectionCopyData const& collection,
                                              SWComponentItem* targetComp, QUndoCommand* cmd)
    {
        foreach (PortCopyData const& portData, collection.ports)
        {
            // Interface must have a unique name within the component.
            QString uniqueName = portData.name;	

            unsigned int count = 0;

            while(targetComp->getSWPort(uniqueName, SWConnectionEndpoint::ENDPOINT_TYPE_COM) != 0 ||
                  targetComp->getSWPort(uniqueName, SWConnectionEndpoint::ENDPOINT_TYPE_API) != 0 )
            {
                ++count;
                uniqueName = portData.name + "_" + QString::number(count);			
            }

            SWPortItem* port = 0;

            if (portData.apiInterface != 0)
            {
                // Create a copy of the API interface.
                QSharedPointer<AL_IPXACTModels::ApiInterface> apiIf(new AL_IPXACTModels::ApiInterface(*portData.apiInterface));
                apiIf->setName(uniqueName);

                port = new SWPortItem(apiIf, targetComp->componentModel(), targetComp);
            }
            else if (portData.comInterface != 0)
            {
                QSharedPointer<AL_IPXACTModels::ComInterface> comIf(new AL_IPXACTModels::ComInterface(*portData.comInterface));
                comIf->setName(uniqueName);

                port = new SWPortItem(comIf, targetComp->componentModel(), targetComp);
            }
            else
            {
                port = new SWPortItem(uniqueName, targetComp->componentModel(), targetComp);
            }

            QPointF pos = snapPointToGrid(targetComp->mapFromScene(findCursorPositionMappedToScene()));
            port->setPos(pos);

            // Save the positions of the other interfaces.
            QMap<SWPortItem*, QPointF> oldPositions;

            foreach (QGraphicsItem* item, targetComp->childItems())
            {
                if (item->type() == SWPortItem::Type)
                {
                    SWPortItem* port = static_cast<SWPortItem*>(item);
                    oldPositions.insert(port, port->pos());
                }
            }

            // Run the actual command for pasting the interface.
            QUndoCommand* pasteCmd = new SWPortAddCommand(targetComp, port, this, cmd);
            pasteCmd->redo();

            // Determine if the other interfaces changed their position and create undo commands for them.
            QMap<SWPortItem*, QPointF>::iterator cur = oldPositions.begin();

            while (cur != oldPositions.end())
            {
                if (cur.key()->pos() != cur.value())
                {
                    new SWPortMoveCommand(cur.key(), cur.value(), this, pasteCmd);
                }

                ++cur;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::pasteInterfaces()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::pasteInterfaces(PortCollectionCopyData const& collection, IGraphicsItemStack* stack,
                                              QUndoCommand* cmd, bool useCursorPos)
    {
        foreach (PortCopyData const& portData, collection.ports)
        {
            QString uniqueName = createDraftInterfaceName(portData.name);

            SWInterfaceItem* interface = 0;

            QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> graphicsData(new AL_IPXACTModels::InterfaceGraphicsData(uniqueName));

            if (portData.apiInterface != 0)
            {
                // Create a copy of the API interface.
                QSharedPointer<AL_IPXACTModels::ApiInterface> apiIf(new AL_IPXACTModels::ApiInterface(*portData.apiInterface));
                apiIf->setName(uniqueName);

                interface = new SWInterfaceItem(getEditedComponent(), apiIf, graphicsData);
            }
            else if (portData.comInterface != 0)
            {
                QSharedPointer<AL_IPXACTModels::ComInterface> comIf(new AL_IPXACTModels::ComInterface(*portData.comInterface));
                comIf->setName(uniqueName);

                interface = new SWInterfaceItem(getEditedComponent(), comIf, graphicsData);
            }
            else
            {
                interface = new SWInterfaceItem(getEditedComponent(), uniqueName, graphicsData, 0);
            }

            if (useCursorPos)
            {
                interface->setPos(contextMenuPosition());
            }
            else
            {
                interface->setPos(portData.pos);
            }

            // Save the positions of the other interfaces.
            QMap<SWInterfaceItem*, QPointF> oldPositions;

            foreach (QGraphicsItem* item, dynamic_cast<SystemColumn*>(stack)->childItems())
            {
                if (item->type() == SWInterfaceItem::Type)
                {
                    SWInterfaceItem* interface = static_cast<SWInterfaceItem*>(item);
                    oldPositions.insert(interface, interface->scenePos());
                }
            }

            QUndoCommand* addCommand = new SWInterfaceAddCommand(stack, interface, getDesign(), cmd);
            addCommand->redo();

            // Determine if the other interfaces changed their position and create undo commands for them.
            QMap<SWInterfaceItem*, QPointF>::iterator cur = oldPositions.begin();

            while (cur != oldPositions.end())
            {
                if (cur.key()->scenePos() != cur.value())
                {
                    new ItemMoveCommand(cur.key(), cur.value(), stack, this, addCommand);
                }

                ++cur;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::createAutoConnector()
    //-----------------------------------------------------------------------------
    ComponentItemAutoConnector* SystemDesignDiagram::createAutoConnector(ComponentItem*) const
    {
        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::getEndPointForItem()
    //-----------------------------------------------------------------------------
    ConnectionEndpoint* SystemDesignDiagram::getEndPointForItem(AutoConnectorItem*)
    {
        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: SystemDesignDiagram::createConnectionBetweenEndPoints()
    //-----------------------------------------------------------------------------
    void SystemDesignDiagram::createConnectionBetweenEndPoints(ConnectionEndpoint*, ConnectionEndpoint*)
    {

    }

}; // end of 'namespace AL_UI'
