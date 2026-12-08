#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: hierarchymodel.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 01.07.2011
//
// Description:
// Contains the items to display the library component hierarchy to user.
//-----------------------------------------------------------------------------

#include "hierarchymodel.h"











namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::HierarchyModel()
    //-----------------------------------------------------------------------------
    HierarchyModel::HierarchyModel(LibraryInterface* handler, QObject* parent):
    QAbstractItemModel(parent),
        rootItem_(new HierarchyItem(handler, this)),
        handler_(handler)
    {
        connect(rootItem_, SIGNAL(inputMessage(const QString&)),
            this, SIGNAL(inputMessage(const QString&)), Qt::UniqueConnection);
        // Changed: 14.10.2026 — HierarchyItem signal names stay. HierarchyModel receivers use the signal prefix.
        connect(rootItem_, &HierarchyItem::noticeMessage,
            this, &HierarchyModel::signalNoticeMessage, Qt::UniqueConnection);
        connect(rootItem_, &HierarchyItem::errorMessage,
            this, &HierarchyModel::signalErrorMessage, Qt::UniqueConnection);
    }

    // Changed: 14.10.2026 — Renamed from onResetModel. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotResetModel()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotResetModel()
    {
        beginResetModel();

        rootItem_->clear();

        QVector<VLNV> absDefs;

        // add all items to this model
        for (VLNV const& itemVlnv : handler_->getAllVLNVs())
        {
            VLNV::IPXactType documentType = itemVlnv.getType();

            //! Add supported item types only. Designs and configurations will be created by their top-components.
            if (documentType == VLNV::ABSTRACTIONDEFINITION || documentType == VLNV::BUSDEFINITION ||
                documentType == VLNV::CATALOG || documentType == VLNV::COMPONENT ||
                documentType == VLNV::APIDEFINITION || documentType == VLNV::COMDEFINITION)
            {
                rootItem_->createChild(itemVlnv);

                if (documentType == VLNV::ABSTRACTIONDEFINITION)
                {
                    absDefs.append(itemVlnv);
                }
            }
        }

        // create the abstraction definitions
        for (VLNV const& absDefVlnv : absDefs) 
        {
    	    QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> absDef = 
                handler_->getModelReadOnly(absDefVlnv).staticCast<AL_IPXACTModels::AbstractionDefinition const>();

            for (HierarchyItem* busDefItem : rootItem_->findItems(absDef->getBusType()))
            {
    		    busDefItem->createChild(absDefVlnv);
            }
        }

        // Remove the duplicates.
        rootItem_->cleanUp();

        endResetModel();
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::headerData()
    //-----------------------------------------------------------------------------
    QVariant HierarchyModel::headerData(int section, Qt::Orientation orientation, int role) const
    {
        if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
        {
            if (section == HierarchyModel::OBJECT_COLUMN)
            {
                return tr("Library items");
            }
            else if (section == HierarchyModel::INSTANCE_COLUMN)
            {
                return tr("Instances");
            }
        }

        return QVariant();
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::columnCount()
    //-----------------------------------------------------------------------------
    int HierarchyModel::columnCount(QModelIndex const&) const
    {
        return HierarchyModel::COLUMN_COUNT;
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::rowCount()
    //-----------------------------------------------------------------------------
    int HierarchyModel::rowCount(QModelIndex const& parent) const
    {
        // only one column exists
        if (parent.column() > 0)
        {
    	    return 0;
        }

        HierarchyItem* parentItem = 0;

        // if the given item is invalid then it is the root
        if (!parent.isValid())
        {
    	    parentItem = rootItem_;
        }
        else
        {
    	    parentItem = static_cast<HierarchyItem*>(parent.internalPointer());
        }

        return parentItem->getNumberOfChildren();
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::index()
    //-----------------------------------------------------------------------------
    QModelIndex HierarchyModel::index(int row, int column, QModelIndex const& parent) const
    {
        if (!hasIndex(row, column, parent))
        {
    	    return QModelIndex();
        }

        HierarchyItem* parentItem = 0;

        // if the index of the parent is invalid then it is the root
        if (!parent.isValid())
        {
    	    parentItem = rootItem_;
        }
        else
        {
    	    parentItem = static_cast<HierarchyItem*>(parent.internalPointer());
        }

        HierarchyItem* child = parentItem->child(row);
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
    // Function: HierarchyModel::index()
    //-----------------------------------------------------------------------------
    QModelIndex HierarchyModel::index(HierarchyItem* item) const
    {
        if (!item)
        {
    	    return QModelIndex();
        }

        // if this item has no parent then it is the root item
        HierarchyItem* parent = item->parent();
        if (!parent)
        {
    	    return QModelIndex();
        }

        return createIndex(item->row(), 0, item);
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::findIndexes()
    //-----------------------------------------------------------------------------
    QModelIndexList HierarchyModel::findIndexes(VLNV const& vlnv)
    {
        QModelIndexList list;

        for (HierarchyItem* item : rootItem_->findItems(vlnv))
        {
    	    list.append(index(item));
        }

        return list;
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::parent()
    //-----------------------------------------------------------------------------
    QModelIndex HierarchyModel::parent(QModelIndex const& child) const
    {
        if (!child.isValid())
        {
    	    return QModelIndex();
        }

        HierarchyItem* childItem = static_cast<HierarchyItem*>(child.internalPointer());
        HierarchyItem* parent = childItem->parent();

        // if the parent does not exist then this item is root item
        if (!parent)
        {
    	    return QModelIndex();
        }

        // If row is invalid then the grandparent does not exist and the parent is the root.
        int row = parent->row();
        if (row == -1)
        {
    	    return QModelIndex();
        }

        // create new index and return it
        return createIndex(row, 0, parent);
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::data()
    //-----------------------------------------------------------------------------
    QVariant HierarchyModel::data(QModelIndex const& index, int role) const
    {
        if (!index.isValid())
        {
    	    return QVariant();
        }

        HierarchyItem* item = static_cast<HierarchyItem*>(index.internalPointer());

        if (role == Qt::DisplayRole) 
        {
            if (index.column() == HierarchyModel::OBJECT_COLUMN)
            {
                VLNV const& vlnv = item->getVLNV();
                if (vlnv.isValid())
                {
                    return vlnv.toString();
                }
            }
            else if (index.column() == HierarchyModel::INSTANCE_COLUMN)
            {
                int count = item->instanceCount();
                if (count > 0)
                {
                    return count;
                }
            }        
        
            return QVariant();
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

            QString text = "<b>Vendor:</b> " % vlnv.getVendor() % "<br>" %
                           "<b>Library:</b> " % vlnv.getLibrary() % "<br>" %
                           "<b>Name:</b> " % vlnv.getName() % "<br>" %
                           "<b>Version:</b> " % vlnv.getVersion() % "<br>";

            QSharedPointer<AL_IPXACTModels::Document const> document = handler_->getModelReadOnly(vlnv);

            if (document != 0 && !document->getDescription().isEmpty())
            {
                text += "<br><b>Description:</b><br>" % document->getDescription();
            }

            text += QString("<br><b>File Path:</b><br>%1").arg(handler_->getPath(vlnv));
            return text;
        }
        else if (role == Qt::DecorationRole && index.column() == HierarchyModel::OBJECT_COLUMN)
        {
            if (item->type() == HierarchyItem::COMPONENT)
            {
                if (item->getImplementation() == AL_IPXACTModels::KactusAttribute::Implementation::SYSTEM)
                {
                    return QIcon(QStringLiteral(":/resources/Res/system-component.png"));
                }
                else if (item->getImplementation() == AL_IPXACTModels::KactusAttribute::SW)
                {
                    if (item->isHierarchical())
                    {
                        return QIcon(QStringLiteral(":/resources/Res/hier-sw-component.png"));
                    }
                    else
                    {
                        return QIcon(QStringLiteral(":/resources/Res/sw-component48x48.png"));
                    }
                }
                else
                {
                    if (item->isHierarchical()) 
                    {
                        return QIcon(QStringLiteral(":/resources/Res/hier-hw-component.png"));
                    }
                    else
                    {
                        return QIcon(QStringLiteral(":/resources/Res/hw-component.png"));
                    }		
                }
            }
            else if (item->type() == HierarchyItem::CATALOG)
            {
                return QIcon(QStringLiteral(":/resources/Res/catalog.png"));
            }
            else if (item->type() == HierarchyItem::COMDEFINITION)
            {
                return QIcon(QStringLiteral(":/resources/Res/new-com_definition.png"));
            }
            else if (item->type() == HierarchyItem::APIDEFINITION)
            {
                return QIcon(QStringLiteral(":/resources/Res/new-api_definition.png"));
            }
    	    else if (item->type() == HierarchyItem::HW_DESIGN)
            {
                return QIcon(QStringLiteral(":/resources/Res/hw-design.png"));
    	    }
    	    else if (item->type() == HierarchyItem::SW_DESIGN || item->type() == HierarchyItem::SYS_DESIGN)
            {
                return QIcon(QStringLiteral(":/resources/Res/sw-design48x48.png"));
    	    }
            else if (item->type() == HierarchyItem::ABSDEFINITION)
            {
                return QIcon(QStringLiteral(":/resources/Res/abs-def.png"));
            }
            else if (item->type() == HierarchyItem::BUSDEFINITION)
            {
                return QIcon(QStringLiteral(":/resources/Res/bus-def.png"));
            }
            else
            {
                return QIcon(QStringLiteral(":/resources/Res/cross.png"));
            }
        }

        return QVariant();
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::hasChildren()
    //-----------------------------------------------------------------------------
    bool HierarchyModel::hasChildren(QModelIndex const& parent) const
    {
        // only one column exists
        if (parent.column() > 0)
        {
    	    return false;
        }

        HierarchyItem* parentItem = 0;

        // if given item is invalid then it is root item
        if (!parent.isValid())
        {
    	    parentItem = rootItem_;
        }
        else
        {
    	    parentItem = static_cast<HierarchyItem*>(parent.internalPointer());
        }

        return parentItem->hasChildren();
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::flags()
    //-----------------------------------------------------------------------------
    Qt::ItemFlags HierarchyModel::flags(QModelIndex const& index) const
    {
        if (!index.isValid() || index.column() == HierarchyModel::INSTANCE_COLUMN)
        {
    	    return Qt::NoItemFlags;
        }

        return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
    }

    // Changed: 14.10.2026 — Renamed from onOpenDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotOpenDesign()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotOpenDesign(QModelIndex const& index)
    {
        if (!index.isValid())
        {
    	    return;
        }

        HierarchyItem* item = static_cast<HierarchyItem*>(index.internalPointer());
        if (!item)
        {
    	    return;
        }

        // item must always be design
        Q_ASSERT(item->type() == HierarchyItem::HW_DESIGN || item->type() == HierarchyItem::SW_DESIGN);	

        // find the containing component
        HierarchyItem* parent = item->parent();
        // if the design has no parent or the parent is the root item (which is not component)
        if (!parent || parent == rootItem_)
        {
    //    	emit signalErrorMessage(tr("Design did not have containing component and could not be opened."));
    	    return;
        }

        Q_ASSERT(parent->type() == HierarchyItem::COMPONENT);

        // find the vlnv of the component
        VLNV componentVLNV = parent->getVLNV();
        Q_ASSERT(componentVLNV.getType() == handler_->getDocumentType(componentVLNV));

        if (item->type() == HierarchyItem::HW_DESIGN)
        {
            // Changed: 14.10.2026 — Renamed from openDesign. AWM signal prefix.
            emit signalOpenDesign(componentVLNV, item->getViewName());
        }

        else if (item->type() == HierarchyItem::SW_DESIGN)
        {
            // Changed: 14.10.2026 — Renamed from openSWDesign. AWM signal prefix.
            emit signalOpenSWDesign(componentVLNV, item->getViewName());
        }

        else if (item->type() == HierarchyItem::SYS_DESIGN)
        {
            // Changed: 14.10.2026 — Renamed from openSystemDesign. AWM signal prefix.
            emit signalOpenSystemDesign(componentVLNV, item->getViewName());
        }
    }

    // Changed: 14.10.2026 — Renamed from onOpenMemoryDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotOpenMemoryDesign()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotOpenMemoryDesign(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        HierarchyItem* item = static_cast<HierarchyItem*>(index.internalPointer());
        if (!item)
        {
            return;
        }

        // item must always be design
        Q_ASSERT(item->type() == HierarchyItem::HW_DESIGN);

        // find the containing component
        HierarchyItem* parent = item->parent();
        // if the design has no parent or the parent is the root item (which is not component)
        if (!parent || parent == rootItem_)
        {
    //        emit signalErrorMessage(tr("Design did not have containing component and could not be opened."));
            return;
        }
        Q_ASSERT(parent->type() == HierarchyItem::COMPONENT);

        // find the vlnv of the component
        VLNV componentVLNV = parent->getVLNV();
        Q_ASSERT(componentVLNV.getType() == handler_->getDocumentType(componentVLNV));
        // Changed: 14.10.2026 — Renamed from openMemoryDesign. AWM signal prefix.

        emit signalOpenMemoryDesign(componentVLNV, item->getViewName());
    }

    // Changed: 14.10.2026 — Renamed from onOpenItem. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotOpenItem()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotOpenItem(QModelIndex const& index)
    {
        if (!index.isValid())
        {
    	    return;
        }

        HierarchyItem* item = static_cast<HierarchyItem*>(index.internalPointer());

        VLNV vlnv = item->getVLNV();
        if (vlnv.isValid())
        {
    	    // Changed: 14.10.2026 — Renamed from editItem. AWM signal prefix.
    	    emit signalEditItem(vlnv);
        }
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewComponent. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotCreateNewComponent()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotCreateNewComponent(QModelIndex const& index)
    {
        if (!index.isValid())
        {
    	    return;
        }

        HierarchyItem* item = static_cast<HierarchyItem*>(index.internalPointer());

        VLNV componentVLNV = item->getVLNV();
        componentVLNV.setType(VLNV::COMPONENT);
        // Changed: 14.10.2026 — Renamed from createComponent. AWM signal prefix.
    
        emit signalCreateComponent(componentVLNV);
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotCreateNewDesign()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotCreateNewDesign(QModelIndex const& index)
    {
        if (!index.isValid())
        {
    	    return;
        }

        HierarchyItem* item = static_cast<HierarchyItem*>(index.internalPointer());

        VLNV designVLNV = item->getVLNV();
        designVLNV.setType(VLNV::COMPONENT);
        // Changed: 14.10.2026 — Renamed from createDesign. AWM signal prefix.

        emit signalCreateDesign(designVLNV);
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewSWDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotCreateNewSWDesign()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotCreateNewSWDesign(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        HierarchyItem* item = static_cast<HierarchyItem*>(index.internalPointer());

        VLNV swDesignVLNV = item->getVLNV();
        swDesignVLNV.setType(VLNV::COMPONENT);
        // Changed: 14.10.2026 — Renamed from createSWDesign. AWM signal prefix.

        emit signalCreateSWDesign(swDesignVLNV);
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewSystemDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotCreateNewSystemDesign()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotCreateNewSystemDesign(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        HierarchyItem* item = static_cast<HierarchyItem*>(index.internalPointer());

        VLNV systemDesignVLNV = item->getVLNV();
        systemDesignVLNV.setType(VLNV::COMPONENT);
        // Changed: 14.10.2026 — Renamed from createSystemDesign. AWM signal prefix.

        emit signalCreateSystemDesign(systemDesignVLNV);
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewBus. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotCreateNewBus()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotCreateNewBus(QModelIndex const& index)
    {
        if (!index.isValid())
        {
    	    return;
        }

        HierarchyItem* item = static_cast<HierarchyItem*>(index.internalPointer());

        VLNV busVLNV = item->getVLNV();
        busVLNV.setType(VLNV::BUSDEFINITION);
        // Changed: 14.10.2026 — Renamed from createBus. AWM signal prefix.

        emit signalCreateBus(busVLNV);
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewAbsDef. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotCreateNewAbsDef()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotCreateNewAbsDef(QModelIndex const& index)
    {
        if (!index.isValid())
        {
    	    return;
        }

        HierarchyItem* item = static_cast<HierarchyItem*>(index.internalPointer());

        VLNV abstractionVNLV = item->getVLNV();
        abstractionVNLV.setType(VLNV::BUSDEFINITION);
        // Changed: 14.10.2026 — Renamed from createAbsDef. AWM signal prefix.

        emit signalCreateAbsDef(abstractionVNLV);
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewComDef. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotCreateNewComDef()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotCreateNewComDef(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        HierarchyItem* item = static_cast<HierarchyItem*>(index.internalPointer());

        VLNV comVLNV = item->getVLNV();
        comVLNV.setType(VLNV::COMDEFINITION);
        // Changed: 14.10.2026 — Renamed from createComDef. AWM signal prefix.

        emit signalCreateComDef(comVLNV);
    }

    // Changed: 14.10.2026 — Renamed from onCreateNewApiDef. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotCreateNewApiDef()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotCreateNewApiDef(QModelIndex const& index) 
    {
        if (!index.isValid())
        {
            return;
        }

        HierarchyItem* item = static_cast<HierarchyItem*>(index.internalPointer());

        VLNV apiVLNV = item->getVLNV();
        apiVLNV.setType(VLNV::APIDEFINITION);
        // Changed: 14.10.2026 — Renamed from createApiDef. AWM signal prefix.

        emit signalCreateApiDef(apiVLNV);
    }

    // Changed: 14.10.2026 — Renamed from onExportItem. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotExportItem()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotExportItem(QModelIndex const& index)
    {
        if (!index.isValid())
        {
    	    return;
        }

        HierarchyItem* item = static_cast<HierarchyItem*>(index.internalPointer());
        // Changed: 14.10.2026 — Renamed from exportItem. AWM signal prefix.

        emit signalExportItem(item->getVLNV());
    }

    // Changed: 14.10.2026 — Renamed from onDeleteItem. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: LibraryTreeModel::slotDeleteItem()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotDeleteItem(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        HierarchyItem* item = static_cast<HierarchyItem*>(index.internalPointer());
   
        QList<VLNV> removedVLNVs;
        removedVLNVs.append(item->getVLNV());
        // Changed: 14.10.2026 — Renamed from removeVLNV. AWM signal prefix.
    
        emit signalRemoveVLNV(removedVLNVs);
    }

    // Changed: 14.10.2026 — Renamed from onRemoveVLNV. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotRemoveVLNV()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotRemoveVLNV(VLNV const& vlnv)
    {
        if (!vlnv.isValid())
        {
    	    return;
        }

        beginResetModel();
        rootItem_->removeItems(vlnv);
        endResetModel();
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::referenceCount()
    //-----------------------------------------------------------------------------
    int HierarchyModel::referenceCount(VLNV const& vlnv) const
    {
        return rootItem_->referenceCount(vlnv);
    }

    // Changed: 14.10.2026 — Renamed from onDocumentUpdated. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotDocumentUpdated()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotDocumentUpdated(VLNV const& vlnv)
    {
        bool isValid = handler_->isValid(vlnv);
        for (HierarchyItem* updatedItem : rootItem_->findItems(vlnv))
        {
            updatedItem->setValidity(isValid);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::getOwners()
    //-----------------------------------------------------------------------------
    int HierarchyModel::getOwners(QList<VLNV>& list, VLNV const& vlnvToSearch) const
    {
        rootItem_->getOwners(list, vlnvToSearch);
        return list.size();
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::getChildren()
    //-----------------------------------------------------------------------------
    void HierarchyModel::getChildren(QList<VLNV>& childList, VLNV const& owner)
    {
        rootItem_->getChildren(childList, owner);
    }

    // Changed: 14.10.2026 — Renamed from onShowErrors. AWM slot prefix.
    //-----------------------------------------------------------------------------
    // Function: HierarchyModel::slotShowErrors()
    //-----------------------------------------------------------------------------
    void HierarchyModel::slotShowErrors(QModelIndex const& index)
    {
        if (!index.isValid())
        {
            return;
        }

        HierarchyItem* item = static_cast<HierarchyItem*>(index.internalPointer());
        VLNV vlnv = item->getVLNV();
        // Changed: 14.10.2026 — Renamed from showErrors. AWM signal prefix.

        emit signalShowErrors(vlnv);
    }

} // end of 'namespace AL_KactusAPI'