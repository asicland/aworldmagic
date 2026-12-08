#include <AWorldMagicAPI/BuildOptions.h>
/*
 *      Created on: 10.06.2024
 *      Author: P.H.G
 *      Filename: ProjectLibraryTreeModel.cpp
 *      Project: AWM
 *      Description :
 *          The model that contains the AL_KactusAPI::LibraryItems to display library hierarchically.
 */


#include "ProjectLibraryTreeModel.h"

namespace AL_AwmApi
{
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::ProjectLibraryTreeModel()
    //-----------------------------------------------------------------------------
    ProjectLibraryTreeModel::ProjectLibraryTreeModel(AL_KactusAPI::LibraryInterface* handler, QObject* parent) :
        QAbstractItemModel(parent),
        rootItem_(),
        handler_(handler)
    {
        // Changed: 14.10.2026 — Renamed from onResetModel. AWM slot prefix.
        slotResetModel();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::~ProjectLibraryTreeModel()
    //-----------------------------------------------------------------------------
    ProjectLibraryTreeModel::~ProjectLibraryTreeModel()
    {
        delete rootItem_;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::headerData()
    //-----------------------------------------------------------------------------
    QVariant ProjectLibraryTreeModel::headerData(int section, Qt::Orientation orientation, int role) const
    {
        if (section == 0 && orientation == Qt::Horizontal && role == Qt::DisplayRole)
        {
            return tr("Project items");
        }

        return QVariant();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::columnCount()
    //-----------------------------------------------------------------------------
    int ProjectLibraryTreeModel::columnCount(QModelIndex const&) const
    {
        return 1;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::rowCount()
    //-----------------------------------------------------------------------------
    int ProjectLibraryTreeModel::rowCount(QModelIndex const& parent) const
    {
        // only one column exists
        if (parent.column() > 0)
        {
            return 0;
        }

        AL_KactusAPI::LibraryItem* parentItem = 0;

        // if the given item is invalid, it is interpreted as root item
        if (!parent.isValid())
        {
            parentItem = rootItem_;
        }
        else
        {
            parentItem = static_cast<AL_KactusAPI::LibraryItem*>(parent.internalPointer());
        }

        // return how many children the parent has
        return parentItem->getNumberOfChildren();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::index()
    //-----------------------------------------------------------------------------
    QModelIndex ProjectLibraryTreeModel::index(int row, int column, QModelIndex const& parent) const
    {
        if (!hasIndex(row, column, parent))
        {
            return QModelIndex();
        }

        AL_KactusAPI::LibraryItem* parentItem = 0;

        // if the index of the parent is invalid then it is the root item
        if (!parent.isValid())
        {
            parentItem = rootItem_;
        }
        else
        {
            parentItem = static_cast<AL_KactusAPI::LibraryItem*>(parent.internalPointer());
        }

        if (!parentItem)
        {
            return QModelIndex();
        }

        // find the child item of the parent
        AL_KactusAPI::LibraryItem* child = parentItem->child(row);

        // if the child is found
        if (child)
        {
            return createIndex(row, column, child);
        }
        else
        {
            return QModelIndex();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::index()
    //-----------------------------------------------------------------------------
    QModelIndex ProjectLibraryTreeModel::index(AL_KactusAPI::LibraryItem* item)
    {
        // if pointer is null
        if (!item)
        {
            return QModelIndex();
        }

        // if this item has no parent then it is the root item
        AL_KactusAPI::LibraryItem* parent = item->parent();
        if (!parent)
        {
            return QModelIndex();
        }

        // create the index for the child
        return createIndex(item->row(), 0, item);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::parent()
    //-----------------------------------------------------------------------------
    QModelIndex ProjectLibraryTreeModel::parent(QModelIndex const& child) const
    {
        if (!child.isValid())
        {
            return QModelIndex();
        }

        AL_KactusAPI::LibraryItem* childItem = static_cast<AL_KactusAPI::LibraryItem*>(child.internalPointer());
        AL_KactusAPI::LibraryItem* parent = childItem->parent();

        // If the parent does not exist then this item is the root item.
        if (!parent)
        {
            return QModelIndex();
        }

        // If row is invalid then the grandparent does not exist and parent is the root.
        int row = parent->row();
        if (row == -1)
        {
            return QModelIndex();
        }

        return createIndex(row, 0, parent);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::data()
    //-----------------------------------------------------------------------------
    QVariant ProjectLibraryTreeModel::data(QModelIndex const& index, int role) const
    {
        if (!index.isValid())
        {
            return QVariant();
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());

        if (role == Qt::DisplayRole)
        {
            return item->name();
        }

        else if (role == Qt::ForegroundRole)
        {
            if (item->isValid())
            {
                return KactusColors::REGULAR_TEXT;
            }
            else
            {
                return KactusColors::ERROR;
            }
        }

        else if (role == Qt::ToolTipRole)
        {
            VLNV vlnv = item->getVLNV();

            // if item can identify a single library object
            if (vlnv.isValid())
            {
                QString text = "<b>Vendor:</b> " + vlnv.getVendor() + "<br>" +
                    "<b>Library:</b> " + vlnv.getLibrary() + "<br>" +
                    "<b>Name:</b> " + vlnv.getName() + "<br>" +
                    "<b>Version:</b> " + vlnv.getVersion() + "<br>";

                QSharedPointer<AL_IPXACTModels::Document const> document = handler_->getModelReadOnly(vlnv);

                if (document != 0 && !document->getDescription().isEmpty())
                {
                    text += "<br><b>Description:</b><br>" + document->getDescription();
                }

                text += "<br><b>File Path:</b><br>" + handler_->getPath(vlnv);
                return text;
            }

            // if item did not represent a single vlnv item
            return QVariant();
        }

        else if (role == Qt::DecorationRole)
        {
            VLNV vlnv = item->getVLNV();

            // if item represents a single vlnv object
            if (vlnv.isValid())
            {
                VLNV::IPXactType documentType = vlnv.getType();
                if (documentType == VLNV::COMPONENT)
                {
                    QSharedPointer<AL_IPXACTModels::Component const> component =
                        handler_->getModelReadOnly(vlnv).staticCast<AL_IPXACTModels::Component const>();

                    if (component != 0)
                    {
                        if (component->getImplementation() == AL_IPXACTModels::KactusAttribute::Implementation::SYSTEM)
                        {
                            return QIcon(":/resources/Res/system-component.png");
                        }
                        else if (component->getImplementation() == AL_IPXACTModels::KactusAttribute::SW)
                        {
                            if (component->isHierarchical())
                            {
                                return QIcon(":/resources/Res/hier-sw-component.png");
                            }
                            else
                            {
                                return QIcon(":/resources/Res/sw-component48x48.png");
                            }
                        }
                        else
                        {
                            if (component->isHierarchical())
                            {
                                return QIcon(":/resources/Res/hier-hw-component.png");
                            }
                            else
                            {
                                return QIcon(":/resources/Res/hw-component.png");
                            }
                        }
                    }

                    return QIcon(":/resources/Res/hw-component.png");
                }

                else if (documentType == VLNV::ABSTRACTIONDEFINITION)
                {
                    return QIcon(":/resources/Res/abs-def.png");
                }

                else if (documentType == VLNV::BUSDEFINITION)
                {
                    return QIcon(":/resources/Res/bus-def.png");
                }

                else if (documentType == VLNV::CATALOG)
                {
                    return QIcon(":/resources/Res/catalog.png");
                }

                else if (documentType == VLNV::COMDEFINITION)
                {
                    return QIcon(":/resources/Res/new-com_definition.png");
                }

                else if (documentType == VLNV::APIDEFINITION)
                {
                    return QIcon(":/resources/Res/new-api_definition.png");
                }

                else if (documentType == VLNV::DESIGN)
                {
                    // Determine the design type.
                    QSharedPointer<const AL_IPXACTModels::Design> design = handler_->getModelReadOnly<AL_IPXACTModels::Design>(vlnv);
                    if (design && (design->getImplementation() == AL_IPXACTModels::KactusAttribute::SW ||
                        design->getImplementation() == AL_IPXACTModels::KactusAttribute::Implementation::SYSTEM))
                    {
                        return QIcon(":/resources/Res/sw-design48x48.png");
                    }
                    else
                    {
                        return QIcon(":/resources/Res/hw-design.png");
                    }
                }

                else if (documentType == VLNV::DESIGNCONFIGURATION)
                {
                    return QIcon(":/resources/Res/configuration.png");
                }
            }
        }
        else if (role == Qt::WhatsThisRole)
        {
            VLNV vlnv = item->getVLNV();

            // if item represents a single vlnv object
            if (vlnv.isValid())
            {
                VLNV::IPXactType documentType = vlnv.getType();
                int ipxActTypeValue = (int)documentType;
                int kactusAttrValue = 0;

                if (documentType == VLNV::COMPONENT)
                {
                    QSharedPointer<AL_IPXACTModels::Component const> component = handler_->getModelReadOnly(vlnv).staticCast<AL_IPXACTModels::Component const>();
                    if (component != 0)
                    {
                        kactusAttrValue = (int)component->getImplementation();
                    }
                }
                else if (documentType == VLNV::DESIGN)
                {
                    // Determine the design type.
                    QSharedPointer<const AL_IPXACTModels::Design> design = handler_->getModelReadOnly<AL_IPXACTModels::Design>(vlnv);
                    if (design != nullptr) {
                        kactusAttrValue = (int)design->getImplementation();
                    }
                }

                return ((kactusAttrValue << 8) & 0xFF) | ipxActTypeValue;
            }
        }
        return QVariant();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::flags()
    //-----------------------------------------------------------------------------
    Qt::ItemFlags ProjectLibraryTreeModel::flags(QModelIndex const& index) const
    {
        if (!index.isValid())
        {
            return Qt::ItemIsEnabled;
        }

        return (Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::hasChildren()
    //-----------------------------------------------------------------------------
    bool ProjectLibraryTreeModel::hasChildren(QModelIndex const& parent) const
    {
        // only one column exists
        if (parent.column() > 0)
        {
            return false;
        }

        AL_KactusAPI::LibraryItem* parentItem = 0;

        // if the given item is invalid, it is interpreted as root item
        if (!parent.isValid())
        {
            parentItem = rootItem_;
        }
        else
        {
            parentItem = static_cast<AL_KactusAPI::LibraryItem*>(parent.internalPointer());
        }

        // return how many children the parent has
        return parentItem->hasChildren();
    }

    // Changed: 14.10.2026 — Renamed from onExportItem. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotExportItem()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotExportItem(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
        // Changed: 14.10.2026 — Renamed from exportItems. AWM signal prefix.

        emit signalExportItems(item->name(), item->getVLNVs().toList());
    }

    // Changed: 14.10.2026 — Renamed from onDeleteItem. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotDeleteItem()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotDeleteItem(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* child = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
        AL_KactusAPI::LibraryItem* toRemove = child->findHighestUnique();

        // Changed: 14.10.2026 — Renamed from removeVLNV. AWM signal prefix.
        // inform the library handler that these VLNVs should be removed
        emit signalRemoveVLNV(toRemove->getVLNVs().toList());
    }

    // Changed: 14.10.2026 — Renamed from onRemoveVLNV. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotRemoveVLNV()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotRemoveVLNV(VLNV const& vlnv)
    {
        if (!vlnv.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* toRemove = rootItem_->findHighestUnique(vlnv);

        // Remove the item and it's sub-items.
        if (toRemove)
        {
            removeLibraryItem(toRemove);
        }
    }

    // Changed: 14.10.2026 — Renamed from onAddVLNV. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotAddVLNV()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotAddVLNV(VLNV const& vlnv)
    {
        if (!vlnv.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* parentItem = rootItem_->findHighestUnique(vlnv);

        QModelIndex parentIndex;

        // if the highest unique is not the root
        if (parentItem != rootItem_)
        {
            int row = parentItem->row();
            Q_ASSERT(row >= 0);

            parentIndex = createIndex(row, 0, parentItem);
        }

        int rowToAdd = parentItem->getNumberOfChildren();

        beginInsertRows(parentIndex, rowToAdd, rowToAdd);
        rootItem_->createChild(vlnv, static_cast<AL_KactusAPI::LibraryItem::Level>(0));
        endInsertRows();
        // Changed: 14.10.2026 — Renamed from refreshDialer. AWM signal prefix.

        emit signalRefreshDialer();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::removeLibraryItem()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::removeLibraryItem(AL_KactusAPI::LibraryItem* toRemove)
    {
        int row = toRemove->parent()->getIndexOf(toRemove);

        QModelIndex removeIndex = createIndex(row, 0, toRemove);

        // get the model index of the parent
        QModelIndex parentIndex = parent(removeIndex);

        beginRemoveRows(parentIndex, row, row);
        toRemove->parent()->removeChild(toRemove);
        endRemoveRows();
        // Changed: 14.10.2026 — Renamed from refreshDialer. AWM signal prefix.

        emit signalRefreshDialer();
    }

    // Changed: 14.10.2026 — Renamed from onResetModel. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotResetModel()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotResetModel()
    {
        beginResetModel();

        if (!rootItem_)
        {
            rootItem_ = new AL_KactusAPI::LibraryItem(this);
        }
        else
        {
            rootItem_->clear();
        }

        // get the items to be displayed from the data source
        for (VLNV const& item : handler_->getAllVLNVs())
        {
            VLNV::IPXactType documentType = item.getType();
            if (documentType == VLNV::ABSTRACTIONDEFINITION || documentType == VLNV::BUSDEFINITION ||
                documentType == VLNV::CATALOG || documentType == VLNV::COMPONENT ||
                documentType == VLNV::DESIGN || documentType == VLNV::DESIGNCONFIGURATION ||
                documentType == VLNV::APIDEFINITION || documentType == VLNV::COMDEFINITION)
            {
                rootItem_->createChild(item, AL_KactusAPI::LibraryItem::Level::ROOT);
            }
        }

        validate(rootItem_);

        endResetModel();
        // Changed: 14.10.2026 — Renamed from refreshDialer. AWM signal prefix.

        emit signalRefreshDialer();
    }

    // Changed: 14.10.2026 — Renamed from onDocumentUpdated. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotDocumentUpdated()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotDocumentUpdated(VLNV const& vlnv)
    {
        AL_KactusAPI::LibraryItem* item = rootItem_->findHighestUnique(vlnv);
        if (item)
        {
            validate(item);

            QModelIndex itemIndex = index(item);
            emit dataChanged(itemIndex, itemIndex);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::getRoot()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryItem* ProjectLibraryTreeModel::getRoot() const
    {
        return rootItem_;
    }

    // Changed: 14.10.2026 — Renamed from onCreateBus. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotCreateBus()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotCreateBus(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::BUSDEFINITION);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createBus. AWM signal prefix.

        emit signalCreateBus(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onCreateAbsDef. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotCreateAbsDef()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotCreateAbsDef(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::BUSDEFINITION);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createAbsDef. AWM signal prefix.

        emit signalCreateAbsDef(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onCreateComDef. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotCreateComDef()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotCreateComDef(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::COMDEFINITION);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createComDef. AWM signal prefix.

        emit signalCreateComDef(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onCreateApiDef. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotCreateApiDef()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotCreateApiDef(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::APIDEFINITION);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createApiDef. AWM signal prefix.

        emit signalCreateApiDef(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onOpenDocument. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotOpenDocument()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotOpenDocument(QModelIndex const& index)
    {
        //    if (vlnv 형식이 맞다면 ) {

        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
        VLNV vlnv = item->getVLNV();

        if (vlnv.isValid())
        {
            // Changed: 14.10.2026 — Renamed from editItem. AWM signal prefix.
            emit signalEditItem(vlnv);
        }

        //    }
        //    else if (verilog 형식이람면) {
        //        .....
        //        emit openVerilog(path);
        //    }
    }

    // Changed: 14.10.2026 — Renamed from onOpenDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotOpenDesign()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotOpenDesign(QModelIndex const& index, QString const& viewName)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
        VLNV vlnv = item->getVLNV();

        if (vlnv.isValid())
        {
            // Changed: 14.10.2026 — Renamed from openDesign. AWM signal prefix.
            emit signalOpenDesign(vlnv, viewName);
        }
    }

#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)		
    // Changed: 14.10.2026 — Renamed from onOpenDesignEx. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotOpenDesign()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotOpenDesignEx(QModelIndex const& index, QString const& viewName)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
        VLNV vlnv = item->getVLNV();

        if (vlnv.isValid())
        {
            // Changed: 14.10.2026 — Renamed from openDesignEx. AWM signal prefix.
            emit signalOpenDesignEx(vlnv, viewName);
        }
    }
#endif	

    // Changed: 14.10.2026 — Renamed from onOpenMemoryDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotOpenMemoryDesign()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotOpenMemoryDesign(QModelIndex const& index, QString const& viewName)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
        if (item)
        {
            VLNV vlnv = item->getVLNV();

            if (vlnv.isValid())
            {
                // Changed: 14.10.2026 — Renamed from openMemoryDesign. AWM signal prefix.
                emit signalOpenMemoryDesign(vlnv, viewName);
            }
        }
    }

    // Changed: 14.10.2026 — Renamed from onOpenSWDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotOpenSWDesign()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotOpenSWDesign(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
        VLNV vlnv = item->getVLNV();

        if (vlnv.isValid())
        {
            // Changed: 14.10.2026 — Renamed from openSWDesign. AWM signal prefix.
            emit signalOpenSWDesign(vlnv);
        }
    }

    // Changed: 14.10.2026 — Renamed from onOpenSystemDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotOpenSystemDesign()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotOpenSystemDesign(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
        VLNV vlnv = item->getVLNV();

        if (vlnv.isValid())
        {
            // Changed: 14.10.2026 — Renamed from openSystemDesign. AWM signal prefix.
            emit signalOpenSystemDesign(vlnv);
        }
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewComponent. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotCreateNewComponent()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotCreateNewComponent(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::COMPONENT);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createComponent. AWM signal prefix.

        emit signalCreateComponent(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotCreateNewDesign()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotCreateNewDesign(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::COMPONENT);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createDesign. AWM signal prefix.

        emit signalCreateDesign(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewSWDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotCreateNewSWDesign()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotCreateNewSWDesign(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::COMPONENT);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createSWDesign. AWM signal prefix.

        emit signalCreateSWDesign(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewSystemDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::slotCreateNewSystemDesign()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotCreateNewSystemDesign(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::COMPONENT);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createSystemDesign. AWM signal prefix.

        emit signalCreateSystemDesign(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onShowErrors. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: AL_KactusAPI::HierarchyModel::slotShowErrors()
    //-----------------------------------------------------------------------------
    void ProjectLibraryTreeModel::slotShowErrors(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
        // Changed: 14.10.2026 — Renamed from showErrors. AWM signal prefix.
        emit signalShowErrors(item->getVLNV());
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryTreeModel::validate()
    //-----------------------------------------------------------------------------
    bool ProjectLibraryTreeModel::validate(AL_KactusAPI::LibraryItem* item)
    {
        bool isValid = false;
        if (item->getLevel() == AL_KactusAPI::LibraryItem::Level::VERSION)
        {
            isValid = handler_->isValid(item->getVLNV());
        }
        else
        {
            bool hasOneValidChild = false;

            int childCount = item->getNumberOfChildren();
            for (int i = 0; i < childCount; i++)
            {
                bool childIsValid = validate(item->child(i));
                hasOneValidChild |= childIsValid;
            }

            isValid = hasOneValidChild;
        }

        item->setValid(isValid);
        return isValid;
    }

} //end of 'namespace AL_AwmApi'

