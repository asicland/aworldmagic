#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: librarytreemodel.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 20.12.2010
//
// Description:
// The model that contains the LibraryItems to display library hierarchically.
//-----------------------------------------------------------------------------

#include "LibraryTreeModel.h"
#include "LibraryItem.h"
#include "LibraryInterface.h"















namespace AL_KactusAPI
{
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::LibraryTreeModel()
    //-----------------------------------------------------------------------------
    LibraryTreeModel::LibraryTreeModel(LibraryInterface* handler, QObject* parent) :
        QAbstractItemModel(parent),
        rootItem_(),
        handler_(handler)
    {
        // Changed: 14.10.2026 — Renamed from onResetModel. AWM slot prefix.
        slotResetModel();
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::~LibraryTreeModel()
    //-----------------------------------------------------------------------------
    LibraryTreeModel::~LibraryTreeModel()
    {
        delete rootItem_;
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::headerData()
    //-----------------------------------------------------------------------------
    QVariant LibraryTreeModel::headerData(int section, Qt::Orientation orientation, int role) const
    {
        if (section == 0 && orientation == Qt::Horizontal && role == Qt::DisplayRole)
        {
            return tr("Library items");
        }

        return QVariant();
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::columnCount()
    //-----------------------------------------------------------------------------
    int LibraryTreeModel::columnCount(QModelIndex const&) const
    {
        return 1;
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::rowCount()
    //-----------------------------------------------------------------------------
    int LibraryTreeModel::rowCount(QModelIndex const& parent) const
    {
        // only one column exists
        if (parent.column() > 0)
        {
            return 0;
        }

        LibraryItem* parentItem = 0;

        // if the given item is invalid, it is interpreted as root item
        if (!parent.isValid())
        {
            parentItem = rootItem_;
        }
        else
        {
            parentItem = static_cast<LibraryItem*>(parent.internalPointer());
        }

        // return how many children the parent has
        return parentItem->getNumberOfChildren();
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::index()
    //-----------------------------------------------------------------------------
    QModelIndex LibraryTreeModel::index(int row, int column, QModelIndex const& parent) const
    {
        if (!hasIndex(row, column, parent))
        {
            return QModelIndex();
        }

        LibraryItem* parentItem = 0;

        // if the index of the parent is invalid then it is the root item
        if (!parent.isValid())
        {
            parentItem = rootItem_;
        }
        else
        {
            parentItem = static_cast<LibraryItem*>(parent.internalPointer());
        }

        if (!parentItem)
        {
            return QModelIndex();
        }

        // find the child item of the parent
        LibraryItem* child = parentItem->child(row);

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
    // Function: LibraryTreeModel::index()
    //-----------------------------------------------------------------------------
    QModelIndex LibraryTreeModel::index(LibraryItem* item)
    {
        // if pointer is null
        if (!item)
        {
            return QModelIndex();
        }

        // if this item has no parent then it is the root item
        LibraryItem* parent = item->parent();
        if (!parent)
        {
            return QModelIndex();
        }

        // create the index for the child
        return createIndex(item->row(), 0, item);
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::parent()
    //-----------------------------------------------------------------------------
    QModelIndex LibraryTreeModel::parent(QModelIndex const& child) const
    {
        if (!child.isValid())
        {
            return QModelIndex();
        }

        LibraryItem* childItem = static_cast<LibraryItem*>(child.internalPointer());
        LibraryItem* parent = childItem->parent();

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
    // Function: LibraryTreeModel::data()
    //-----------------------------------------------------------------------------
    QVariant LibraryTreeModel::data(QModelIndex const& index, int role) const
    {
        if (!index.isValid())
        {
            return QVariant();
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());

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
                            return QIcon(":/icon/Resource/kactus2/system-component.png");
                        }
                        else if (component->getImplementation() == AL_IPXACTModels::KactusAttribute::SW)
                        {
                            if (component->isHierarchical())
                            {
                                return QIcon(":/icon/Resource/kactus2/hier-sw-component.png");
                            }
                            else
                            {
                                return QIcon(":/icon/Resource/kactus2/sw-component48x48.png");
                            }
                        }
                        else
                        {
                            if (component->isHierarchical())
                            {
                                return QIcon(":/icon/Resource/kactus2/hier-hw-component.png");
                            }
                            else
                            {
                                return QIcon(":/icon/Resource/kactus2/hw-component.png");
                            }
                        }
                    }

                    return QIcon(":/icon/Resource/kactus2/hw-component.png");
                }

                else if (documentType == VLNV::ABSTRACTIONDEFINITION)
                {
                    return QIcon(":/icon/Resource/kactus2/abs-def.png");
                }

                else if (documentType == VLNV::BUSDEFINITION)
                {
                    return QIcon(":/icon/Resource/kactus2/bus-def.png");
                }

                else if (documentType == VLNV::CATALOG)
                {
                    return QIcon(":/icon/Resource/kactus2/catalog.png");
                }

                else if (documentType == VLNV::COMDEFINITION)
                {
                    return QIcon(":/icon/Resource/kactus2/new-com_definition.png");
                }

                else if (documentType == VLNV::APIDEFINITION)
                {
                    return QIcon(":/icon/Resource/kactus2/new-api_definition.png");
                }

                else if (documentType == VLNV::DESIGN)
                {
                    // Determine the design type.
                    QSharedPointer<const AL_IPXACTModels::Design> design = handler_->getModelReadOnly<AL_IPXACTModels::Design>(vlnv);
                    if (design && (design->getImplementation() == AL_IPXACTModels::KactusAttribute::SW ||
                        design->getImplementation() == AL_IPXACTModels::KactusAttribute::Implementation::SYSTEM))
                    {
                        return QIcon(":/icon/Resource/kactus2/sw-design48x48.png");
                    }
                    else
                    {
                        return QIcon(":/icon/Resource/kactus2/hw-design.png");
                    }
                }

                else if (documentType == VLNV::DESIGNCONFIGURATION)
                {
                    return QIcon(":/icon/Resource/kactus2/configuration.png");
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
    // Function: LibraryTreeModel::flags()
    //-----------------------------------------------------------------------------
    Qt::ItemFlags LibraryTreeModel::flags(QModelIndex const& index) const
    {
        if (!index.isValid())
        {
            return Qt::ItemIsEnabled;
        }

        return (Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::hasChildren()
    //-----------------------------------------------------------------------------
    bool LibraryTreeModel::hasChildren(QModelIndex const& parent) const
    {
        // only one column exists
        if (parent.column() > 0)
        {
            return false;
        }

        LibraryItem* parentItem = 0;

        // if the given item is invalid, it is interpreted as root item
        if (!parent.isValid())
        {
            parentItem = rootItem_;
        }
        else
        {
            parentItem = static_cast<LibraryItem*>(parent.internalPointer());
        }

        // return how many children the parent has
        return parentItem->hasChildren();
    }

    // Changed: 14.10.2026 — Renamed from onExportItem. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotExportItem()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotExportItem(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());
        // Changed: 14.10.2026 — Renamed from exportItems. AWM signal prefix.

        emit signalExportItems(item->getVLNVs().toList());
    }

    // Changed: 14.10.2026 — Renamed from onDeleteItem. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotDeleteItem()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotDeleteItem(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* child = static_cast<LibraryItem*>(index.internalPointer());
        LibraryItem* toRemove = child->findHighestUnique();

        // Changed: 14.10.2026 — Renamed from removeVLNV. AWM signal prefix.
        // inform the library handler that these VLNVs should be removed
        emit signalRemoveVLNV(toRemove->getVLNVs().toList());
    }

    // Changed: 14.10.2026 — Renamed from onRemoveVLNV. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotRemoveVLNV()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotRemoveVLNV(VLNV const& vlnv)
    {
        if (!vlnv.isValid())
        {
            return;
        }

        LibraryItem* toRemove = rootItem_->findHighestUnique(vlnv);

        // Remove the item and it's sub-items.
        if (toRemove)
        {
            removeLibraryItem(toRemove);
        }
    }

    // Changed: 14.10.2026 — Renamed from onAddVLNV. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotAddVLNV()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotAddVLNV(VLNV const& vlnv)
    {
        if (!vlnv.isValid())
        {
            return;
        }

        LibraryItem* parentItem = rootItem_->findHighestUnique(vlnv);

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
        rootItem_->createChild(vlnv, static_cast<LibraryItem::Level>(0));
        endInsertRows();
        // Changed: 14.10.2026 — Renamed from refreshDialer. AWM signal prefix.

        emit signalRefreshDialer();
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::removeLibraryItem()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::removeLibraryItem(LibraryItem* toRemove)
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

#if DOCKWIDGETHANDLER_20231228 == 0
    // Changed: 14.10.2026 — Renamed from onResetModel. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotResetModel()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotResetModel()
    {
#if OPEN_DESIGN_TEST == 0
        beginResetModel();

        if (!rootItem_)
        {
            rootItem_ = new LibraryItem(this);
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
                rootItem_->createChild(item, LibraryItem::Level::ROOT);
            }
        }

        validate(rootItem_);

        endResetModel();
        // Changed: 14.10.2026 — Renamed from refreshDialer. AWM signal prefix.

        emit signalRefreshDialer();
#else

        beginResetModel();

        if (!rootItem_)
        {
            rootItem_ = new LibraryItem(this);
        }
        else
        {
            rootItem_->clear();
        }

        VLNV item2;

        // get the items to be displayed from the data source
        for (VLNV const& item : handler_->getAllVLNVs())
        {
            VLNV::IPXactType documentType = item.getType();
            if (documentType == VLNV::ABSTRACTIONDEFINITION || documentType == VLNV::BUSDEFINITION ||
                documentType == VLNV::CATALOG || documentType == VLNV::COMPONENT ||
                documentType == VLNV::DESIGN || documentType == VLNV::DESIGNCONFIGURATION ||
                documentType == VLNV::APIDEFINITION || documentType == VLNV::COMDEFINITION)
            {
                rootItem_->createChild(item, LibraryItem::Level::ROOT);

                if (item.getVendor() == "asicland" && item.getName() == "example_chip_for_zigbee")
                {
                    item2 = item;
                }

            }
        }

        validate(rootItem_);


        //. slotOpenDesign 테스트
        LibraryItem* library_Item = rootItem_->findItem(item2);

        QModelIndex itemIndex = index(library_Item);
        // Changed: 14.10.2026 — Renamed from onOpenDesign. AWM slot prefix.
        slotOpenDesign(itemIndex, "hierarchical");


        endResetModel();
        // Changed: 14.10.2026 — Renamed from refreshDialer. AWM signal prefix.

        emit signalRefreshDialer();
#endif
    }

#else
    // Changed: 14.10.2026 — Renamed from onResetModel. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotResetModel()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotResetModel()
    {
        beginResetModel();

        if (!rootItem_)
        {
            rootItem_ = new LibraryItem(this);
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
                rootItem_->createChild(item, LibraryItem::Level::ROOT);
            }
        }

        validate(rootItem_);

        endResetModel();
        // Changed: 14.10.2026 — Renamed from refreshDialer. AWM signal prefix.

        emit signalRefreshDialer();
    }
#endif

    // Changed: 14.10.2026 — Renamed from onDocumentUpdated. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotDocumentUpdated()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotDocumentUpdated(VLNV const& vlnv)
    {
        LibraryItem* item = rootItem_->findHighestUnique(vlnv);
        if (item)
        {
            validate(item);

            QModelIndex itemIndex = index(item);
            emit dataChanged(itemIndex, itemIndex);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::getRoot()
    //-----------------------------------------------------------------------------
    LibraryItem* LibraryTreeModel::getRoot() const
    {
        return rootItem_;
    }

    // Changed: 14.10.2026 — Renamed from onCreateBus. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotCreateBus()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotCreateBus(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::BUSDEFINITION);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createBus. AWM signal prefix.

        emit signalCreateBus(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onCreateAbsDef. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotCreateAbsDef()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotCreateAbsDef(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::BUSDEFINITION);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createAbsDef. AWM signal prefix.

        emit signalCreateAbsDef(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onCreateComDef. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotCreateComDef()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotCreateComDef(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::COMDEFINITION);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createComDef. AWM signal prefix.

        emit signalCreateComDef(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onCreateApiDef. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotCreateApiDef()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotCreateApiDef(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::APIDEFINITION);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createApiDef. AWM signal prefix.

        emit signalCreateApiDef(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onOpenDocument. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotOpenDocument()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotOpenDocument(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());
        VLNV vlnv = item->getVLNV();

        if (vlnv.isValid())
        {
            // Changed: 14.10.2026 — Renamed from editItem. AWM signal prefix.
            emit signalEditItem(vlnv);
        }
    }

    // Changed: 14.10.2026 — Renamed from onOpenDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotOpenDesign()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotOpenDesign(QModelIndex const& index, QString const& viewName)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());
        VLNV vlnv = item->getVLNV();

        if (vlnv.isValid())
        {
            // Changed: 14.10.2026 — Renamed from openDesign. AWM signal prefix.
            emit signalOpenDesign(vlnv, viewName);
        }
    }

    // Changed: 14.10.2026 — Renamed from onOpenMemoryDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: librarytreemodel::slotOpenMemoryDesign()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotOpenMemoryDesign(QModelIndex const& index, QString const& viewName)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());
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
    // Function: LibraryTreeModel::slotOpenSWDesign()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotOpenSWDesign(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());
        VLNV vlnv = item->getVLNV();

        if (vlnv.isValid())
        {
            // Changed: 14.10.2026 — Renamed from openSWDesign. AWM signal prefix.
            emit signalOpenSWDesign(vlnv);
        }
    }

    // Changed: 14.10.2026 — Renamed from onOpenSystemDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotOpenSystemDesign()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotOpenSystemDesign(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());
        VLNV vlnv = item->getVLNV();

        if (vlnv.isValid())
        {
            // Changed: 14.10.2026 — Renamed from openSystemDesign. AWM signal prefix.
            emit signalOpenSystemDesign(vlnv);
        }
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewComponent. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotCreateNewComponent()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotCreateNewComponent(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::COMPONENT);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createComponent. AWM signal prefix.

        emit signalCreateComponent(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotCreateNewDesign()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotCreateNewDesign(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::COMPONENT);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createDesign. AWM signal prefix.

        emit signalCreateDesign(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewSWDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotCreateNewSWDesign()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotCreateNewSWDesign(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::COMPONENT);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createSWDesign. AWM signal prefix.

        emit signalCreateSWDesign(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewSystemDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotCreateNewSystemDesign()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotCreateNewSystemDesign(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());

        VLNV vlnv;
        vlnv.setType(VLNV::COMPONENT);
        item->setVlnv(vlnv);
        // Changed: 14.10.2026 — Renamed from createSystemDesign. AWM signal prefix.

        emit signalCreateSystemDesign(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onShowErrors. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotShowErrors()
    //-----------------------------------------------------------------------------
    void LibraryTreeModel::slotShowErrors(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());
        // Changed: 14.10.2026 — Renamed from showErrors. AWM signal prefix.
        emit signalShowErrors(item->getVLNV());
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::validate()
    //-----------------------------------------------------------------------------
    bool LibraryTreeModel::validate(LibraryItem* item)
    {
        bool isValid = false;
        if (item->getLevel() == LibraryItem::Level::VERSION)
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

}; // end of 'namespace AL_KactusAPI'