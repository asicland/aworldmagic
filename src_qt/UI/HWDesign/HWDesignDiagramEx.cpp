//-----------------------------------------------------------------------------
// File: HWDesignDiagramEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author:
// Date:
//
// Description:
// HWDesignDiagramEx is a graphical view to a design.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>
#include <AL_Comm/Validation/Design/Create.h>

#include <UI/HWDesign/HWDesignDiagramEx.h>

#include <IPXACTModels/AbstractionDefinition/AbstractionDefinition.h>
#include <IPXACTModels/AbstractionDefinition/PortAbstraction.h>

#include <IPXACTModels/BusDefinition/BusDefinition.h>

#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Component/ComponentReader.h>
#include <IPXACTModels/Component/Model.h>

#include <IPXACTModels/common/DirectionTypes.h>
#include <IPXACTModels/common/PartSelect.h>

#include <IPXACTModels/Design/Design.h>
#include <IPXACTModels/Design/ActiveInterface.h>
#include <IPXACTModels/Design/Interconnection.h>
#include <IPXACTModels/Design/PortReference.h>

#include <IPXACTModels/designConfiguration/DesignConfiguration.h>

#include <IPXACTModels/kactusExtensions/ConnectionRoute.h>
#include <IPXACTModels/kactusExtensions/InterfaceGraphicsData.h>
#include <IPXACTModels/kactusExtensions/Kactus2Group.h>
#include <IPXACTModels/kactusExtensions/Kactus2Placeholder.h>

#include <KactusAPI/ComponentParameterFinder.h>
#include <KactusAPI/DocumentFileAccess.h>
#include <KactusAPI/LibraryInterface.h>
#include <KactusAPI/MultipleParameterFinder.h>

#include <UI/Common/DesignDiagramResolverEx.h>
#include <UI/Common/DesignWidgetEx.h>
#include <UI/Common/diagramgrid.h>
#include <UI/Common/DiagramUtil.h>
#include <UI/Common/GenericEditProvider.h>

#include <UI/Common/Association/Association.h>

#include <UI/Common/ComponentItemAutoConnector/AutoConnectorItem.h>
#include <UI/Common/ComponentItemAutoConnector/BusInterfaceItemMatcher.h>
#include <UI/Common/ComponentItemAutoConnector/BusInterfaceListFiller.h>
#include <UI/Common/ComponentItemAutoConnector/BusInterfaceTableAutoConnector.h>
#include <UI/Common/ComponentItemAutoConnector/ComponentItemAutoConnector.h>
#include <UI/Common/ComponentItemAutoConnector/HierarchicalBusInterfaceItemMatcher.h>
#include <UI/Common/ComponentItemAutoConnector/HierarchicalBusInterfaceTableAutoConnector.h>
#include <UI/Common/ComponentItemAutoConnector/HierarchicalPortItemMatcher.h>
#include <UI/Common/ComponentItemAutoConnector/HierarchicalPortTableAutoConnector.h>
#include <UI/Common/ComponentItemAutoConnector/PortItemMatcher.h>
#include <UI/Common/ComponentItemAutoConnector/PortListFiller.h>
#include <UI/Common/ComponentItemAutoConnector/PortTableAutoConnector.h>

#include <UI/Common/graphicsItems/CommonGraphicsUndoCommandsEx.h>
#include <UI/Common/graphicsItems/ConnectionUndoCommandsEx.h>

#include <UI/Common/StickyNote/StickyNote.h>

#include <UI/Dialogs/AddComponentToLibrary/MetroAddComponentToLibraryDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>

#include <UI/HWDesign/ActiveBusInterfaceItemEx.h>
#include <UI/HWDesign/ActivePortItemEx.h>
#include <UI/HWDesign/AdHocConnectionItemEx.h>
#include <UI/HWDesign/AdHocItemEx.h>
#include <UI/HWDesign/BusInterfaceDialog.h>
#include <UI/HWDesign/HierarchicalBusInterfaceItemEx.h>
#include <UI/HWDesign/HierarchicalPortItemEx.h>
#include <UI/HWDesign/HWAddCommandsEx.h>
#include <UI/HWDesign/HWChangeCommandsEx.h>
#include <UI/HWDesign/HWComponentItemEx.h>
#include <UI/HWDesign/HWConnectionEx.h>
#include <UI/HWDesign/HWDesignWidgetEx.h>
#include <UI/HWDesign/HWMoveCommandsEx.h>
#include <UI/HWDesign/OffPageConnectorItemEx.h>
#include <UI/HWDesign/PortmapDialog.h>
#include <UI/HWDesign/SelectItemTypeDialog.h>
#include <UI/HWDesign/TopIoItemEx.h>

#include <UI/HWDesign/undoCommands/AdHocConnectionAddCommandEx.h>
#include <UI/HWDesign/undoCommands/AdHocVisibilityChangeCommandEx.h>
#include <UI/HWDesign/undoCommands/ComponentDeleteCommandEx.h>
#include <UI/HWDesign/undoCommands/ComponentInstancePasteCommandEx.h>
#include <UI/HWDesign/undoCommands/HWComponentAddCommandEx.h>
#include <UI/HWDesign/undoCommands/PortPasteCommandEx.h>
#include <UI/HWDesign/undoCommands/ReplaceComponentCommandEx.h>
//#include <UI/HWDesign/undoCommands/TopAdHocVisibilityChangeCommand.h>

#include <QPair>
#include <QGraphicsSceneMouseEvent>
#include <QMimeData>
#include <QString>
#include <QMessageBox>
#include <QCoreApplication>
#include <QListIterator>
#include <QApplication>
#include <QMenu>
#include <QClipboard>



Q_DECLARE_METATYPE(AL_UI::HWDesignDiagramEx::BusInterfaceCollectionCopyData)
Q_DECLARE_METATYPE(AL_UI::HWDesignDiagramEx::ComponentCollectionCopyData)
Q_DECLARE_METATYPE(AL_UI::HWDesignDiagramEx::TopIoLayoutCopyData)
//Q_DECLARE_METATYPE(AL_UI::HWDesignDiagramEx::TopIoLayoutCopyData)
Q_DECLARE_METATYPE(AL_UI::HWDesignDiagramEx::SceneSelectionSnapshotCopyData)



namespace AL_UI
{
    namespace
    {
        namespace Local
        {
            //-----
            // Function: VlnvFromDragMime()
            // Date: 17.12.2026
            // Prefers the in-process image VLNV. Falls back to application/x-vlnv
            // (vendor|library|name|version|type) when another top-level window
            // no longer carries the custom QVariant. '|' is used because type
            // strings such as ipxact:abstractionDefinition contain ':'.
            //-----
            VLNV VlnvFromDragMime(QMimeData const* mime)
            {
                if (mime == nullptr)
                {
                    return VLNV();
                }

                if (mime->hasImage())
                {
                    QVariant const image = mime->imageData();
                    if (image.canConvert<VLNV>())
                    {
                        VLNV const fromImage = image.value<VLNV>();
                        if (fromImage.isValid())
                        {
                            return fromImage;
                        }
                    }
                }

                if (!mime->hasFormat(QStringLiteral("application/x-vlnv")))
                {
                    return VLNV();
                }

                QStringList const parts = QString::fromUtf8(mime->data(QStringLiteral("application/x-vlnv"))).split(QLatin1Char('|'));
                if (parts.size() != 5)
                {
                    return VLNV();
                }

                return VLNV(parts.at(4), parts.at(0), parts.at(1), parts.at(2), parts.at(3));
            }
        }

        static QString const AWM_SCHEMATIC = QStringLiteral("awm:schematic");
        static QString const AWM_ITEM_POS  = QStringLiteral("awm:itemPos");
        static QString const AWM_ITEM_SIZE = QStringLiteral("awm:itemSize");
        static QString const AWM_ITEM_META = QStringLiteral("awm:itemMeta");

        static QString const ATTR_NAME     = QStringLiteral("name");
        static QString const ATTR_ROLE     = QStringLiteral("role");
        static QString const ATTR_X        = QStringLiteral("x");
        static QString const ATTR_Y        = QStringLiteral("y");
        static QString const ATTR_WIDTH    = QStringLiteral("width");
        static QString const ATTR_HEIGHT   = QStringLiteral("height");
        static QString const ATTR_INSTANCE = QStringLiteral("instanceName");

        static QString const ROLE_COMPONENT = QStringLiteral("component");

        static QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> findPlaceholderByType(
            QSharedPointer<AL_IPXACTModels::Kactus2Group> group,
            QString const& typeName)
        {
            if (group.isNull())
            {
                return QSharedPointer<AL_IPXACTModels::Kactus2Placeholder>();
            }

            foreach (QSharedPointer<AL_IPXACTModels::VendorExtension> extension, group->getByType(typeName))
            {
                QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> placeholder = extension.dynamicCast<AL_IPXACTModels::Kactus2Placeholder>();
                if (!placeholder.isNull())
                {
                    return placeholder;
                }
            }

            return QSharedPointer<AL_IPXACTModels::Kactus2Placeholder>();
        }

        static void upsertItemPos(QSharedPointer<AL_IPXACTModels::Kactus2Group> schematic, QPointF const& itemPos)
        {
            if (schematic.isNull())
            {
                return;
            }

            QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> itemPosExtension =
                findPlaceholderByType(schematic, AWM_ITEM_POS);

            if (itemPosExtension.isNull())
            {
                itemPosExtension = QSharedPointer<AL_IPXACTModels::Kactus2Placeholder>(new AL_IPXACTModels::Kactus2Placeholder(AWM_ITEM_POS));
                schematic->addToGroup(itemPosExtension);
            }

            itemPosExtension->setAttribute(ATTR_X, QString::number(itemPos.x()));
            itemPosExtension->setAttribute(ATTR_Y, QString::number(itemPos.y()));
        }

        static void upsertItemSize(QSharedPointer<AL_IPXACTModels::Kactus2Group> schematic, QSizeF const& itemSize)
        {
            if (schematic.isNull())
            {
                return;
            }

            QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> itemSizeExtension =
                findPlaceholderByType(schematic, AWM_ITEM_SIZE);

            if (itemSizeExtension.isNull())
            {
                itemSizeExtension = QSharedPointer<AL_IPXACTModels::Kactus2Placeholder>(new AL_IPXACTModels::Kactus2Placeholder(AWM_ITEM_SIZE));
                schematic->addToGroup(itemSizeExtension);
            }

            itemSizeExtension->setAttribute(ATTR_WIDTH, QString::number(itemSize.width()));
            itemSizeExtension->setAttribute(ATTR_HEIGHT, QString::number(itemSize.height()));
        }

        static void upsertComponentMeta(QSharedPointer<AL_IPXACTModels::Kactus2Group> schematic, QString const& instanceName)
        {
            if (schematic.isNull())
            {
                return;
            }

            QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> itemMeta =
                findPlaceholderByType(schematic, AWM_ITEM_META);

            if (itemMeta.isNull())
            {
                itemMeta = QSharedPointer<AL_IPXACTModels::Kactus2Placeholder>(new AL_IPXACTModels::Kactus2Placeholder(AWM_ITEM_META));
                schematic->addToGroup(itemMeta);
            }

            itemMeta->setAttribute(ATTR_ROLE, ROLE_COMPONENT);
            itemMeta->setAttribute(ATTR_NAME, instanceName);
            itemMeta->setAttribute(ATTR_INSTANCE, instanceName);
        }

        static QSharedPointer<AL_IPXACTModels::Kactus2Group> findComponentSchematicExtension(
            QSharedPointer<AL_IPXACTModels::ComponentInstance> instance,
            QString const& instanceName)
        {
            if (instance.isNull())
            {
                return QSharedPointer<AL_IPXACTModels::Kactus2Group>();
            }

            foreach (QSharedPointer<AL_IPXACTModels::VendorExtension> extension, *instance->getVendorExtensions())
            {
                if (extension->type() == AWM_SCHEMATIC)
                {
                    QSharedPointer<AL_IPXACTModels::Kactus2Group> group = extension.dynamicCast<AL_IPXACTModels::Kactus2Group>();
                    if (group.isNull())
                    {
                        continue;
                    }

                    QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> itemMeta =
                        findPlaceholderByType(group, AWM_ITEM_META);

                    if (!itemMeta.isNull() &&
                        itemMeta->getAttributeValue(ATTR_ROLE) == ROLE_COMPONENT &&
                        itemMeta->getAttributeValue(ATTR_INSTANCE) == instanceName)
                    {
                        return group;
                    }
                }
            }

            return QSharedPointer<AL_IPXACTModels::Kactus2Group>();
        }

        static void upsertComponentSchematic(
            QSharedPointer<AL_IPXACTModels::ComponentInstance> instance,
            QString const& instanceName,
            QPointF const& itemPos,
            QSizeF const& itemSize)
        {
            if (instance.isNull())
            {
                return;
            }

            QSharedPointer<AL_IPXACTModels::Kactus2Group> schematic =
                findComponentSchematicExtension(instance, instanceName);

            if (schematic.isNull())
            {
                schematic = QSharedPointer<AL_IPXACTModels::Kactus2Group>(new AL_IPXACTModels::Kactus2Group(AWM_SCHEMATIC));
                instance->getVendorExtensions()->append(schematic);
            }

            upsertComponentMeta(schematic, instanceName);
            upsertItemPos(schematic, itemPos);
            upsertItemSize(schematic, itemSize);
        }

        QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> findAdHocPortPositionExtension(
            QSharedPointer<AL_IPXACTModels::Design> design,
            QString const& portName)
        {
            if (!design)
            {
                return QSharedPointer<AL_IPXACTModels::Kactus2Placeholder>();
            }

            QSharedPointer<AL_IPXACTModels::VendorExtension> positionsExtension = design->getAdHocPortPositions();
            if (positionsExtension.isNull())
            {
                return QSharedPointer<AL_IPXACTModels::Kactus2Placeholder>();
            }

            QSharedPointer<AL_IPXACTModels::Kactus2Group> positionsGroup = positionsExtension.dynamicCast<AL_IPXACTModels::Kactus2Group>();
            if (positionsGroup.isNull())
            {
                return QSharedPointer<AL_IPXACTModels::Kactus2Placeholder>();
            }

            foreach (QSharedPointer<AL_IPXACTModels::VendorExtension> extension,
                     positionsGroup->getByType(QStringLiteral("kactus2:adHocVisible")))
            {
                QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> placeholder =
                    extension.dynamicCast<AL_IPXACTModels::Kactus2Placeholder>();

                if (!placeholder.isNull() &&
                    placeholder->getAttributeValue(QStringLiteral("portName")) == portName)
                {
                    return placeholder;
                }
            }

            return QSharedPointer<AL_IPXACTModels::Kactus2Placeholder>();
        }
    }

    //NOTE:여기서 스케메틱 도구 실행시 로그 기록
    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::HWDesignDiagramEx()
    //-----------------------------------------------------------------------------
    HWDesignDiagramEx::HWDesignDiagramEx(AL_KactusAPI::LibraryInterface *designInterface,
                                         AL_KactusAPI::LibraryInterface *libraryInterface,
                                         QSharedPointer<IEditProvider> editProvider,
                                         QSharedPointer<AL_KactusAPI::MultipleParameterFinder> designandInstancesParameterFinder,
                                         QSharedPointer<AL_KactusAPI::ListParameterFinder> designParameterFinder,
                                         DesignWidgetEx* parent):
        ComponentDesignDiagramEx(designInterface, libraryInterface, editProvider, parent),
        dragCompType_(DRAG_COMPONENT_NONE),
        dragBus_(false),
        dragEndPoint_(0),
        diagramResolver_(new DesignDiagramResolverEx(designParameterFinder)),
        designAndInstancesParameterFinder_(designandInstancesParameterFinder),
        topIoItem_(0)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::~HWDesignDiagramEx()
    //-----------------------------------------------------------------------------
    HWDesignDiagramEx::~HWDesignDiagramEx()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::loadDesign()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::loadDesign(QSharedPointer<AL_IPXACTModels::Design> design)
    {
        designVLNV.setVendor(design->getVlnv().getVendor());
        designVLNV.setLibrary(design->getVlnv().getLibrary());
        designVLNV.setName(design->getVlnv().getName());
        designVLNV.setVersion(design->getVlnv().getVersion());

        //--------------------------------------------------------------------------
        // 1) Top I/O vendor extension 보장
        //--------------------------------------------------------------------------
        design->ensureTopIoSchematic();

        //--------------------------------------------------------------------------
        // 2) Top I/O 가상 아이템 생성
        //--------------------------------------------------------------------------
        createTopIoItem(design);

        getEditProvider()->clear();

        //--------------------------------------------------------------------------
        // 3) Top-level Bus Interface 생성 후 Top I/O 내부에 배치
        //--------------------------------------------------------------------------
        for (QSharedPointer<AL_IPXACTModels::BusInterface> busIf : *getEditedComponent()->getBusInterfaces())
        {
            QString viewName = getTopView();
            busIf->getAbstractionContainingView(viewName);

            QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> dataGroup =
                findOrCreateInterfaceExtensionGroup(design, busIf->name());

            HierarchicalBusInterfaceItemEx* topInterface =
                new HierarchicalBusInterfaceItemEx(
                    getEditedComponent(),
                    busIf,
                    dataGroup,
                    getLibraryInterface());

            if (topIoItem_ != 0)
            {
                topIoItem_->addBusInterface(topInterface);
            }
            else
            {
                            // 비정상 상황 방어
                addItem(topInterface);
            }
        }

        //--------------------------------------------------------------------------
        // 4) Component 생성 - 자유 배치
        //    ComponentItemEx 는 scenePos 변경 시 instance->position 을 갱신하므로,
           //    개별 component 위치는 기존 instance position 저장 구조를 그대로 사용한다.
        //--------------------------------------------------------------------------
        for (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance : *design->getComponentInstances())
        {
           createComponentItem(instance, design);
        }

        //--------------------------------------------------------------------------
        // 5) Interconnection 생성
        //--------------------------------------------------------------------------
        for (QSharedPointer<AL_IPXACTModels::Interconnection> interconnection : *design->getInterconnections())
        {
           createInterconnection(interconnection, design);
        }

        //--------------------------------------------------------------------------
        // 6) Ad-hoc data 설정
        //--------------------------------------------------------------------------
        setAdHocData(getEditedComponent(), design->getPortAdHocVisibilities());

        //--------------------------------------------------------------------------
        // 7) Top-level Ad-hoc Port 생성
        //--------------------------------------------------------------------------
        createHierachicalAdHocPorts(design);

        //--------------------------------------------------------------------------
        // 8) Ad-hoc Connection 생성
        //--------------------------------------------------------------------------
        for (QSharedPointer<AL_IPXACTModels::AdHocConnection> adHocConn : *design->getAdHocConnections())
        {
           createAdHocConnection(adHocConn);
        }

        //--------------------------------------------------------------------------
        // 9) Top I/O 내부 인터페이스 정렬
        //--------------------------------------------------------------------------
        if (topIoItem_ != 0)
        {
           topIoItem_->layoutBusInterfaces();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::getComponentItem()
    //-----------------------------------------------------------------------------
    HWComponentItemEx* HWDesignDiagramEx::getComponentItem(QString const& instanceName)
    {
        // Search all items in the scene.
        for (QGraphicsItem *item : items())
        {
            // if the item is a component
            if (item->type() == HWComponentItemEx::Type)
            {
                HWComponentItemEx *comp = qgraphicsitem_cast<HWComponentItemEx *>(item);
                if (comp->name().compare(instanceName) == 0)
                {
                    return comp;
                }
            }
        }

        // if no component was found
    //	emit errorMessage(tr("Component %1 was not found within design").arg(instanceName));
        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::persistTopIoSchematic()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::persistTopIoSchematic()
    {
        if (topIoItem_ == 0)
        {
            return;
        }

        QSharedPointer<AL_IPXACTModels::Design> design = getDesign();
        if (!design)
        {
            return;
        }

        design->setTopIoSchematic(topIoItem_->scenePos(), topIoItem_->itemSize());
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::updateHierComponent()
    // Changed: 24.10.2026 — Remove by name from a copied list. Do not modify the
    // component list while iterating it, and append only interfaces still on the scene.
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::updateHierComponent()
    {
        if (getEditedComponent().isNull() || getEditedComponent()->getBusInterfaces().isNull())
        {
            return;
        }

        QSet<QString> sceneNames;
        QList<QSharedPointer<AL_IPXACTModels::BusInterface>> sceneInterfaces;

        for (QGraphicsItem* item : items())
        {
            HierarchicalBusInterfaceItemEx* diagIf = dynamic_cast<HierarchicalBusInterfaceItemEx*>(item);
            if (diagIf != 0 && diagIf->getBusInterface() != 0 && !diagIf->isInvalid())
            {
                sceneInterfaces.append(diagIf->getBusInterface());
                sceneNames.insert(diagIf->getBusInterface()->name());
            }
        }

        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface>>> componentInterfaces =
            getEditedComponent()->getBusInterfaces();

        // Changed: 24.10.2026 — Copy the list, then drop interfaces whose names
        // are no longer on the scene.
        QList<QSharedPointer<AL_IPXACTModels::BusInterface>> existingInterfaces = *componentInterfaces;
        for (QSharedPointer<AL_IPXACTModels::BusInterface> const& componentInterface : existingInterfaces)
        {
            if (componentInterface.isNull() || sceneNames.contains(componentInterface->name()))
            {
                continue;
            }

            componentInterfaces->removeAll(componentInterface);
        }

        for (QSharedPointer<AL_IPXACTModels::BusInterface> const& diagramInterface : sceneInterfaces)
        {
            if (diagramInterface.isNull() || componentInterfaces->contains(diagramInterface))
            {
                continue;
            }

            if (getEditedComponent()->hasInterface(diagramInterface->name()))
            {
                continue;
            }

            componentInterfaces->append(diagramInterface);
        }
    }

    //-----
    // Function: HWDesignDiagramEx::SetInstanceBusInterfaceSnapshot()
    // Date: 24.10.2026
    // Records sorted bus interface names so a later design save can see edits.
    //-----
    void HWDesignDiagramEx::SetInstanceBusInterfaceSnapshot(
        QSharedPointer<AL_IPXACTModels::Component> const& component)
    {
        if (component.isNull())
        {
            return;
        }

        QStringList names = component->getBusInterfaceNames();
        names.sort();
        _BusInterfaceNamesAtOpen.insert(component.data(), names);
    }

    //-----
    // Function: HWDesignDiagramEx::InstanceComponentsWithChangedBusInterfaces()
    // Date: 24.10.2026
    // Returns instance components whose bus interface names differ from the snapshot.
    //-----
    QList<QSharedPointer<AL_IPXACTModels::Component>>
        HWDesignDiagramEx::InstanceComponentsWithChangedBusInterfaces() const
    {
        QList<QSharedPointer<AL_IPXACTModels::Component>> changed;
        QSet<AL_IPXACTModels::Component*> seen;

        for (QGraphicsItem* item : items())
        {
            HWComponentItemEx* componentItem = dynamic_cast<HWComponentItemEx*>(item);
            if (componentItem == nullptr || componentItem->componentModel().isNull())
            {
                continue;
            }

            QSharedPointer<AL_IPXACTModels::Component> component = componentItem->componentModel();
            if (seen.contains(component.data()))
            {
                continue;
            }

            seen.insert(component.data());

            QStringList currentNames = component->getBusInterfaceNames();
            currentNames.sort();
            if (!_BusInterfaceNamesAtOpen.contains(component.data())
                || _BusInterfaceNamesAtOpen.value(component.data()) != currentNames)
            {
                changed.append(component);
            }
        }

        return changed;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::onAdHocVisibilityChanged()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::onAdHocVisibilityChanged(QString const& portName, bool visible)
    {
        HierarchicalPortItemEx* adHocIf =
            dynamic_cast<HierarchicalPortItemEx*>(getDiagramAdHocPort(portName));

        if (visible)
        {
            if (adHocIf == 0)
            {
                QSharedPointer<AL_IPXACTModels::Port> adhocPort = getEditedComponent()->getPort(portName);
                if (!adhocPort)
                {
                    adhocPort = QSharedPointer<AL_IPXACTModels::Port>(new AL_IPXACTModels::Port(portName));
                }

                QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> positionExtension =
                    findAdHocPortPositionExtension(getDesign(), portName);

                adHocIf = new HierarchicalPortItemEx(
                    getEditedComponent(),
                    adhocPort,
                    positionExtension,
                    0);

                if (topIoItem_ != 0)
                {
                    topIoItem_->addBusInterface(adHocIf);
                    topIoItem_->layoutBusInterfaces();
                }
                else
                {
                    addItem(adHocIf);
                }
            }
        }
        else
        {
            if (adHocIf != 0)
            {
                if (topIoItem_ != 0)
                {
                    topIoItem_->removeBusInterface(adHocIf);
                    topIoItem_->layoutBusInterfaces();
                }
                else
                {
                    removeItem(adHocIf);
                }

                delete adHocIf;
                adHocIf = 0;
            }
        }

        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::onAdHocVisibilityChanged()
    //-----------------------------------------------------------------------------
    //void HWDesignDiagramEx::onAdHocVisibilityChanged(QString const& portName, bool visible)
    //{
    //    QSharedPointer<VendorExtension> adhocExtension = getDesign()->getAdHocPortPositions();
    //    QSharedPointer<Kactus2Group> adhocGroup = adhocExtension.dynamicCast<Kactus2Group>();

    //    if (!adhocGroup)
    //    {
    //        adhocGroup = QSharedPointer<Kactus2Group>(new Kactus2Group("kactus2:adHocVisibilities"));
    //        getDesign()->getVendorExtensions()->append(adhocGroup);
    //    }

    //    if (visible)
    //    {
    //        QSharedPointer<Kactus2Placeholder> adhocData(new Kactus2Placeholder("kactus2:adHocVisible"));
    //        adhocGroup->addToGroup(adhocData);

    //        HierarchicalPortItemEx* adHocIf;

    //        QSharedPointer<Port> adhocPort = getEditedComponent()->getPort(portName);
    //        if (adhocPort)
    //        {
    //            adHocIf = new HierarchicalPortItemEx(getEditedComponent(), adhocPort, adhocData, 0);
    //        }
    //        else
    //        {
    //            adHocIf = createMissingHierarchicalAdHocPort(portName, adhocData, 0);
    //        }

    //        // Add the ad-hoc interface to the first column where it is allowed to be placed.
    //        getLayout()->addItem(adHocIf);
    //    }
    //    else
    //    {
    //        // Search for the ad-hoc interface and delete it.
    //        HWConnectionEndPointEx* found = getDiagramAdHocPort(portName);
    //        Q_ASSERT(found != 0);

    //        static_cast<GraphicsColumn*>(found->parentItem())->removeItem(found);
    //        delete found;
    //        found = 0;

    //        for (QSharedPointer<VendorExtension> extension : adhocGroup->getByType("kactus2:adHocVisible"))
    //        {
    //            QSharedPointer<Kactus2Placeholder> portExtension = extension.dynamicCast<Kactus2Placeholder>();
    //            if (portExtension->getAttributeValue("portName") == portName)
    //            {
    //                adhocGroup->removeFromGroup(portExtension);
    //            }
    //        }

    //        if (adhocGroup->getByType("kactus2:adHocVisible").isEmpty())
    //        {
    //            getDesign()->getVendorExtensions()->removeAll(adhocExtension);
    //        }
    //    }
    //}

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::getDiagramAdHocPort()
    //-----------------------------------------------------------------------------
    HWConnectionEndPointEx* HWDesignDiagramEx::getDiagramAdHocPort(QString const& portName)
    {
        for (QGraphicsItem* item : items())
        {
            if (item->type() == HierarchicalPortItemEx::Type &&
                static_cast<HierarchicalPortItemEx*>(item)->name().compare(portName) == 0)
            {
                return static_cast<HWConnectionEndPointEx*>(item);
            }
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::isCopySelectionRootAllowed()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagramEx::isCopySelectionRootAllowed(QGraphicsItem* item) const
    {
        if (item == 0)
        {
            return false;
        }

        const int type = item->type();

        return
            type == HWComponentItemEx::Type ||
            type == GraphicsConnectionEx::Type ||
            type == TopIoItemEx::Type ||
            type == HierarchicalBusInterfaceItemEx::Type ||
            type == ActiveBusInterfaceItemEx::Type;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::normalizeCopySelectionItems()
    //-----------------------------------------------------------------------------
    QList<QGraphicsItem*> HWDesignDiagramEx::normalizeCopySelectionItems(
        QList<QGraphicsItem*> const& items) const
    {
        QList<QGraphicsItem*> normalized;

        foreach (QGraphicsItem* item, items)
        {
            QGraphicsItem* root = normalizeSelectionAuthorityItem(item);

            if (root == 0)
            {
                continue;
            }

            if (!isCopySelectionRootAllowed(root))
            {
                continue;
            }

            if (!normalized.contains(root))
            {
                normalized.append(root);
            }
        }

        return normalized;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::currentSceneSelectedItemsByFlag()
    //-----------------------------------------------------------------------------
    QList<QGraphicsItem*> HWDesignDiagramEx::currentSceneSelectedItemsByFlag() const
    {
        QList<QGraphicsItem*> selectedByFlag;

        foreach (QGraphicsItem* item, items())
        {
            if (item != 0 && item->isSelected())
            {
                selectedByFlag.append(item);
            }
        }

        return selectedByFlag;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::resolveCurrentCopySelection()
    //-----------------------------------------------------------------------------
    QList<QGraphicsItem*> HWDesignDiagramEx::resolveCurrentCopySelection() const
    {
        return normalizeCopySelectionItems(selectionItemsByAuthority());
    }
    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::onCopyAction()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::onCopyAction()
    {
        const QList<QGraphicsItem*> items = resolveCurrentCopySelection();

        if (items.isEmpty())
        {
            prepareContextMenuActions();
            return;
        }

        const int type = getCommonItemType(items);

        if (type == HierarchicalBusInterfaceItemEx::Type ||
            type == ActiveBusInterfaceItemEx::Type)
        {
            BusInterfaceCollectionCopyData collection;
            copyInterfaces(items, collection);

            if (!collection.instances.isEmpty())
            {
                QMimeData* mimeData = new QMimeData();
                mimeData->setImageData(QVariant::fromValue(collection));
                QApplication::clipboard()->setMimeData(mimeData);
            }
        }
        else if (type == HWComponentItemEx::Type)
        {
            ComponentCollectionCopyData collection;
            copyInstances(items, collection);

            if (!collection.instances.isEmpty())
            {
                QMimeData* mimeData = new QMimeData();
                mimeData->setImageData(QVariant::fromValue(collection));
                QApplication::clipboard()->setMimeData(mimeData);
            }
        }
        else if (items.size() == 1 && items.first()->type() == TopIoItemEx::Type)
        {
            TopIoLayoutCopyData copyData;
            copyTopIoItem(static_cast<TopIoItemEx*>(items.first()), copyData);

            QMimeData* mimeData = new QMimeData();
            mimeData->setImageData(QVariant::fromValue(copyData));
            QApplication::clipboard()->setMimeData(mimeData);
        }
        else
        {
            SceneSelectionSnapshotCopyData snapshot;
            copySceneSelectionSnapshot(items, snapshot);

            if (snapshot.hasComponents ||
                snapshot.hasTopLevelInterfaces ||
                snapshot.hasTopIo ||
                snapshot.hasConnections)
            {
                QMimeData* mimeData = new QMimeData();
                mimeData->setImageData(QVariant::fromValue(snapshot));
                QApplication::clipboard()->setMimeData(mimeData);
            }
        }

        prepareContextMenuActions();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::onPasteAction()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::onPasteAction()
    {
        QMimeData const* mimeData = QApplication::clipboard()->mimeData();

        if (mimeData == 0 || !mimeData->hasImage())
        {
            return;
        }

        QVariant const imageData = mimeData->imageData();

        if (imageData.canConvert<SceneSelectionSnapshotCopyData>())
        {
            SceneSelectionSnapshotCopyData const snapshot =
                imageData.value<SceneSelectionSnapshotCopyData>();

            pasteSceneSelectionSnapshot(snapshot);
            return;
        }

        if (imageData.canConvert<TopIoLayoutCopyData>())
        {
            TopIoLayoutCopyData const copyData =
                imageData.value<TopIoLayoutCopyData>();

            QSharedPointer<QUndoCommand> pasteUndoCommand(new QUndoCommand());
            pasteTopIoItem(copyData, pasteUndoCommand.data(), true);

            if (pasteUndoCommand->childCount() > 0)
            {
                getEditProvider()->addCommand(pasteUndoCommand);
            }

            return;
        }

        if (imageData.canConvert<ComponentCollectionCopyData>())
        {
            ComponentCollectionCopyData const collection =
                imageData.value<ComponentCollectionCopyData>();

            QSharedPointer<QUndoCommand> pasteUndoCommand(new QUndoCommand());
            createComponentPasteCommand(collection, pasteUndoCommand.data(), true);

            if (pasteUndoCommand->childCount() > 0)
            {
                getEditProvider()->addCommand(pasteUndoCommand);
            }

            return;
        }

        if (imageData.canConvert<BusInterfaceCollectionCopyData>())
        {
            BusInterfaceCollectionCopyData const collection =
                imageData.value<BusInterfaceCollectionCopyData>();

            QSharedPointer<QUndoCommand> pasteUndoCommand(new QUndoCommand());
            pasteTopLevelInterfaces(collection, pasteUndoCommand.data(), true);

            if (pasteUndoCommand->childCount() > 0)
            {
                getEditProvider()->addCommand(pasteUndoCommand);
            }

            return;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::copyActionEnabled()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagramEx::copyActionEnabled() const
    {
        QList<QGraphicsItem*> items = resolveCurrentCopySelection();
        if (items.isEmpty())
        {
            return false;
        }

        foreach (QGraphicsItem* item, items)
        {
            if (item == 0)
            {
                continue;
            }

            if (item->type() == HWComponentItemEx::Type ||
                item->type() == ActiveBusInterfaceItemEx::Type ||
                item->type() == HierarchicalBusInterfaceItemEx::Type ||
                item->type() == TopIoItemEx::Type ||
                item->type() == GraphicsConnectionEx::Type)
            {
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::pasteActionEnabled()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagramEx::pasteActionEnabled() const
    {
        QMimeData const* mimeData = QApplication::clipboard()->mimeData();

        if (!mimeData || !mimeData->hasImage())
        {
            return false;
        }

        QVariant imageData = mimeData->imageData();

        if (imageData.canConvert<SceneSelectionSnapshotCopyData>())
        {
            return true;
        }

        if (imageData.canConvert<TopIoLayoutCopyData>())
        {
            return true;
        }

        if (imageData.canConvert<ComponentCollectionCopyData>())
        {
            return true;
        }

        if (imageData.canConvert<BusInterfaceCollectionCopyData>())
        {
            return true;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::copyTopIoItem()
    //-----------------------------------------------------------------------------
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::copyTopIoItem(TopIoItemEx* item, TopIoLayoutCopyData& copyData)
    {
        if (item == 0)
        {
            return;
        }

        copyData.position = item->scenePos();
        copyData.size = item->itemSize();
        copyData.interfaces.instances.clear();
        copyData.hasInterfaces = false;

        QList<QGraphicsItem*> topIoInterfaces;
        foreach (QGraphicsItem* child, item->childItems())
        {
            if (child != 0 &&
                (child->type() == HierarchicalBusInterfaceItemEx::Type || child->type() == ActiveBusInterfaceItemEx::Type))
            {
                topIoInterfaces.append(child);
            }
        }

        if (!topIoInterfaces.isEmpty())
        {
            copyInterfaces(topIoInterfaces, copyData.interfaces);
            copyData.hasInterfaces = !copyData.interfaces.instances.isEmpty();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::pasteTopIoItem()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::pasteTopIoItem(TopIoLayoutCopyData const& copyData,
        QUndoCommand* parentCommand,
        bool useCursorPos)
    {
        Q_UNUSED(parentCommand);

        if (topIoItem_ == 0)
        {
            if (getDesign())
            {
                getDesign()->ensureTopIoSchematic();
                createTopIoItem(getDesign());
            }
        }

        if (topIoItem_ == 0)
        {
            return;
        }

        QPointF targetPos = copyData.position;
        if (useCursorPos)
        {
            targetPos = snapPointToGrid(contextMenuPosition());
        }
        else
        {
            targetPos += QPointF(2.0 * GridSize, 2.0 * GridSize);
        }

        topIoItem_->setPos(targetPos);
        topIoItem_->setItemSize(copyData.size);

        if (copyData.hasInterfaces)
        {
            pasteTopLevelInterfaces(copyData.interfaces, parentCommand, false);
        }

        topIoItem_->layoutBusInterfaces();
        persistTopIoSchematic();
        setSelectionByAuthority(topIoItem_);
        commitSelection();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::copyMixedSelection()
    //-----------------------------------------------------------------------------
    //void HWDesignDiagramEx::copyMixedSelection(QList<QGraphicsItem*> const& items, MixedSelectionCopyData& copyData) const
    //{
    //    QList<QGraphicsItem*> componentItems;
    //    QList<QGraphicsItem*> topLevelInterfaceItems;
    //    TopIoItemEx* topIoItem = 0;

    //    foreach (QGraphicsItem* item, items)
    //    {
    //        if (item == 0)
    //        {
    //            continue;
    //        }

    //        if (item->type() == HWComponentItemEx::Type)
    //        {
    //            componentItems.append(item);
    //        }
    //        else if (item->type() == HierarchicalBusInterfaceItemEx::Type ||
    //                 item->type() == ActiveBusInterfaceItemEx::Type)
    //        {
    //            topLevelInterfaceItems.append(item);
    //        }
    //        else if (item->type() == TopIoItemEx::Type && topIoItem == 0)
    //        {
    //            topIoItem = static_cast<TopIoItemEx*>(item);
    //        }
    //    }

    //    if (!componentItems.isEmpty())
    //    {
    //        copyInstances(componentItems, copyData.components);
    //        copyData.hasComponents = !copyData.components.instances.isEmpty();
    //    }

    //    if (!topLevelInterfaceItems.isEmpty())
    //    {
    //        copyInterfaces(topLevelInterfaceItems, copyData.topLevelInterfaces);
    //        copyData.hasTopLevelInterfaces = !copyData.topLevelInterfaces.instances.isEmpty();
    //    }

    //    if (topIoItem != 0)
    //    {
    //        copyTopIoItem(topIoItem, copyData.topIo);
    //        copyData.hasTopIo = true;
    //    }
    //}

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::pasteMixedSelection()
    //-----------------------------------------------------------------------------
    //void HWDesignDiagramEx::pasteMixedSelection(MixedSelectionCopyData const& copyData)
    //{
    //    if (copyData.hasComponents && !copyData.components.instances.isEmpty())
    //    {
    //        createComponentPasteCommand(copyData.components, 0, false);
    //    }

    //    if (copyData.hasTopLevelInterfaces && !copyData.topLevelInterfaces.instances.isEmpty())
    //    {
    //        pasteTopLevelInterfaces(copyData.topLevelInterfaces, 0, false);
    //    }

    //    if (copyData.hasTopIo)
    //    {
    //        pasteTopIoItem(copyData.topIo);
    //    }
    //}

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::onAddToLibraryAction()
    // Changed: 14.09.2026 — Continue/Skip uses MetroMessageDialog::Ask.
    // Changed: 14.09.2026 — Write through getLibraryInterface() (Project Library), not Design.
    // Changed: 14.09.2026 — Metro Add Component to Library card instead of NewObjectDialog.
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::onAddToLibraryAction()
    {
        if (!singleSelection())
        {
            return;
        }

        QGraphicsItem* selection = selectedItems().first();
        if (selection != 0 && selection->type() == HWComponentItemEx::Type)
        {
            selection->setSelected(true);
            HWComponentItemEx* componentItem = qgraphicsitem_cast<HWComponentItemEx *>(selection);

            QSharedPointer<AL_IPXACTModels::Component> targetComponent = componentItem->componentModel();

            // Set the instance name as default name suggestion.
            VLNV componentVLNV = targetComponent->getVlnv();
            componentVLNV.setName(componentItem->name());

            MetroAddComponentToLibraryDialog::Result addResult;
            if (MetroAddComponentToLibraryDialog::Exec(getParent(), getLibraryInterface(),
                componentVLNV, &addResult))
            {
                VLNV vlnv = addResult.ComponentVlnv;

                // TODO New Design widget Command
                QSharedPointer<QUndoCommand> cmd(new ComponentPacketizeCommandEx(this, componentItem, vlnv));

                targetComponent->setVlnv(vlnv);
                targetComponent->setHierarchy(addResult.ProductHierarchy);
                targetComponent->setFirmness(addResult.Firmness);
                targetComponent->setTags(addResult.Tags);

                for (ConnectionEndpointEx* interfacePoint : componentItem->getEndpoints())
                {
                    interfacePoint->setSelectionHighlight(true);
                    interfacePoint->setTemporary(false);

                    ConnectionEndpointEx* definedPoint(0);

                    for (GraphicsConnectionEx* connection : interfacePoint->getConnections())
                    {
                        if (connection->endpoint1() != interfacePoint && !connection->endpoint1()->isTemporary())
                        {
                            definedPoint = connection->endpoint1();
                            break;
                        }
                        else if (connection->endpoint2() != interfacePoint && !connection->endpoint2()->isTemporary())
                        {
                            definedPoint = connection->endpoint2();
                            break;
                        }
                    }

                    if (definedPoint)
                    {
                        // TODO New Design widget Command
                        copyMode(definedPoint, interfacePoint, cmd.data());
                        copyType(definedPoint, interfacePoint, cmd.data());
                        copyPortMapsAndPhysicalPorts(definedPoint->getOwnerComponent(),
                            definedPoint->getBusInterface(), definedPoint->encompassingComp(), interfacePoint,
                            cmd.data());
                    }

                    interfacePoint->setSelectionHighlight(false);
                    interfacePoint->updateInterface();
                }

                // Changed: 14.09.2026 — Persist under Project Library (library()), never designs/.
                getLibraryInterface()->writeModelToFile(addResult.Directory, targetComponent);

                // TODO New Design widget Command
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
                    openInComponentEditor(componentItem);
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::pasteHierarchicalInterfaces()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::pasteHierarchicalInterfaces(QMimeData const* mimeData)
    {
        BusInterfaceCollectionCopyData collection = mimeData->imageData().value<BusInterfaceCollectionCopyData>();

        QSharedPointer<QUndoCommand> pasteUndoCommand(new QUndoCommand());
        pasteTopLevelInterfaces(collection, pasteUndoCommand.data(), true);

        getEditProvider()->addCommand(pasteUndoCommand);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::pasteHierarchicalInterfaces()
    //-----------------------------------------------------------------------------
    //void HWDesignDiagramEx::pasteHierarchicalInterfaces(QMimeData const* mimeData)
    //{
    //    GraphicsColumn* column = getLayout()->findColumnAt(contextMenuPosition());
    //    if (column != 0 )
    //    {
    //        BusInterfaceCollectionCopyData collection = mimeData->imageData().value<BusInterfaceCollectionCopyData>();

    //        QSharedPointer<QUndoCommand> pasteUndoCommand(new QUndoCommand());
    //        pasteTopLevelInterfaces(collection, column, pasteUndoCommand.data(), true);

    //        if (pasteUndoCommand->childCount() > 0)
    //        {
    //            getEditProvider()->addCommand(pasteUndoCommand);
    //        }

    //        emit clearItemSelection();
    //    }
    //}

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::pasteInterfacesToDraftComponent()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::pasteInterfacesToDraftComponent(HWComponentItemEx* targetItem)
    {
        // Paste interfaces only to draft components.
        if (targetItem->isDraft())
        {
            QMimeData const* mimedata = QApplication::clipboard()->mimeData();
            if (mimedata->hasImage() && mimedata->imageData().canConvert<BusInterfaceCollectionCopyData>())
            {
                BusInterfaceCollectionCopyData collection = mimedata->imageData().value<BusInterfaceCollectionCopyData>();

                QSharedPointer<QUndoCommand> pasteUndoCommand(new QUndoCommand());
                pasteInterfaces(collection, targetItem, pasteUndoCommand.data());
                getEditProvider()->addCommand(pasteUndoCommand);

                // Update sidebar view.
                emit componentSelected(targetItem);
                emit helpUrlRequested("hwdesign/hwinstance.html");
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::onComponentGeometryPersistenceRequested()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::onComponentGeometryPersistenceRequested(ComponentItemEx* item)
    {
        persistComponentSchematic(item);
        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::openDesignForComponent()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::openDesignForComponent(ComponentItemEx* component, QString const& viewName)
    {
        if (component->componentModel()->hasView(viewName))
        {
            emit openDesign(component->componentModel()->getVlnv(), viewName);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::mouseDoubleClickEvent()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *mouseEvent)
    {
    #if AWM_PROJECT == 0
        if (getMode() != MODE_SELECT)
        {
            return;
        }

        QGraphicsItem *item = itemAt(snapPointToGrid(mouseEvent->scenePos()), QTransform());

        if (item == 0)
        {
            return;
        }

        item = getBaseItemOf(item);

        if (item->type() == HWComponentItemEx::Type)
        {
            item->setSelected(true);
            HWComponentItemEx *comp = qgraphicsitem_cast<HWComponentItemEx *>(item);

            if (getLibraryInterface()->contains(comp->componentModel()->getVlnv()))
            {
                openComponentItem(comp);
            }
            else if (!isProtected())
            {
                onAddToLibraryAction();
            }
        }
    #endif
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::dragEnterEvent()
    // Changed: 17.12.2026 — Accept image VLNV or application/x-vlnv so a tear-off
    // window still receives the dragged document type.
    // Changed: 14.09.2026 — Only Abstraction Definition may set dragBus_ (BusDef drop is rejected).
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::dragEnterEvent(QGraphicsSceneDragDropEvent * event)
    {
        dragCompType_ = DRAG_COMPONENT_NONE;
        dragBus_ = false;

        // Changed: 17.12.2026 — A missing image VLNV falls back to application/x-vlnv.
        VLNV const draggedVLNV = Local::VlnvFromDragMime(event->mimeData());
        if (!draggedVLNV.isValid())
        {
            return;
        }

        event->acceptProposedAction();

        AL_KactusAPI::LibraryInterface* libraryInterface = getInterface(draggedVLNV);

        // Changed: 14.09.2026 — BusDef drop on draft TOP IO left AbsDef empty; accept AbsDef only.
        if (draggedVLNV.getType() == VLNV::ABSTRACTIONDEFINITION)
        {
            dragBus_ = true;
        }
        else if (draggedVLNV.getType() == VLNV::COMPONENT)
        {
            // Determine the component type.
            QSharedPointer<AL_IPXACTModels::Document const> libComp = libraryInterface->getModelReadOnly(draggedVLNV);

            QSharedPointer<AL_IPXACTModels::Component const> component = libComp.dynamicCast<AL_IPXACTModels::Component const>();

            // component with given vlnv was not found
            if (!component)
            {
    //            emit errorMessage(tr("Component with the VLNV %1 was not found in the library.").arg(
    //                draggedVLNV.toString()));
                return;
            }

            // Check if the implementation does not match with the edited component.
            if (component->getImplementation() != getEditedComponent()->getImplementation())
            {
                return;
            }

            // Changed: 22.10.2026 — chip/platform/subplat0/subplat1 may be instantiated
            // only in the parent design library. system cannot be instantiated.
            if (!AL_Comm::Validation::Design::Create::CanInstantiateInParent(
                    draggedVLNV.getLibrary(),
                    getEditedComponent()->getVlnv().getLibrary()))
            {
                return;
            }

            if (component->isBridge())
            {
                dragCompType_ = DRAG_COMPONENT_BRIDGE;
            }
            else if (component->isChannel())
            {
                dragCompType_ = DRAG_COMPONENT_CHANNEL;
            }
            else
            {
                dragCompType_ = DRAG_COMPONENT_NORMAL;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::dragLeaveEvent()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::dragLeaveEvent(QGraphicsSceneDragDropEvent*)
    {
        dragCompType_ = DRAG_COMPONENT_NONE;
        dragBus_ = false;

        if (dragEndPoint_)
        {
            dragEndPoint_->setHighlight(ConnectionEndpointEx::HIGHLIGHT_OFF);
            dragEndPoint_ = 0;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::dropEvent()
    // Changed: 17.12.2026 — Read image VLNV, then application/x-vlnv, for tear-off drops.
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::dropEvent(QGraphicsSceneDragDropEvent *event)
    {
        // Changed: 17.12.2026 — Same VLNV resolution as dragEnterEvent.
        VLNV const droppedVLNV = Local::VlnvFromDragMime(event->mimeData());
        if (!droppedVLNV.isValid())
        {
            return;
        }
        AL_KactusAPI::LibraryInterface* libraryInterface = getInterface(droppedVLNV);

        // Changed: 22.10.2026 — Reject a design-hierarchy library that is not the
        // child of the open design library before creating an instance.
        if (droppedVLNV.getType() == VLNV::COMPONENT &&
            !AL_Comm::Validation::Design::Create::CanInstantiateInParent(
                droppedVLNV.getLibrary(),
                getEditedComponent()->getVlnv().getLibrary()))
        {
            QMessageBox msgBox(
                QMessageBox::Warning,
                QCoreApplication::applicationName(),
                AL_Comm::Validation::Design::Create::InstantiateDeniedMessage(
                    droppedVLNV.getLibrary(),
                    getEditedComponent()->getVlnv().getLibrary()),
                QMessageBox::Ok,
                getParent());
            msgBox.exec();
            return;
        }

        updateDropAction(event);

        //--------------------------------------------------------------------------
        // Component drop - Free Layout + Top I/O constraint
        //--------------------------------------------------------------------------
        if (dragCompType_ != DRAG_COMPONENT_NONE)
        {
            QPointF proposedPos = snapPointToGrid(event->scenePos());
            QSizeF previewSize(ComponentItemEx::COMPONENTWIDTH, 120.0);

            if (componentRectIntersectsTopIo(proposedPos, previewSize))
            {
                QMessageBox msgBox(
                    QMessageBox::Warning,
                    QCoreApplication::applicationName(),
                    tr("Components cannot be placed inside Top I/O area."),
                    QMessageBox::Ok,
                    getParent());
                msgBox.exec();
                return;
            }

            // 자기 자신 instantiate 금지.
            if (droppedVLNV == getEditedComponent()->getVlnv())
            {
                QMessageBox msgBox(
                    QMessageBox::Warning,
                    QCoreApplication::applicationName(),
                    tr("Component cannot be instantiated to its own design."),
                    QMessageBox::Ok,
                    getParent());
                msgBox.exec();
                return;
            }

            QSharedPointer<AL_IPXACTModels::Component> dropComponent =
                libraryInterface->getModel(droppedVLNV).staticCast<AL_IPXACTModels::Component>();

            if (!dropComponent)
            {
                return;
            }

            if (event->dropAction() == Qt::CopyAction)
            {
                QSharedPointer<QUndoCommand> addCommand(new QUndoCommand());

                QString instanceName = createInstanceName(dropComponent->getVlnv().getName());

                HWComponentItemEx* createdItem =
                    createComponentItem(dropComponent, instanceName, proposedPos, addCommand.data());

                if (createdItem)
                {
                    getEditProvider()->addCommand(addCommand);

                    emit inputMessage(
                        "putlib " +
                        designVLNV.getVendor() + " " +
                        designVLNV.getLibrary() + " " +
                        designVLNV.getName().remove(".design") + " " +
                        designVLNV.getVersion() + " " +
                        droppedVLNV.getVendor() + " " +
                        droppedVLNV.getLibrary() + " " +
                        droppedVLNV.getName() + " " +
                        droppedVLNV.getVersion());

                    emit noticeMessage("[ SYSTEM ] | Put Library | Library has been added on Schematic.");
                }
            }
            else if (event->dropAction() == Qt::MoveAction)
            {
                replaceComponentItemAtPositionWith(proposedPos, dropComponent);
            }

            return;
        }

        //--------------------------------------------------------------------------
        // Bus / Abstraction Definition drop
        //--------------------------------------------------------------------------
        if (dragBus_ && dragEndPoint_ != 0)
        {
            setInterfaceVLNVatEndpoint(libraryInterface, droppedVLNV);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::setInterfaceVLNVatEndpoint()
    // Changed: 14.09.2026 — Require Abstraction Definition; BusDef-only drop is ignored.
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::setInterfaceVLNVatEndpoint(AL_KactusAPI::LibraryInterface* libraryInterface, VLNV const& droppedVLNV)
    {
        Q_ASSERT(libraryInterface->contains(droppedVLNV));

        // Changed: 14.09.2026 — BusDef drop does not fill AbsDef; AbsDef carries bus type.
        if (libraryInterface->getDocumentType(droppedVLNV) != VLNV::ABSTRACTIONDEFINITION)
        {
            return;
        }

        QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> absDef =
            libraryInterface->getModelReadOnly(droppedVLNV).staticCast<AL_IPXACTModels::AbstractionDefinition const>();
        if (absDef.isNull())
        {
            return;
        }

        VLNV const busVLNV = absDef->getBusType();
        VLNV const absdefVLNV = droppedVLNV;

        Q_ASSERT(busVLNV.getType() == VLNV::BUSDEFINITION);

        // Ask the user for the interface mode.
        BusInterfaceDialog dialog(getParent());
        dialog.addMode(General::MIRROREDMASTER);
        dialog.addMode(General::SLAVE);
        dialog.addMode(General::MIRROREDSLAVE);
        dialog.addMode(General::SYSTEM);
        dialog.addMode(General::MIRROREDSYSTEM);
        dialog.addMode(General::MASTER);

        int result = dialog.exec();
        dragEndPoint_->setHighlight(ConnectionEndpointEx::HIGHLIGHT_OFF);

        if (result == QDialog::Accepted)
        {
            QString activeView = getActiveViewForEndPoint(dragEndPoint_);

            // TODO New Design widget Command
    //        QSharedPointer<QUndoCommand> typeCommand(
    //            new EndPointTypesCommandEx(dragEndPoint_, busVLNV, absdefVLNV, activeView));
    //        new EndPointTypesCommandEx(dragEndPoint_, dialog.getSelectedMode(), typeCommand.data());

    //        getEditProvider()->addCommand(typeCommand);
    //        typeCommand->redo();

            dragEndPoint_ = 0;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::replaceComponentItemAt()
    // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::replaceComponentItemAtPositionWith(QPointF position, QSharedPointer<AL_IPXACTModels::Component> component)
    {
        // Replace the underlying component with the new one.
        HWComponentItemEx* previousItem = static_cast<HWComponentItemEx*>(getTopmostComponent(position));
        Q_ASSERT(previousItem != 0);

        // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
        if (MetroMessageDialog::ShowYesNo(
            getParent(),
            tr("Component instance '%1' is about to be replaced with an instance of %2. Continue and replace?").arg(
            previousItem->name(), component->getVlnv().toString()),
            QString()) == EMessageDialogResult::Affirmative)
        {
            // TODO New Design widget Command

    //        QSharedPointer<QUndoCommand> parentCommand(new QUndoCommand());

    //        // Create instance of the dropped component.
    //        HWComponentItemEx* newCompItem = createComponentItem(component, previousItem->name(), previousItem->scenePos(),
    //            parentCommand.data());

    //        // Perform the replacement.
    //        ReplaceComponentCommandEx* replaceCommand(
    //            new ReplaceComponentCommandEx(previousItem, newCompItem, this, parentCommand.data()));

    //        connect(replaceCommand, SIGNAL(componentInstantiated(ComponentItemEx*)),
    //            this, SIGNAL(componentInstantiated(ComponentItemEx*)), Qt::UniqueConnection);
    //        connect(replaceCommand, SIGNAL(componentInstanceRemoved(ComponentItemEx*)),
    //            this, SIGNAL(componentInstanceRemoved(ComponentItemEx*)), Qt::UniqueConnection);

    //        replaceCommand->redo();

    //        // Remove the old component.
    //        ComponentDeleteCommandEx* deleteCmd = new ComponentDeleteCommandEx(this,
    //            getLayout()->findColumnAt(previousItem->scenePos()), previousItem, parentCommand.data());

    //        connect(deleteCmd, SIGNAL(componentInstantiated(ComponentItemEx*)),
    //            this, SIGNAL(componentInstantiated(ComponentItemEx*)), Qt::UniqueConnection);
    //        connect(deleteCmd, SIGNAL(componentInstanceRemoved(ComponentItemEx*)),
    //            this, SIGNAL(componentInstanceRemoved(ComponentItemEx*)), Qt::UniqueConnection);

    //        deleteCmd->redo();

    //        getEditProvider()->addCommand(parentCommand);
        }
    }


    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createComponentItem()
    //-----------------------------------------------------------------------------
    HWComponentItemEx* HWDesignDiagramEx::createComponentItem(QSharedPointer<AL_IPXACTModels::Component> comp,
        QString const& instanceName,
        QPointF position,
        QUndoCommand* parentCommand)
    {
        Q_UNUSED(parentCommand);

        if (!comp)
        {
            return 0;
        }

        if (!referenceFinderContainsComponent(comp))
        {
            QSharedPointer<AL_KactusAPI::ComponentParameterFinder> componentFinder(new AL_KactusAPI::ComponentParameterFinder(comp));
            designAndInstancesParameterFinder_->addFinder(componentFinder);
        }

        QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance(new AL_IPXACTModels::ComponentInstance());

        QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> vlnvReference(
            new AL_IPXACTModels::ConfigurableVLNVReference(comp->getVlnv()));

        QString path = getLibraryInterface()->getPath(comp->getVlnv());

        QFile file(path);
        file.open(QIODevice::ReadWrite);

        QDomDocument doc;
        if (doc.setContent(&file))
        {
            QDomNode configurableVLNVNode = doc.firstChildElement();
            QDomNode configurableElementsNode =
                configurableVLNVNode.firstChildElement(QStringLiteral("ipxact:parameters"));

            for (int i = 0; i < configurableElementsNode.childNodes().count(); ++i)
            {
                QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> newConfigurableElementValue(
                    new AL_IPXACTModels::ConfigurableElementValue());

                QDomNode parameterNode = configurableElementsNode.childNodes().at(i);
                QString newName =
                    parameterNode.firstChildElement(QStringLiteral("ipxact:name")).firstChild().nodeValue();
                QString newValue =
                    parameterNode.firstChildElement(QStringLiteral("ipxact:value")).firstChild().nodeValue();

                newConfigurableElementValue->setReferenceId(newName);
                newConfigurableElementValue->setConfigurableValue(newValue);

                vlnvReference->getConfigurableElementValues()->append(newConfigurableElementValue);
            }
        }
        file.close();

        componentInstance->setComponentRef(vlnvReference);
        componentInstance->setInstanceName(instanceName);

        QPointF snappedPosition = snapPointToGrid(position);

        HWComponentItemEx* newItem =
            new HWComponentItemEx(getDesignInterface(), getLibraryInterface(), componentInstance, comp);

        // Changed: 24.10.2026 — Snapshot bus interface names before later edits.
        SetInstanceBusInterfaceSnapshot(comp);

        QPointF constrainedPosition =
                constrainItemScenePosition(newItem, snappedPosition, newItem->itemSize());

        // Seed instance-level awm:schematic immediately.
        upsertComponentSchematic(
            componentInstance,
            instanceName,
            constrainedPosition,
            newItem->itemSize());

        newItem->setPos(constrainedPosition);
        bringComponentToFront(newItem);

        addItem(newItem);

        connect(newItem, SIGNAL(geometryPersistenceRequested(ComponentItemEx*)),
            this, SLOT(onComponentGeometryPersistenceRequested(ComponentItemEx*)),
            Qt::UniqueConnection);

        onComponentInstanceAdded(newItem);

        return newItem;
    }
    //HWComponentItemEx* HWDesignDiagramEx::createComponentItem(QSharedPointer<Component> comp,
    //    QString const& instanceName,
    //    QPointF position,
    //    QUndoCommand* parentCommand)
    //{
    //    Q_UNUSED(parentCommand);

    //    if (!comp)
    //    {
    //        return 0;
    //    }

    //    if (!referenceFinderContainsComponent(comp))
    //    {
    //        QSharedPointer<ComponentParameterFinder> componentFinder(new ComponentParameterFinder(comp));
    //        designAndInstancesParameterFinder_->addFinder(componentFinder);
    //    }

    //    QSharedPointer<ComponentInstance> componentInstance(new ComponentInstance());

    //    QSharedPointer<ConfigurableVLNVReference> vlnvReference(
    //        new ConfigurableVLNVReference(comp->getVlnv()));

    //    QString path = getLibraryInterface()->getPath(comp->getVlnv());

    //    QFile file(path);
    //    file.open(QIODevice::ReadWrite);

    //    QDomDocument doc;
    //    if (doc.setContent(&file))
    //    {
    //        QDomNode configurableVLNVNode = doc.firstChildElement();
    //        QDomNode configurableElementsNode =
    //            configurableVLNVNode.firstChildElement(QStringLiteral("ipxact:parameters"));

    //        for (int i = 0; i < configurableElementsNode.childNodes().count(); ++i)
    //        {
    //            QSharedPointer<ConfigurableElementValue> newConfigurableElementValue(
    //                new ConfigurableElementValue());

    //            QDomNode parameterNode = configurableElementsNode.childNodes().at(i);
    //            QString newName =
    //                parameterNode.firstChildElement(QStringLiteral("ipxact:name")).firstChild().nodeValue();
    //            QString newValue =
    //                parameterNode.firstChildElement(QStringLiteral("ipxact:value")).firstChild().nodeValue();

    //            newConfigurableElementValue->setReferenceId(newName);
    //            newConfigurableElementValue->setConfigurableValue(newValue);

    //            vlnvReference->getConfigurableElementValues()->append(newConfigurableElementValue);
    //        }
    //    }
    //    file.close();

    //    componentInstance->setComponentRef(vlnvReference);
    //    componentInstance->setInstanceName(instanceName);

    //    QPointF snappedPosition = snapPointToGrid(position);

    //    HWComponentItemEx* newItem =
    //        new HWComponentItemEx(getDesignInterface(), getLibraryInterface(), componentInstance, comp);

    //    QPointF constrainedPosition =
    //        constrainComponentScenePosition(snappedPosition, newItem->itemSize());

    //    // P0-2 prerequisite:
    //    // if legacy mirror is still present in your branch, remove it.
    //    // componentInstance->setPosition(constrainedPosition);

    //    newItem->setPos(constrainedPosition);

    ////    QPointF snappedPosition = snapPointToGrid(position);

    ////    HWComponentItemEx* newItem =
    ////        new HWComponentItemEx(getDesignInterface(), getLibraryInterface(), componentInstance, comp);

    ////    // Seed instance-level awm:schematic immediately.
    ////    upsertComponentSchematic(
    ////        componentInstance,
    ////        instanceName,
    ////        snappedPosition,
    ////        newItem->itemSize());

    ////    newItem->setPos(snappedPosition);

    //    addItem(newItem);

    //    connect(newItem, SIGNAL(geometryPersistenceRequested(ComponentItemEx*)),
    //        this, SLOT(onComponentGeometryPersistenceRequested(ComponentItemEx*)),
    //        Qt::UniqueConnection);

    //    onComponentInstanceAdded(newItem);

    //    return newItem;
    //}

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::persistComponentSchematic()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::persistComponentSchematic(ComponentItemEx* item)
    {
        if (item == 0)
        {
            return;
        }

        QSharedPointer<AL_IPXACTModels::Design> design = getDesign();
        if (design.isNull())
        {
            return;
        }

        QSharedPointer<AL_IPXACTModels::ComponentInstance> instance = item->getComponentInstance();
        if (instance.isNull())
        {
            return;
        }

        QString instanceName = instance->getInstanceName();
        QPointF itemPos = snapPointToGrid(item->scenePos());
        QSizeF itemSize = item->itemSize();

        design->setComponentSchematic(instanceName, itemPos, itemSize);

        // No legacy mirror.
        // Layout authority is awm:schematic only.
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::componentRectIntersectsTopIo()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagramEx::componentRectIntersectsTopIo(QPointF const& sceneTopLeft, QSizeF const& itemSize) const
    {
        QRectF exclusionRect = topIoConstraintRect();
        if (!exclusionRect.isValid() || exclusionRect.isNull())
        {
            return false;
        }

        QRectF componentRect(sceneTopLeft, itemSize);
        return componentRect.intersects(exclusionRect);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::constrainItemScenePosition()
    //-----------------------------------------------------------------------------
    QPointF HWDesignDiagramEx::constrainItemScenePosition(
        QGraphicsItem* item,
        QPointF const& sceneTopLeft,
        QSizeF const& itemSize) const
    {
        QPointF constrainedPos =
            DesignDiagramEx::constrainItemScenePosition(item, sceneTopLeft, itemSize);

        if (!componentRectIntersectsTopIo(constrainedPos, itemSize))
        {
            return constrainedPos;
        }

        QRectF exclusionRect = topIoConstraintRect();

        constrainedPos.setY(exclusionRect.bottom() + qreal(GridSize));
        constrainedPos =
            DesignDiagramEx::constrainItemScenePosition(item, constrainedPos, itemSize);

        return constrainedPos;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::topIoConstraintRect()
    //-----------------------------------------------------------------------------
    QRectF HWDesignDiagramEx::topIoConstraintRect() const
    {
        if (topIoItem_ == 0)
        {
            return QRectF();
        }

        // Small guard band so dropped/dragged components do not visually touch Top I/O.
        return topIoItem_->sceneBoundingRect().adjusted(
            -qreal(GridSize),
            -qreal(GridSize),
             qreal(GridSize),
             qreal(GridSize));
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::resolveInitialComponentPos()
    //-----------------------------------------------------------------------------
    QPointF HWDesignDiagramEx::resolveInitialComponentPos(QSharedPointer<AL_IPXACTModels::ComponentInstance> instance,
        QSharedPointer<AL_IPXACTModels::Design> design) const
    {
        if (instance.isNull() || design.isNull())
        {
            return QPointF();
        }

        QString instanceName = instance->getInstanceName();

        if (design->hasComponentSchematic(instanceName))
        {
            QPointF storedPos = design->getComponentItemPos(instanceName);
            if (!storedPos.isNull())
            {
                return snapPointToGrid(storedPos);
            }
        }

        // Bootstrap-only fallback for legacy designs that do not yet contain
        // instance-level awm:schematic. This is not runtime layout authority.
        QPointF legacyPos = instance->getPosition();
        if (!legacyPos.isNull())
        {
            return snapPointToGrid(legacyPos);
        }

        QPointF fallbackPosition(350.0, 120.0);

        if (topIoItem_ != 0)
        {
            QRectF topIoSceneRect = topIoItem_->sceneBoundingRect();
            fallbackPosition.setX(topIoSceneRect.right() + 80.0);
        }

        return snapPointToGrid(fallbackPosition);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::resolveInitialComponentSize()
    //-----------------------------------------------------------------------------
    QSizeF HWDesignDiagramEx::resolveInitialComponentSize(QSharedPointer<AL_IPXACTModels::ComponentInstance> instance,
        QSharedPointer<AL_IPXACTModels::Design> design) const
    {
        if (instance.isNull() || design.isNull())
        {
            return QSizeF(ComponentItemEx::COMPONENTWIDTH, 120.0);
        }

        QString instanceName = instance->getInstanceName();

        if (design->hasComponentSchematic(instanceName))
        {
            QSizeF storedSize = design->getComponentItemSize(instanceName);
            if (storedSize.isValid() && storedSize.width() > 0.0 && storedSize.height() > 0.0)
            {
                return storedSize;
            }
        }

        return QSizeF(ComponentItemEx::COMPONENTWIDTH, 120.0);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::updateDropAction()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::updateDropAction(QGraphicsSceneDragDropEvent* event)
    {
        if (dragCompType_ != DRAG_COMPONENT_NONE)
        {
            QPointF proposedPos = snapPointToGrid(event->scenePos());
            QSizeF previewSize(ComponentItemEx::COMPONENTWIDTH, 120.0);

            if (componentRectIntersectsTopIo(proposedPos, previewSize))
            {
                event->setDropAction(Qt::IgnoreAction);
                event->accept();
                return;
            }

            ComponentItemEx* item = getTopmostComponent(event->scenePos());

            if (item != 0 && item->type() == HWComponentItemEx::Type)
            {
                event->setDropAction(Qt::MoveAction);
            }
            else
            {
                event->setDropAction(Qt::CopyAction);
            }

            event->accept();
        }
        else if (dragBus_)
        {
            if (dragEndPoint_)
            {
                dragEndPoint_->setHighlight(ConnectionEndpointEx::HIGHLIGHT_OFF);
            }

            dragEndPoint_ = DiagramUtil::snapToItem<HWConnectionEndPointEx>(event->scenePos(), this, GridSize);

            if (dragEndPoint_ != 0 &&
                dragEndPoint_->isBus() &&
                dragEndPoint_->isHierarchical() &&
                (dragEndPoint_->getBusInterface() == 0 ||
                 !dragEndPoint_->getBusInterface()->getBusType().isValid()))
            {
                event->setDropAction(Qt::CopyAction);
                dragEndPoint_->setHighlight(ConnectionEndpointEx::HIGHLIGHT_HOVER);
            }
            else
            {
                event->setDropAction(Qt::IgnoreAction);
            }

            event->accept();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::openComponentActionEnabled()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagramEx::openComponentActionEnabled() const
    {
        QList<QGraphicsItem*> authoritySelection = selectionItemsByAuthority();

        return authoritySelection.count() == 1 &&
            authoritySelection.first()->type() == componentType() &&
            !draftSelected();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::itemIsCorrectType()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagramEx::selectedItemIsCorrectType() const
    {
        QList<QGraphicsItem*> authoritySelection = selectionItemsByAuthority();

        if (authoritySelection.isEmpty())
        {
            return false;
        }

        int type = authoritySelection.first()->type();

        return type == componentType() ||
                type == HierarchicalBusInterfaceItemEx::Type ||
                type == ActiveBusInterfaceItemEx::Type ||
                type == HWConnectionEx::Type ||
                type == AdHocConnectionItemEx::Type ||
                type == HierarchicalPortItemEx::Type ||
                type == ActivePortItemEx::Type ||
                type == StickyNote::Type ||
                type == Association::Type;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::isHierarchicalComponent()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagramEx::isHierarchicalComponent(QGraphicsItem* item) const
    {
        HWComponentItemEx* component = qgraphicsitem_cast<HWComponentItemEx*>(item);
        if (component)
        {
            return component->componentModel()->isHierarchical();
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::openComponentByActiveView()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::openComponentByActiveView(ComponentItemEx* comp)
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
    // Function: HWDesignDiagramEx::hierarchicalViewsOf()
    //-----------------------------------------------------------------------------
    QStringList HWDesignDiagramEx::hierarchicalViewsOf(ComponentItemEx* component) const
    {
        return component->componentModel()->getHierViews();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::componentType()
    //-----------------------------------------------------------------------------
    int HWDesignDiagramEx::componentType() const
    {
        return HWComponentItemEx::Type;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::offpageConnectorType()
    //-----------------------------------------------------------------------------
    int HWDesignDiagramEx::offpageConnectorType() const
    {
        return OffPageConnectorItemEx::Type;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::connectionType()
    //-----------------------------------------------------------------------------
    int HWDesignDiagramEx::connectionType() const
    {
        return HWConnectionEx::Type;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::findOrCreateInterfaceExtensionGroup()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> HWDesignDiagramEx::findOrCreateInterfaceExtensionGroup(
        QSharedPointer<AL_IPXACTModels::Design> design, QString const& busInterfaceName)
    {
        for (QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> graphicsData : design->getInterfaceGraphicsData())
        {
            if (busInterfaceName == graphicsData->getName())
            {
                return graphicsData;
            }
        }

        QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> dataGroup (new AL_IPXACTModels::InterfaceGraphicsData(busInterfaceName));
        dataGroup->setDirection(QVector2D(1, 0));
        design->getVendorExtensions()->append(dataGroup);

        return dataGroup;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::onSelected()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::onSelected(QGraphicsItem* newSelection)
    {
        // Activate the correct views when something has been selected.
        if (newSelection != 0)
        {
            // Check if the selected item was a component.
            if (newSelection->type() == HWComponentItemEx::Type)
            {
                HWComponentItemEx* comp = qgraphicsitem_cast<HWComponentItemEx *>(newSelection);
                emit componentSelected(comp);
                emit helpUrlRequested("hwdesign/hwinstance.html");
            }
            // Check if the selected item was a port.
            else if (newSelection->type() == ActiveBusInterfaceItemEx::Type)
            {
                ActiveBusInterfaceItemEx* port = qgraphicsitem_cast<ActiveBusInterfaceItemEx*>(newSelection);
                emit interfaceSelected(port);
                emit helpUrlRequested("hwdesign/busport.html");
            }
            // Check if the selected item was an interface.
            else if (newSelection->type() == HierarchicalBusInterfaceItemEx::Type)
            {
                HierarchicalBusInterfaceItemEx* interface = qgraphicsitem_cast<HierarchicalBusInterfaceItemEx*>(newSelection);
                emit interfaceSelected(interface);
                emit helpUrlRequested("hwdesign/busport.html");
            }
            // Check if the selected item was an ad-hoc port.
            else if (newSelection->type() == ActivePortItemEx::Type)
            {
                ActivePortItemEx* adHocPort = static_cast<ActivePortItemEx*>(newSelection);
                emit interfaceSelected(adHocPort);
                emit helpUrlRequested("hwdesign/adhocport.html");
            }
            // Check if the selected item was an ad-hoc interface.
            else if (newSelection->type() == HierarchicalPortItemEx::Type)
            {
                HierarchicalPortItemEx* adHocIf = static_cast<HierarchicalPortItemEx*>(newSelection);
                emit interfaceSelected(adHocIf);
                emit helpUrlRequested("hwdesign/adhocport.html");
            }
            // check if the selected item was a connection
            else if (newSelection->type() == HWConnectionEx::Type)
            {
                HWConnectionEx* connection = qgraphicsitem_cast<HWConnectionEx*>(newSelection);
                emit connectionSelected(connection);
                emit helpUrlRequested("hwdesign/connection.html");
            }
            else if (newSelection->type() == AdHocConnectionItemEx::Type)
            {
                AdHocConnectionItemEx* connection = qgraphicsitem_cast<AdHocConnectionItemEx*>(newSelection);
                emit connectionSelected(connection);
                emit helpUrlRequested("hwdesign/adhocconnection.html");
            }
            else
            {
                // inform others that nothing is currently selected
                emit clearItemSelection();
                emit helpUrlRequested("hwdesign/hwdesign.html");
            }
        }
        else
        {
            // Clear the selection.
            emit clearItemSelection();
            emit helpUrlRequested("hwdesign/hwdesign.html");
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createConnection()
    //-----------------------------------------------------------------------------
    GraphicsConnectionEx* HWDesignDiagramEx::createConnection(ConnectionEndpointEx* startPoint, ConnectionEndpointEx* endPoint)
    {
        QSharedPointer<AL_IPXACTModels::ConnectionRoute> route(new AL_IPXACTModels::ConnectionRoute(""));

        GraphicsConnectionEx* connection;

        if (startPoint->isAdHoc())
        {
            QSharedPointer<AL_IPXACTModels::AdHocConnection> adHocConnection(new AL_IPXACTModels::AdHocConnection(""));

            if (startPoint->isHierarchical())
            {
                QSharedPointer<AL_IPXACTModels::PortReference> startReference(new AL_IPXACTModels::PortReference(startPoint->getPort()->name()));
                adHocConnection->getExternalPortReferences()->append(startReference);
            }
            else
            {
                QSharedPointer<AL_IPXACTModels::PortReference> startReference(new AL_IPXACTModels::PortReference(startPoint->getPort()->name(),
                    startPoint->encompassingComp()->name()));
                adHocConnection->getInternalPortReferences()->append(startReference);
            }

            if (endPoint->isHierarchical())
            {
                QSharedPointer<AL_IPXACTModels::PortReference> endReference(new AL_IPXACTModels::PortReference(endPoint->name()));
                adHocConnection->getExternalPortReferences()->append(endReference);
            }
            else
            {
                QSharedPointer<AL_IPXACTModels::PortReference> endReference(new AL_IPXACTModels::PortReference(endPoint->name(),
                    endPoint->encompassingComp()->name()));
                adHocConnection->getInternalPortReferences()->append(endReference);
            }

            connection = new AdHocConnectionItemEx(startPoint, endPoint, adHocConnection, route, this);

            QString connectionName = connection->createDefaultName();
            adHocConnection->setName(connectionName);
            route->setName(connectionName);
            connection->setLineWidth(1);
        }
        else
        {
            QSharedPointer<AL_IPXACTModels::Interconnection> interconnection(new AL_IPXACTModels::Interconnection());

            if (startPoint->isHierarchical())
            {
                QSharedPointer<AL_IPXACTModels::HierInterface> startInterface(new AL_IPXACTModels::HierInterface(startPoint->name()));
                interconnection->getHierInterfaces()->append(startInterface);
            }
            else
            {
                QSharedPointer<AL_IPXACTModels::ActiveInterface> startInterface(
                    new AL_IPXACTModels::ActiveInterface(startPoint->encompassingComp()->name(), startPoint->name()));
                interconnection->setStartInterface(startInterface);
            }

            if (endPoint->isHierarchical())
            {
                QSharedPointer<AL_IPXACTModels::HierInterface> endInterface(new AL_IPXACTModels::HierInterface(endPoint->name()));
                interconnection->getHierInterfaces()->append(endInterface);
            }
            else
            {
                QSharedPointer<AL_IPXACTModels::ActiveInterface> endInterface(
                    new AL_IPXACTModels::ActiveInterface(endPoint->encompassingComp()->name(), endPoint->name()));
                if (startPoint->isHierarchical())
                {
                    interconnection->setStartInterface(endInterface);
                }
                else
                {
                    interconnection->getActiveInterfaces()->append(endInterface);
                }
            }

            connection = new HWConnectionEx(startPoint, endPoint, interconnection, route, this);

            QString connectionName = connection->createDefaultName();
            interconnection->setName(connectionName);
            route->setName(connectionName);
        }

        return connection;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createConnection()
    //-----------------------------------------------------------------------------
    GraphicsConnectionEx* HWDesignDiagramEx::createConnection(ConnectionEndpointEx* startPoint, QPointF const& endPoint)
    {
        if (startPoint->isAdHoc())
        {
            return new AdHocConnectionItemEx(startPoint->scenePos(), startPoint->getDirection(), endPoint,
                QVector2D(0.0f, 0.0f), this);
        }
        else
        {
            return new HWConnectionEx(startPoint->scenePos(), startPoint->getDirection(), endPoint,
                QVector2D(0.0f, 0.0f), this);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createAddCommandForConnection()
    //-----------------------------------------------------------------------------
    QSharedPointer<QUndoCommand> HWDesignDiagramEx::createAddCommandForConnection(GraphicsConnectionEx* connection)
    {
        // TODO New Design widget Command
        AdHocConnectionItemEx* adhocConnection = dynamic_cast<AdHocConnectionItemEx*>(connection);
        if (adhocConnection)
        {
            return QSharedPointer<QUndoCommand>(new AdHocConnectionAddCommandEx(this, adhocConnection, getDesign()));
        }

        HWConnectionEx* hwConnection = dynamic_cast<HWConnectionEx*>(connection);
        if (hwConnection)
        {
            QSharedPointer<QUndoCommand> connectionCommand(new ConnectionAddCommandEx(this, hwConnection, getDesign()));

            ConnectionEndpointEx* startPoint = connection->endpoint1();
            ConnectionEndpointEx* endPoint = connection->endpoint2();

            ConnectionEndpointEx* definedPoint = 0;
            ConnectionEndpointEx* draftPoint = 0;

            if (!startPoint->isTypeLocked())
            {
                draftPoint = startPoint;
            }
            else
            {
                definedPoint = startPoint;
            }

            if (!endPoint->isTypeLocked())
            {
                draftPoint = endPoint;
            }
            else
            {
                definedPoint = endPoint;
            }

            if (definedPoint && draftPoint && draftPoint->isHierarchical())
            {
                if (!copyDefinitions(definedPoint, draftPoint, hwConnection, connectionCommand.data()))
                {
                    connectionCommand->undo();
                    return QSharedPointer<QUndoCommand>(new QUndoCommand());
                }
            }

            QString con_name = connection->createDefaultName();

            QString con_start_port = connection->endpoint1()->name();
            QString con_end_port = connection->endpoint2()->name();

            QString con_start;
            QString con_end;

            QString command = "";
            QString command_start = "";
            QString command_end = "";

            bool isStartHaveTopIO;
            bool isEndHaveTopIO;

            QStringList con_name_split = con_name.split(con_start_port + "_to_" + con_end_port);

            if (con_name_split.size() < 2 || con_name_split.size() > 2)
            {
                con_name = connection->createDefaultName();
                QString con_temp_port = con_start_port;

                con_start_port = con_end_port;
                con_end_port = con_temp_port;

                con_name_split = con_name.split(con_start_port + "_to_" + con_end_port);

                if (con_name_split.size() < 2 || con_name_split.size() > 2)
                {
                    con_start_port = connection->endpoint1()->name();
                    con_end_port = connection->endpoint2()->name();
                    con_name = connection->createDefaultName();

                    con_name_split = con_name.split(con_start_port + "_to_");

                    if (con_name_split.size() < 2 || con_name_split.size() > 2)
                    {
                        QString message = "[ ERROR ] | Connect | Something is wrong while parsing connection.";
                        emit errorMessage(message);
                    }

                    else
                    {
                        con_start = con_name_split[0] + con_start_port;
                        con_end = con_name_split[1];

                        if (con_start == con_start_port)
                        {
                            command_start = "topio " + con_start_port;
                            isStartHaveTopIO = true;
                        }

                        else
                        {
                            command_start = con_start.remove("_" + con_start_port) + " " + con_start_port;
                            isStartHaveTopIO = false;
                        }

                        if (con_end == con_end_port)
                        {
                            command_end = "topio " + con_end_port;
                            isEndHaveTopIO = true;
                        }

                        else
                        {
                            command_end = con_end.remove("_" + con_end_port) + " " + con_end_port;
                            isEndHaveTopIO = false;
                        }
                    }
                }

                else
                {
                    con_start = con_name_split[0] + con_start_port;
                    con_end = con_end_port + con_name_split[1];

                    if (con_start == con_start_port)
                    {
                        command_start = "topio " + con_start_port;
                        isStartHaveTopIO = true;
                    }

                    else
                    {
                        command_start = con_start.remove("_" + con_start_port) + " " + con_start_port;
                        isStartHaveTopIO = false;
                    }

                    if (con_end == con_end_port)
                    {
                        command_end = "topio " + con_end_port;
                        isEndHaveTopIO = true;
                    }

                    else
                    {
                        command_end = con_end.remove(con_end_port + "_") + " " + con_end_port;
                        isEndHaveTopIO = false;
                    }
                }
            }

            else
            {
                con_start = con_name_split[0] + con_start_port;
                con_end = con_end_port + con_name_split[1];

                if (con_start == con_start_port)
                {
                    command_start = "topio " + con_start_port;
                    isStartHaveTopIO = true;
                }

                else
                {
                    command_start = con_start.remove("_" + con_start_port) + " " + con_start_port;
                    isStartHaveTopIO = false;
                }

                if (con_end == con_end_port)
                {
                    command_end = "topio " + con_end_port;
                    isEndHaveTopIO = true;
                }

                else
                {
                    command_end = con_end.remove(con_end_port + "_") + " " + con_end_port;
                    isEndHaveTopIO = false;
                }
            }

            if (isStartHaveTopIO == true && isEndHaveTopIO == false)
            {
                command = "connect " + designVLNV.getVendor() + " " + designVLNV.getLibrary() + " " + designVLNV.getName().remove(".design") + " " + designVLNV.getVersion() + " ioip " + command_start + " " + command_end;
                emit inputMessage(command);
            }

            else if (isStartHaveTopIO == false && isEndHaveTopIO == true)
            {
                command = "connect " + designVLNV.getVendor() + " " + designVLNV.getLibrary() + " " + designVLNV.getName().remove(".design") + " " + designVLNV.getVersion() + " ipio " + command_start + " " + command_end;
                emit inputMessage(command);
            }

            else if (isStartHaveTopIO == false && isEndHaveTopIO == false)
            {
                command = "connect " + designVLNV.getVendor() + " " + designVLNV.getLibrary() + " " + designVLNV.getName().remove(".design") + " " + designVLNV.getVersion() + " ipip " + command_start + " " + command_end;
                emit inputMessage(command);
            }

            else
            {
                QString message = "[ ERROR ] | Connect | Something is wrong on connect.";
                emit errorMessage(message);
            }

            return connectionCommand;
        }

        return QSharedPointer<QUndoCommand>(new QUndoCommand());
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::copyDefinitions()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagramEx::copyDefinitions(ConnectionEndpointEx* definedPoint, ConnectionEndpointEx* undefinedPoint,
        HWConnectionEx* definingConnection, QUndoCommand* parentCommand)
    {
        if (undefinedPoint->isHierarchical() && hasDefaultName(undefinedPoint))
        {
            copyInterfaceName(definedPoint, undefinedPoint, definingConnection, parentCommand);
        }

        copyMode(definedPoint, undefinedPoint, parentCommand);

        copyType(definedPoint, undefinedPoint, parentCommand);

        return copyPortsAndMapsForHierarchicalPoint(definedPoint, undefinedPoint, parentCommand);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::hasDefaultName()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagramEx::hasDefaultName(ConnectionEndpointEx const* connectionPoint) const
    {
        QRegularExpression defaultInterfaceName("bus(_\\d+)?");
        return defaultInterfaceName.match(connectionPoint->name()).hasMatch();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::copyInterfaceName()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::copyInterfaceName(ConnectionEndpointEx* sourceInterface,
        ConnectionEndpointEx* targetInterface, HWConnectionEx* definingConnection, QUndoCommand* parentCommand)
    {
        // TODO New Design widget Command
        QString previousName = targetInterface->name();

        QStringList reservedNames = getTopLevelInterfaceNames();
        QString interfaceName = generateUniqueName(sourceInterface->name(), reservedNames);

        QList<QSharedPointer<AL_IPXACTModels::HierInterface> > affectedInterfaces = findInterfacesByName(previousName, definingConnection->getInterconnection());

        QUndoCommand* nameCommand = new EndpointNameChangeCommandEx(targetInterface, interfaceName, affectedInterfaces,
            parentCommand);
        nameCommand->redo();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::findInterfacesByName()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<AL_IPXACTModels::HierInterface> > HWDesignDiagramEx::findInterfacesByName(QString const& previousName,
         QSharedPointer<AL_IPXACTModels::Interconnection> connection) const
    {
        QList<QSharedPointer<AL_IPXACTModels::HierInterface> > foundInterfaces;

        for (QSharedPointer<AL_IPXACTModels::HierInterface> designInterface : *connection->getHierInterfaces())
        {
            if (designInterface->getBusReference().compare(previousName) == 0)
            {
                foundInterfaces.append(designInterface);
            }
        }

        return foundInterfaces;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::copyMode()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::copyMode(ConnectionEndpointEx* sourceInterface, ConnectionEndpointEx* targetInterface,
        QUndoCommand* parentCommand)
    {
        // TODO New Design widget Command
        General::InterfaceMode selectedMode = targetInterface->getBusInterface()->getInterfaceMode();

        if (selectedMode == General::INTERFACE_MODE_COUNT)
        {
            General::InterfaceMode sourceMode = sourceInterface->getBusInterface()->getInterfaceMode();

            if (targetInterface->isHierarchical() || sourceInterface->isHierarchical())
            {
                selectedMode = sourceMode;
            }
            else
            {
                selectedMode = General::getCompatibleInterfaceMode(sourceMode);
            }
        }

        QUndoCommand* modeChangeCommand = new EndpointChangeCommandEx(targetInterface, selectedMode, parentCommand);
        modeChangeCommand->redo();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::copyType()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::copyType(ConnectionEndpointEx* definedPoint, ConnectionEndpointEx* draftPoint,
        QUndoCommand* parentCommand)
    {
        // TODO New Design widget Command
        VLNV busVLNV = definedPoint->getBusInterface()->getBusType();

        QString activeView = getActiveViewForEndPoint(definedPoint);

        VLNV absVLNV;
        if (definedPoint && definedPoint->getBusInterface() &&
            definedPoint->getBusInterface()->getAbstractionContainingView(activeView))
        {
            QSharedPointer<AL_IPXACTModels::AbstractionType> sourceAbstraction =
                definedPoint->getBusInterface()->getAbstractionContainingView(activeView);
            if (sourceAbstraction)
            {
                absVLNV = *sourceAbstraction->getAbstractionRef().data();
            }
        }

        QUndoCommand* typeChangeCommand =
            new EndPointTypesCommandEx(draftPoint, busVLNV, absVLNV, activeView, parentCommand);
        typeChangeCommand->redo();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::copyPortsAndMapsForHierarchicalPoint()
    // Changed: 14.09.2026 — ShowSelect Copy / Cancel only (drop Manual Setup).
    // Changed: 14.09.2026 — Metro ShowSelect (Copy / Manual Setup / Cancel), not QMessageBox.
    //-----------------------------------------------------------------------------
    bool HWDesignDiagramEx::copyPortsAndMapsForHierarchicalPoint(ConnectionEndpointEx* sourcePoint,
        ConnectionEndpointEx* targetPoint, QUndoCommand* parentCommand)
    {
        targetPoint->setSelectionHighlight(true);
        EMessageDialogResult const choice = MetroMessageDialog::ShowSelect(
            getParent(),
            tr("Do you want to auto-copy the port maps or perform a manual setup using the existing ports instead?"),
            tr("Copy copies port maps onto the TOP IO."),
            QStringList{ tr("Copy") },
            tr("Cancel"));
        targetPoint->setSelectionHighlight(false);

        bool setupDone = false;
        if (choice == EMessageDialogResult::Affirmative)
        {
            copyPortMapsAndPhysicalPorts(sourcePoint->getOwnerComponent(), sourcePoint->getBusInterface(),
                sourcePoint->encompassingComp(), targetPoint, parentCommand);
            setupDone = true;
        }

        return setupDone;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceItem::copyPortMapsAndPhysicalPorts()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::copyPortMapsAndPhysicalPorts(QSharedPointer<AL_IPXACTModels::Component> sourceComponent,
        QSharedPointer<AL_IPXACTModels::BusInterface> sourceInterface, ComponentItemEx* sourceInstanceItem, ConnectionEndpointEx* target,
        QUndoCommand* parentCommand)
    {
        // TODO New Design widget Command
        QString sourceView;
        if (!sourceInstanceItem)
        {
            sourceView = getTopView();
        }
        else
        {
            sourceView = getActiveViewOf(sourceInstanceItem);
        }

        QSharedPointer<AL_IPXACTModels::AbstractionType> sourceAbstraction = sourceInterface->getAbstractionContainingView(sourceView);

        if (!sourceAbstraction || (sourceAbstraction && !sourceAbstraction->getAbstractionRef()))
        {
           return;
        }

        VLNV abstractionVLNV = *sourceAbstraction->getAbstractionRef().data();
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> absDef =
            getDesignInterface()->getModelReadOnly(abstractionVLNV).staticCast<AL_IPXACTModels::AbstractionDefinition const>();

        diagramResolver_->setContext(sourceComponent);

        General::InterfaceMode mode = target->getBusInterface()->getInterfaceMode();
        QStringList reservedNames = target->getOwnerComponent()->getPortNames();

        QUndoCommand* copyCommand = new QUndoCommand(parentCommand);

        QMap<QString, QString> nameTranslations;
        QList< QSharedPointer<AL_IPXACTModels::PortMap> > newPortMaps;
        for (QSharedPointer<AL_IPXACTModels::PortMap> portMap : *sourceAbstraction->getPortMaps())
        {
            if (portMap->getPhysicalPort() && portMap->getLogicalPort())
            {
                QString logicalName = portMap->getLogicalPort()->name_;
                QString physicalName = portMap->getPhysicalPort()->name_;

                if (!nameTranslations.contains(physicalName) && sourceComponent->hasPort(physicalName))
                {
                    QSharedPointer<AL_IPXACTModels::Port> sourcePort = sourceComponent->getPort(physicalName);

                    AL_IPXACTModels::DirectionTypes::Direction directionOverride = sourcePort->getDirection();
                    if (absDef && absDef->hasPort(logicalName, mode))
                    {
                        directionOverride = absDef->getPortDirection(logicalName, mode, target->getBusInterface()->getSystem());
                    }

                    QSharedPointer<AL_IPXACTModels::Port> clonePort = createConnectingPhysicalPort(sourcePort, directionOverride, reservedNames);
                    nameTranslations.insert(physicalName, clonePort->name());

                    QUndoCommand* portCopyCommand = new AddPhysicalPortCommandEx(target->getOwnerComponent(), clonePort, copyCommand);
                    portCopyCommand->redo();
                }

                QSharedPointer<AL_IPXACTModels::PortMap> cloneMap(new AL_IPXACTModels::PortMap(*portMap));
                cloneMap->getPhysicalPort()->name_ = nameTranslations.value(physicalName);

                QSharedPointer<AL_IPXACTModels::PartSelect> clonePart = cloneMap->getPhysicalPort()->partSelect_;
                if (clonePart)
                {
                    clonePart->setLeftRange(diagramResolver_->parseToConstant(clonePart->getLeftRange()));
                    clonePart->setRightRange(diagramResolver_->parseToConstant(clonePart->getRightRange()));
                }

                QSharedPointer<AL_IPXACTModels::Range> logicalRange = cloneMap->getLogicalPort()->range_;
                if (logicalRange)
                {
                    logicalRange->setLeft(diagramResolver_->parseToConstant(logicalRange->getLeft()));
                    logicalRange->setRight(diagramResolver_->parseToConstant(logicalRange->getRight()));
                }

                cloneMap->setLogicalTieOff(diagramResolver_->parseToConstant(portMap->getLogicalTieOff()));

                newPortMaps.append(cloneMap);
            }
        }

        QUndoCommand* portMapCreationCommand = new EndPointPortMapCommandEx(target, newPortMaps, copyCommand);
        portMapCreationCommand->redo();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createConnectingPhysicalPort()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Port> HWDesignDiagramEx::createConnectingPhysicalPort(QSharedPointer<AL_IPXACTModels::Port> sourcePort,
        AL_IPXACTModels::DirectionTypes::Direction portDirection, QStringList const& reservedNames)
    {
        QSharedPointer<AL_IPXACTModels::Port> connectingPort(new AL_IPXACTModels::Port(*sourcePort));

        QString newPortName = sourcePort->name();
        QRegularExpression directionalEnd("_((i)|(in)|(o)|(out)|(inout))$");
        if (sourcePort->getDirection() != portDirection && directionalEnd.match(newPortName).hasMatch())
        {
            newPortName.remove(directionalEnd);
            newPortName.append('_');
            newPortName.append(AL_IPXACTModels::DirectionTypes::direction2Str(portDirection));
        }

        newPortName = generateUniqueName(newPortName, reservedNames);
        connectingPort->setName(newPortName);

        connectingPort->setDirection(portDirection);

        connectingPort->setLeftBound(diagramResolver_->parseToConstant(sourcePort->getLeftBound()));
        connectingPort->setRightBound(diagramResolver_->parseToConstant(sourcePort->getRightBound()));

        connectingPort->setDefaultValue(diagramResolver_->parseToConstant(sourcePort->getDefaultValue()));

        connectingPort->setArrayLeft(diagramResolver_->parseToConstant(sourcePort->getArrayLeft()));
        connectingPort->setArrayRight(diagramResolver_->parseToConstant(sourcePort->getArrayRight()));

        return connectingPort;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createPortMapsManually()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagramEx::createPortMapsManually(ConnectionEndpointEx* sourcePoint, ConnectionEndpointEx* targetPoint,
        QUndoCommand* parentCommand)
    {
        PortmapDialog dialog(getDesignInterface(), targetPoint->getOwnerComponent(),
            targetPoint->getBusInterface(), sourcePoint->getBusInterface(), getParent());

        int accepted = dialog.exec() == QDialog::Accepted;

        // TODO New Design widget Command
        QList<QSharedPointer<AL_IPXACTModels::PortMap> > newMaps = *targetPoint->getBusInterface()->getAllPortMaps();
        sourcePoint->getBusInterface()->clearAllPortMaps();

        new EndPointPortMapCommandEx(targetPoint, newMaps, parentCommand);

        return accepted;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::addTopLevelInterface()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::addTopLevelInterface(QPointF const& pos)
    {
        Q_UNUSED(pos);

        if (topIoItem_ == 0)
        {
            if (getDesign())
            {
                getDesign()->ensureTopIoSchematic();
                createTopIoItem(getDesign());
            }
        }

        if (topIoItem_ == 0)
        {
            return;
        }

        QStringList reservedNames = getTopLevelInterfaceNames();
        QString draftInterfaceName = generateUniqueName("bus", reservedNames);

        QSharedPointer<AL_IPXACTModels::BusInterface> busIf(new AL_IPXACTModels::BusInterface());
        busIf->setName(draftInterfaceName);
        busIf->setInterfaceMode(General::INTERFACE_MODE_COUNT);

        // Top-level interface graphics metadata.
        QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> dataGroup =
            findOrCreateInterfaceExtensionGroup(getDesign(), busIf->name());

        HierarchicalBusInterfaceItemEx* topInterface =
            new HierarchicalBusInterfaceItemEx(
                getEditedComponent(),
                busIf,
                dataGroup,
                getLibraryInterface());

        topInterface->setTemporary(true);

        // Top-level Bus Interface is owned by edited component.
        getEditedComponent()->getBusInterfaces()->append(busIf);

        topIoItem_->addBusInterface(topInterface);
        topIoItem_->layoutBusInterfaces();

        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::draftAt()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::draftAt(QPointF const& clickedPosition)
    {
        QList<QGraphicsItem*> itemList = items(clickedPosition);
        QGraphicsItem* clickedItem = 0;

        if (!itemList.empty())
        {
            clickedItem = itemList.front();
        }

        // 1) Existing component clicked -> add draft interface into that component.
        if (clickedItem != 0 && clickedItem->type() == HWComponentItemEx::Type)
        {
            HWComponentItemEx* component = static_cast<HWComponentItemEx*>(clickedItem);
            addDraftComponentInterface(component, clickedPosition);
            return;
        }

        // 2) Top I/O clicked -> add top-level interface.
        if (clickedItem != 0 && clickedItem->type() == TopIoItemEx::Type)
        {
            addTopLevelInterface(clickedPosition);
            return;
        }

        // 3) Empty scene or anything else -> create draft component.
        addDraftComponentInstance(clickedPosition);
    }
    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::addDraftComponentInstance()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::addDraftComponentInstance(QPointF const& position)
    {
        QString name = createInstanceName("instance");

        QSharedPointer<AL_IPXACTModels::Component> comp(new AL_IPXACTModels::Component());
        comp->setVlnv(VLNV());
        comp->setImplementation(getEditedComponent()->getImplementation());

        QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance(new AL_IPXACTModels::ComponentInstance());
        componentInstance->setInstanceName(name);

        QPointF snappedPosition = snapPointToGrid(position);

        HWComponentItemEx* diagComp =
            new HWComponentItemEx(getDesignInterface(), getLibraryInterface(), componentInstance, comp);

        // Changed: 24.10.2026 — Snapshot bus interface names before later edits.
        SetInstanceBusInterfaceSnapshot(comp);

        upsertComponentSchematic(
            componentInstance,
            name,
            snappedPosition,
            diagComp->itemSize());

        diagComp->setDraft();
        diagComp->setPos(snappedPosition);

        addItem(diagComp);

        connect(diagComp, SIGNAL(geometryPersistenceRequested(ComponentItemEx*)),
            this, SLOT(onComponentGeometryPersistenceRequested(ComponentItemEx*)),
            Qt::UniqueConnection);

        onComponentInstanceAdded(diagComp);

        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::addDraftComponentInterface()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::addDraftComponentInterface(HWComponentItemEx* targetComponent, QPointF const& position)
    {
        if (targetComponent == 0)
        {
            return;
        }

            // 클릭한 scene 좌표를 component local 좌표로 변환해서
            // 어느 쪽(좌/우)에 붙일지 기존 addPort() 로직에 맡긴다.
        targetComponent->addPort(position);

        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::replace()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::replace(ComponentItemEx* destComp, ComponentItemEx* sourceComp)
    {
        // TODO New Design widget Command
        HWComponentItemEx* destHWComponent = qgraphicsitem_cast<HWComponentItemEx*>(destComp);
        HWComponentItemEx* sourceHWComponent = qgraphicsitem_cast<HWComponentItemEx*>(sourceComp);

        if (destHWComponent && sourceHWComponent)
        {
            QSharedPointer<ReplaceComponentCommandEx> cmd(
                new ReplaceComponentCommandEx(destHWComponent, sourceHWComponent, this));

            connect(cmd.data(), SIGNAL(componentInstantiated(ComponentItemEx*)),
                this, SIGNAL(componentInstantiated(ComponentItemEx*)), Qt::UniqueConnection);
            connect(cmd.data(), SIGNAL(componentInstanceRemoved(ComponentItemEx*)),
                this, SIGNAL(componentInstanceRemoved(ComponentItemEx*)), Qt::UniqueConnection);

            getEditProvider()->addCommand(cmd);
            cmd->redo();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createComponentItem()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::createComponentItem(QSharedPointer<AL_IPXACTModels::ComponentInstance> instance, QSharedPointer<AL_IPXACTModels::Design> design)
    {
        QSharedPointer<AL_IPXACTModels::Component> component;

        AL_KactusAPI::LibraryInterface* libraryInterface = getInterface(*instance->getComponentRef().data());

        if (!instance->isDraft())
        {
            component = libraryInterface->getModel(*instance->getComponentRef()).dynamicCast<AL_IPXACTModels::Component>();

            if (!component && instance->getComponentRef()->isValid())
            {
            }
        }

        if (!component)
        {
            component = QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component(*instance->getComponentRef()));
            component->setImplementation(AL_IPXACTModels::KactusAttribute::HW);
        }

        HWComponentItemEx* item =
            new HWComponentItemEx(getDesignInterface(), getLibraryInterface(), instance, component);

        // Changed: 24.10.2026 — Snapshot bus interface names loaded with the instance.
        SetInstanceBusInterfaceSnapshot(component);

        addItem(item);

        QPointF resolvedPos = resolveInitialComponentPos(instance, design);
        QSizeF resolvedSize = resolveInitialComponentSize(instance, design);

        QPointF constrainedPos =
            constrainItemScenePosition(item, resolvedPos, resolvedSize);

        // Ensure schematic exists using schematic-first policy.
        design->ensureComponentSchematic(instance->getInstanceName(), constrainedPos, resolvedSize);

        item->setPos(constrainedPos);

        bringComponentToFront(item);

        connect(item, SIGNAL(geometryPersistenceRequested(ComponentItemEx*)),
            this, SLOT(onComponentGeometryPersistenceRequested(ComponentItemEx*)),
            Qt::UniqueConnection);

        // Initial write-back to normalize size/position into schematic.
        persistComponentSchematic(item);

        onComponentInstanceAdded(item);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::findOrCreateRouteForInterconnection()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::ConnectionRoute> HWDesignDiagramEx::findOrCreateRouteForInterconnection(QString const& interconnectionName)
    {
        for (QSharedPointer<AL_IPXACTModels::ConnectionRoute> knownRoute : getDesign()->getRoutes())
        {
            if (knownRoute->name() == interconnectionName)
            {
                return knownRoute;
            }
        }

        QSharedPointer<AL_IPXACTModels::ConnectionRoute> route(new AL_IPXACTModels::ConnectionRoute(interconnectionName));
        getDesign()->addRoute(route);
        return route;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::findOrCreateMissingInterface()
    //-----------------------------------------------------------------------------
    ConnectionEndpointEx* HWDesignDiagramEx::findOrCreateMissingInterface(HWComponentItemEx* componentItem,
        QString const& componentRef, QString const& busRef, QSharedPointer<AL_IPXACTModels::Design> design)
    {
        ConnectionEndpointEx* interfaceItem = componentItem->getBusPort(busRef);

        if (!interfaceItem)
        {
    //        emit errorMessage(tr("Bus interface %1 was not found in the component %2").arg(busRef, componentRef));
            interfaceItem = createMissingBusInterface(busRef, componentItem, design);
        }

        return interfaceItem;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createMissingBusInterface()
    //-----------------------------------------------------------------------------
    ActiveBusInterfaceItemEx* HWDesignDiagramEx::createMissingBusInterface(QString const& interfaceName,
        HWComponentItemEx* containingComponent, QSharedPointer<AL_IPXACTModels::Design> design)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf(new AL_IPXACTModels::BusInterface());
        busIf->setName(interfaceName);

        ActiveBusInterfaceItemEx* missingInterface =
            new ActiveBusInterfaceItemEx(busIf, getDesignInterface(), containingComponent);
        missingInterface->setTemporary(true);
        containingComponent->addPort(missingInterface);

        for (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance : *design->getComponentInstances())
        {
            if (instance->getInstanceName() == containingComponent->name())
            {
                missingInterface->setPos(instance->getBusInterfacePositions().value(interfaceName));
                containingComponent->onMovePort(missingInterface);
                return missingInterface;
            }
        }

        return missingInterface;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createInterconnection()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::createInterconnection(QSharedPointer<AL_IPXACTModels::Interconnection> interconnection,
        QSharedPointer<AL_IPXACTModels::Design> design)
    {
        if (!interconnection->getHierInterfaces()->isEmpty())
        {
            createHierarchicalConnection(interconnection, design);
        }

        if (!interconnection->getActiveInterfaces()->isEmpty())
        {
            createInterconnectionBetweenComponents(interconnection, design);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createInterconnectionBetweenComponents()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::createInterconnectionBetweenComponents(QSharedPointer<AL_IPXACTModels::Interconnection> interconnection,
        QSharedPointer<AL_IPXACTModels::Design> design)
    {
        QSharedPointer<AL_IPXACTModels::ActiveInterface> startInterface = interconnection->getStartInterface();
        QString startComponentRef = startInterface->getComponentReference();
        HWComponentItemEx* startComponent = getComponentItem(startComponentRef);
        if (!startComponent)
        {
    //        emit errorMessage(tr("Component %1 was not found in the design").arg(startComponentRef));
            return;
        }

        QSharedPointer<AL_IPXACTModels::ActiveInterface> endInterface = interconnection->getActiveInterfaces()->first();
        QString endComponentRef = endInterface->getComponentReference();
        HWComponentItemEx* endComponent = getComponentItem(endComponentRef);
        if (!endComponent)
        {
    //        emit errorMessage(tr("Component %1 was not found in the design").arg(endComponentRef));
            return;
        }

        // Find the referenced ports.
        ConnectionEndpointEx* startPort = findOrCreateMissingInterface(startComponent,
            startInterface->getComponentReference(), startInterface->getBusReference(), design);
        ConnectionEndpointEx* endPort = findOrCreateMissingInterface(endComponent,
            endComponentRef, endInterface->getBusReference(), design);

        QSharedPointer<AL_IPXACTModels::ConnectionRoute> route = findOrCreateRouteForInterconnection(interconnection->name());

        if (route->isOffpage())
        {
            startPort = startPort->getOffPageConnector();
            endPort = endPort->getOffPageConnector();
        }

        HWConnectionEx* connectionItem = new HWConnectionEx(startPort, endPort, interconnection, route, this);
        addItem(connectionItem);

        startPort->onConnect(endPort);
        endPort->onConnect(startPort);

        connectionItem->validate();

        startPort->addConnection(connectionItem);
        endPort->addConnection(connectionItem);

        if (route->isOffpage())
        {
            connectionItem->hide();
        }

        connectionItem->updatePosition();

        connect(connectionItem, SIGNAL(errorMessage(QString const&)), this, SIGNAL(errorMessage(QString const&)));
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createHierarchicalConnection()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::createHierarchicalConnection(QSharedPointer<AL_IPXACTModels::Interconnection> connection,
        QSharedPointer<AL_IPXACTModels::Design> design)
    {
        if (!connection)
        {
            return;
        }

        //--------------------------------------------------------------------------
        // 1) Hierarchical interface 찾기
        //
        // Interconnection 은 hierarchical connection 인 경우
        // - hierInterfaces() 에 top-level interface 가 들어 있고
        // - startInterface() 또는 activeInterfaces() 쪽에 component endpoint 가 들어 있음
        //--------------------------------------------------------------------------
        if (connection->getHierInterfaces()->isEmpty())
        {
            return;
        }

        QSharedPointer<AL_IPXACTModels::HierInterface> hierInterfaceRef = connection->getHierInterfaces()->first();
        if (!hierInterfaceRef)
        {
            return;
        }

        //--------------------------------------------------------------------------
        // 2) Top-level interface endpoint 찾기 또는 생성
        //--------------------------------------------------------------------------
        ConnectionEndpointEx* hierarchicalInterface =
            findOrCreateHierarchicalInterface(hierInterfaceRef->getBusReference());

        if (hierarchicalInterface == 0)
        {
            return;
        }

        // Top I/O 안으로 귀속 보장
        if (topIoItem_ != 0 && hierarchicalInterface->parentItem() != topIoItem_)
        {
            hierarchicalInterface->setParentItem(topIoItem_);
            topIoItem_->layoutBusInterfaces();
        }
        else if (hierarchicalInterface->scene() == 0)
        {
            addItem(hierarchicalInterface);
        }

        //--------------------------------------------------------------------------
        // 3) 반대편 active interface(endpoint on component) 찾기
        //    hierarchical connection 은 보통
        //    - startInterface() 가 active 이거나
        //    - activeInterfaces().first() 가 active 이다.
        //--------------------------------------------------------------------------
        QSharedPointer<AL_IPXACTModels::ActiveInterface> activeInterface;

        if (connection->getStartInterface())
        {
            activeInterface = connection->getStartInterface();
        }
        else if (!connection->getActiveInterfaces()->isEmpty())
        {
            activeInterface = connection->getActiveInterfaces()->first();
        }

        if (!activeInterface)
        {
            return;
        }

        QString componentRef = activeInterface->getComponentReference();
        HWComponentItemEx* componentItem = getComponentItem(componentRef);
        if (componentItem == 0)
        {
            return;
        }

        ConnectionEndpointEx* componentPort =
            findOrCreateMissingInterface(componentItem,
                                         componentRef,
                                         activeInterface->getBusReference(),
                                         design);

        if (componentPort == 0)
        {
            return;
        }

        //--------------------------------------------------------------------------
        // 4) route 찾기/생성
        //--------------------------------------------------------------------------
        QSharedPointer<AL_IPXACTModels::ConnectionRoute> route =
            findOrCreateRouteForInterconnection(connection->name());

        //--------------------------------------------------------------------------
        // 5) endpoint 방향 결정
        //
        // 기존 createInterconnectionBetweenComponents() 와 동일하게,
        // offpage route 인 경우 connector 로 치환한다.
        //--------------------------------------------------------------------------
        ConnectionEndpointEx* startPort = hierarchicalInterface;
        ConnectionEndpointEx* endPort = componentPort;

        if (route->isOffpage())
        {
            startPort = startPort->getOffPageConnector();
            endPort = endPort->getOffPageConnector();
        }

        //--------------------------------------------------------------------------
        // 6) connection item 생성 및 scene 추가
        //--------------------------------------------------------------------------
        HWConnectionEx* connectionItem =
            new HWConnectionEx(startPort, endPort, connection, route, this);

        addItem(connectionItem);

        startPort->onConnect(endPort);
        endPort->onConnect(startPort);

        connectionItem->validate();

        startPort->addConnection(connectionItem);
        endPort->addConnection(connectionItem);

        if (route->isOffpage())
        {
            connectionItem->hide();
        }

        connectionItem->updatePosition();

        connect(connectionItem,
                SIGNAL(errorMessage(QString const&)),
                this,
                SIGNAL(errorMessage(QString const&)));
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createHierarchicalConnection()
    //-----------------------------------------------------------------------------
    //void HWDesignDiagramEx::createHierarchicalConnection(QSharedPointer<Interconnection> connection,
    //    QSharedPointer<Design> design)
    //{
    //    QSharedPointer<ActiveInterface> startInterface = connection->getStartInterface();

    //    QString startComponentRef = startInterface->getComponentReference();
    //    HWComponentItemEx* startComponent = getComponentItem(startComponentRef);
    //    if (!startComponent)
    //    {
    ////        emit errorMessage(tr("Component %1 was not found in the design").arg(startComponentRef));
    //        return;
    //    }

    //    QSharedPointer<HierInterface> hierInterface = connection->getHierInterfaces()->first();
    //    ConnectionEndpointEx* hierarchicalInterface = findOrCreateHierarchicalInterface(hierInterface->getBusReference());
    //    Q_ASSERT(hierarchicalInterface != 0);

    //    // Check if the interface item is already assigned to a column.
    //    GraphicsColumn* column = getLayout()->findColumnAt(hierarchicalInterface->scenePos());
    //    if (column != 0)
    //    {
    //        column->addItem(hierarchicalInterface);
    //    }
    //    else
    //    {
    //        getLayout()->addItem(hierarchicalInterface);
    //    }

    //    // Find the component where the hierarchical connection is connected.
    //    HWComponentItemEx *comp = getComponentItem(startInterface->getComponentReference());
    //    if (!comp)
    //    {
    ////        emit errorMessage(tr("Component %1 was not found in the top-design").arg(
    ////            startInterface->getComponentReference()));
    //        return;
    //    }

    //    // Find the port of the component.
    //    ConnectionEndpointEx* componentPort = findOrCreateMissingInterface(comp, startInterface->getComponentReference(),
    //        startInterface->getBusReference(), design);

    //    QSharedPointer<ConnectionRoute> route = findOrCreateRouteForInterconnection(connection->name());

    //    if (route->isOffpage())
    //    {
    //        componentPort = componentPort->getOffPageConnector();
    //        hierarchicalInterface = hierarchicalInterface->getOffPageConnector();
    //    }

    //    HWConnectionEx* connectionItem = new HWConnectionEx(componentPort, hierarchicalInterface, connection, route, this);
    //    if (route->isOffpage())
    //    {
    //        connectionItem->hide();
    //    }

    //    componentPort->onConnect(hierarchicalInterface);
    //    hierarchicalInterface->onConnect(componentPort);

    //    connectionItem->validate();

    //    componentPort->addConnection(connectionItem);
    //    hierarchicalInterface->addConnection(connectionItem);

    //    connect(connectionItem, SIGNAL(errorMessage(QString const&)), this, SIGNAL(errorMessage(QString const&)));

    //    addItem(connectionItem);
    //    connectionItem->updatePosition();
    //}

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::findOrCreateHierarchicalInterface()
    //-----------------------------------------------------------------------------
    ConnectionEndpointEx* HWDesignDiagramEx::findOrCreateHierarchicalInterface(QString const& busRef)
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf = getEditedComponent()->getBusInterface(busRef);

        // if the bus interface was not found
        if (busIf != 0)
        {
            // Find the corresponding diagram interface.
            for (QGraphicsItem* item : items())
            {
                if (item->type() == HierarchicalBusInterfaceItemEx::Type &&
                    qgraphicsitem_cast<HierarchicalBusInterfaceItemEx*>(item)->getBusInterface() == busIf)
                {
                    return qgraphicsitem_cast<HierarchicalBusInterfaceItemEx*>(item);
                }
            }
        }
        else
        {
    //        emit errorMessage(tr("Bus interface %1 was not found in the top-component").arg(busRef));

            // Create a dummy interface which is marked as invalid.
            busIf = QSharedPointer<AL_IPXACTModels::BusInterface>(new AL_IPXACTModels::BusInterface());
            busIf->setName(busRef);

            QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> dataGroup(new AL_IPXACTModels::InterfaceGraphicsData(busIf->name()));
            getDesign()->getVendorExtensions()->append(dataGroup);

            ConnectionEndpointEx* hierarchicalInterface =
                new HierarchicalBusInterfaceItemEx(getEditedComponent(), busIf, dataGroup, 0);
            hierarchicalInterface->setTemporary(true);
            hierarchicalInterface->updateInterface();

            return hierarchicalInterface;
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createHierachicalAdHocPorts()
    //-----------------------------------------------------------------------------
    //void HWDesignDiagramEx::createHierachicalAdHocPorts(QSharedPointer<Design> design)
    //{
    //    QSharedPointer<VendorExtension> adHocPortPositions = design->getAdHocPortPositions();
    //    QSharedPointer<Kactus2Group> adhocGroup = adHocPortPositions.dynamicCast<Kactus2Group>();

    //    QStringList visiblePortNames;

    //    if (adhocGroup.isNull())
    //	{
    //		adhocGroup = QSharedPointer<Kactus2Group>(new Kactus2Group("kactus2:adHocVisibilities"));
    //		design->getVendorExtensions()->append(adhocGroup);
    //	}

    //    for (QSharedPointer<VendorExtension> positionExtension : adhocGroup->getByType("kactus2:adHocVisible"))
    //    {
    //        QSharedPointer<Kactus2Placeholder> adHocExtension = positionExtension.dynamicCast<Kactus2Placeholder>();
    //        QString portName = adHocExtension->getAttributeValue("portName");

    //        QSharedPointer<Port> adHocPort = getEditedComponent()->getPort(portName);

    //        HierarchicalPortItemEx* adHocIf;

    //        if (adHocPort)
    //        {
    //            adHocIf = new HierarchicalPortItemEx(getEditedComponent(), adHocPort, adHocExtension, 0);
    //            visiblePortNames.append(portName);
    //        }
    //        else
    //        {
    //            adHocIf = createMissingHierarchicalAdHocPort(portName, adHocExtension, 0);
    //        }

    //        // Add the ad-hoc interface to the first column where it is allowed to be placed.
    //        GraphicsColumn* column = getLayout()->findColumnAt(adHocIf->scenePos());
    //        if (column != 0 && column->isItemAllowed(adHocIf))
    //        {
    //            column->addItem(adHocIf, true);
    //        }
    //        else
    //        {
    //            getLayout()->addItem(adHocIf);
    //        }
    //    }

    //    for (QSharedPointer<Port> adhocPort : *getEditedComponent()->getPorts())
    //    {
    //        if (adhocPort->isAdHocVisible() && !visiblePortNames.contains(adhocPort->name()))
    //        {
    //            QSharedPointer<Kactus2Placeholder> positionPlaceHolder(new Kactus2Placeholder("kactus2:adHocVisible"));
    //            positionPlaceHolder->setAttribute("portName", adhocPort->name());

    //            adhocGroup->addToGroup(positionPlaceHolder);

    //            HierarchicalPortItemEx* adhocInterface
    //                (new HierarchicalPortItemEx(getEditedComponent(), adhocPort, positionPlaceHolder, 0));

    //            getLayout()->addItem(adhocInterface);
    //        }
    //    }
    //}

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createHierachicalAdHocPorts()
    //-----------------------------------------------------------------------------
    //void HWDesignDiagramEx::createHierachicalAdHocPorts(QSharedPointer<Design> design)
    //{
    //    QMap<QString, QPointF> adHocPositions = design->getAdHocPortPositions();

    //    QMapIterator<QString, QPointF> positionIterator(adHocPositions);
    //    while (positionIterator.hasNext())
    //    {
    //        positionIterator.next();

    //        QString portName = positionIterator.key();
    //        HierarchicalPortItemEx* adHocIf = getDiagramAdHocPort(portName);

    //        if (adHocIf == 0)
    //        {
    //            QSharedPointer<Port> adhocPort = getEditedComponent()->getPort(portName);
    //            if (!adhocPort)
    //            {
    //                adhocPort = QSharedPointer<Port>(new Port(portName));
    //            }

    //            adHocIf = new HierarchicalPortItemEx(adhocPort, design->getAdHocPortPositions(), getLibraryInterface());

    //            if (topIoItem_ != 0)
    //            {
    //                topIoItem_->addBusInterface(adHocIf);
    //            }
    //            else
    //            {
    //                addItem(adHocIf);
    //            }
    //        }
    //    }

    //    if (topIoItem_ != 0)
    //    {
    //        topIoItem_->layoutBusInterfaces();
    //    }
    //}

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createHierachicalAdHocPorts()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::createHierachicalAdHocPorts(QSharedPointer<AL_IPXACTModels::Design> design)
    {
        if (!design)
        {
            return;
        }

        QMap<QString, bool> adHocVisibilities = design->getPortAdHocVisibilities();

        QMapIterator<QString, bool> visibilityIterator(adHocVisibilities);
        while (visibilityIterator.hasNext())
        {
            visibilityIterator.next();

            QString portName = visibilityIterator.key();
            bool visible = visibilityIterator.value();

            if (!visible)
            {
                continue;
            }

            HierarchicalPortItemEx* adHocIf =
                dynamic_cast<HierarchicalPortItemEx*>(getDiagramAdHocPort(portName));

            if (adHocIf == 0)
            {
                QSharedPointer<AL_IPXACTModels::Port> adhocPort = getEditedComponent()->getPort(portName);
                if (!adhocPort)
                {
                    adhocPort = QSharedPointer<AL_IPXACTModels::Port>(new AL_IPXACTModels::Port(portName));
                }

                QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> positionExtension =
                    findAdHocPortPositionExtension(design, portName);

                adHocIf = new HierarchicalPortItemEx(
                    getEditedComponent(),
                    adhocPort,
                    positionExtension,
                    0);

                if (topIoItem_ != 0)
                {
                    topIoItem_->addBusInterface(adHocIf);
                }
                else
                {
                    addItem(adHocIf);
                }
            }
        }

        if (topIoItem_ != 0)
        {
            topIoItem_->layoutBusInterfaces();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagram::createMissingHierarchicalAdHocPort()
    //-----------------------------------------------------------------------------
    HierarchicalPortItemEx* HWDesignDiagramEx::createMissingHierarchicalAdHocPort(QString const& portName,
        QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> adHocExtension, QGraphicsItem* parentItem)
    {
        QSharedPointer<AL_IPXACTModels::Port> missingPort (new AL_IPXACTModels::Port(portName));

        HierarchicalPortItemEx* missingInterface =
            new HierarchicalPortItemEx(getEditedComponent(), missingPort, adHocExtension, parentItem);

        return missingInterface;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createAdHocConnection()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::createAdHocConnection(QSharedPointer<AL_IPXACTModels::AdHocConnection> adHocConnection)
    {
        if (!adHocConnection->getTiedValue().isEmpty())
        {
            createAdHocTieOffConnection(adHocConnection);
            return;
        }

        // Convert one-to-many internal connections to one-to-one connections.
        if (adHocConnection->getExternalPortReferences()->isEmpty() &&
            !adHocConnection->getInternalPortReferences()->isEmpty())
        {
            QSharedPointer<AL_IPXACTModels::PortReference> primaryPort = adHocConnection->getInternalPortReferences()->at(0);


            HWConnectionEndPointEx* primaryPortItem = findAdhocPort(primaryPort);

            if (primaryPortItem == nullptr)
            {
                return;
            }

            if (adHocConnection->isOffPage())
            {
                primaryPortItem = static_cast<HWConnectionEndPointEx*>(primaryPortItem->getOffPageConnector());
            }

            for (int i = 1; i < adHocConnection->getInternalPortReferences()->size(); ++i)
            {
                QSharedPointer<AL_IPXACTModels::PortReference> secondaryPort = adHocConnection->getInternalPortReferences()->at(i);
                createConnectionForAdHocPorts(adHocConnection, secondaryPort, primaryPortItem);
            }
        }

        const int EXTERNAL_PORT_COUNT = adHocConnection->getExternalPortReferences()->count();
        for (int i = 0; i < EXTERNAL_PORT_COUNT; i++)
        {
            QSharedPointer<AL_IPXACTModels::PortReference> externalPort = adHocConnection->getExternalPortReferences()->at(i);

            if (!getEditedComponent()->hasPort(externalPort->getPortRef()))
            {
    //            emit errorMessage(tr("Port %1 was not found in the top-level component").arg(
    //                externalPort->getPortRef()));
                continue;
            }

            setPortAdHocVisible(externalPort->getPortRef(), true);
            ConnectionEndpointEx* topPortItem = getDiagramAdHocPort(externalPort->getPortRef());

            for (int j = i + 1; j < EXTERNAL_PORT_COUNT; j++)
            {
                QSharedPointer<AL_IPXACTModels::PortReference> connectedExternalPort =
                    adHocConnection->getExternalPortReferences()->at(j);
                createConnectionForAdHocPorts(adHocConnection, connectedExternalPort, topPortItem);
            }

            for (QSharedPointer<AL_IPXACTModels::PortReference> internalPort : *adHocConnection->getInternalPortReferences())
            {
                createConnectionForAdHocPorts(adHocConnection, internalPort, topPortItem);
            }

        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::findAdhocPort()
    //-----------------------------------------------------------------------------
    ActivePortItemEx* HWDesignDiagramEx::findAdhocPort(QSharedPointer<AL_IPXACTModels::PortReference> primaryPort)
    {
        ActivePortItemEx* portItem(0);

        HWComponentItemEx* componentItem = getComponentItem(primaryPort->getComponentRef());
        if (componentItem == 0)
        {
    //        emit errorMessage(tr("Component %1 was not found in the design").arg(primaryPort->getComponentRef()));
        }
        else
        {
            portItem = componentItem->getAdHocPort(primaryPort->getPortRef());

            if (portItem == 0)
            {
                QSharedPointer<AL_IPXACTModels::Port> physicalPort = componentItem->componentModel()->getPort(primaryPort->getPortRef());
                if (!physicalPort)
                {
    //                emit errorMessage(tr("Port %1 was not found in the component %2").arg(primaryPort->getPortRef(),
    //                    primaryPort->getComponentRef()));
                }
                else
                {
                    portItem = new ActivePortItemEx(physicalPort, componentItem);
                    componentItem->addPort(portItem);
                    componentItem->setPortAdHocVisible(primaryPort->getPortRef(), true);
                }
            }
        }

        return portItem;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createAdHocTieOffConnection()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::createAdHocTieOffConnection(QSharedPointer<AL_IPXACTModels::AdHocConnection> connection)
    {
        for (QSharedPointer<AL_IPXACTModels::PortReference> internalPort : *connection->getInternalPortReferences())
        {
            HWComponentItemEx* comp1 = getComponentItem(internalPort->getComponentRef());

            if (!comp1)
            {
                continue;
            }

            AdHocItemEx* componentPort = comp1->getAdHocPort(internalPort->getPortRef());

            if (!componentPort)
            {
                componentPort = comp1->createAdhocItem(internalPort->getPortRef());
            }

            QSharedPointer<AL_IPXACTModels::Component> referencedComponent = componentPort->getOwnerComponent();
            diagramResolver_->setContext(referencedComponent);

            diagramResolver_->resolveAdhocTieOff(connection->getTiedValue(), componentPort);
        }

        for (QSharedPointer<AL_IPXACTModels::PortReference> externalPort : *connection->getExternalPortReferences())
        {
            HWConnectionEndPointEx* topAdHocPort = getDiagramAdHocPort(externalPort->getPortRef());

            AdHocItemEx* topPort;
            if (topAdHocPort)
            {
                topPort = dynamic_cast<AdHocItemEx*>(topAdHocPort);
            }
            else
            {
                topPort = createAdhocItem(externalPort->getPortRef());
            }

            QSharedPointer<AL_IPXACTModels::Component> referencedComponent = topPort->getOwnerComponent();
            diagramResolver_->setContext(referencedComponent);

            diagramResolver_->resolveAdhocTieOff(connection->getTiedValue(), topPort);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createConnectionForAdHocPorts()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::createConnectionForAdHocPorts(QSharedPointer<AL_IPXACTModels::AdHocConnection> adHocConnection,
        QSharedPointer<AL_IPXACTModels::PortReference> secondaryPort,
        ConnectionEndpointEx* primaryPortItem)
    {
        HWConnectionEndPointEx* secondaryPortItem(0);

        if (secondaryPort->getComponentRef().isEmpty())
        {
            secondaryPortItem = getDiagramAdHocPort(secondaryPort->getPortRef());
        }
        else
        {
            secondaryPortItem = findAdhocPort(secondaryPort);
        }

        if (secondaryPortItem == 0)
        {
            return;
        }

        QSharedPointer<AL_IPXACTModels::ConnectionRoute> route = findOrCreateRouteForInterconnection(adHocConnection->name());

        if (route->isOffpage())
        {
            secondaryPortItem = static_cast<HWConnectionEndPointEx*>(secondaryPortItem->getOffPageConnector());

            primaryPortItem = primaryPortItem->getOffPageConnector();
        }

        // Create the ad-hoc connection graphics item.
        AdHocConnectionItemEx* connection =
            new AdHocConnectionItemEx(primaryPortItem, secondaryPortItem, adHocConnection, route, this);

        connection->setRoute(adHocConnection->getRoute());

        if (route->isOffpage())
        {
            connection->hide();
        }

        connect(connection, SIGNAL(errorMessage(QString const&)), this, SIGNAL(errorMessage(QString const&)));

        addItem(connection);
        connection->updatePosition();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::copyInterfaces()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::copyInterfaces(QList<QGraphicsItem*> const& items, BusInterfaceCollectionCopyData &collection) const
    {
        // Create instance copies.
        for (QGraphicsItem* item : items)
        {
            if (item->type() == HierarchicalBusInterfaceItemEx::Type || item->type() == ActiveBusInterfaceItemEx::Type)
            {
                HierarchicalBusInterfaceItemEx* busPort = static_cast<HierarchicalBusInterfaceItemEx*>(item);

                collection.instances.append(BusInterfaceCopyData());
                BusInterfaceCopyData& instance = collection.instances.back();

                instance.srcComponent = busPort->getOwnerComponent();
                instance.busInterface = busPort->getBusInterface();
                instance.containingItem = busPort->encompassingComp();
                instance.position = busPort->pos();
                instance.topLevelIf = item->type() == HierarchicalBusInterfaceItemEx::Type;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::copyInstances()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::copyInstances(QList<QGraphicsItem*> const& items, ComponentCollectionCopyData &collection) const
    {
        // Create instance copies.
        for (QGraphicsItem* item : items)
        {
            if (item->type() == HWComponentItemEx::Type)
            {
                HWComponentItemEx* comp = static_cast<HWComponentItemEx*>(item);

                collection.instances.append(ComponentInstanceCopyData());
                ComponentInstanceCopyData& instance = collection.instances.back();

                instance.component = comp->componentModel();
                instance.instance = comp->getComponentInstance();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::pasteInterfaces()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::pasteInterfaces(BusInterfaceCollectionCopyData const& collection,
        HWComponentItemEx* component, QUndoCommand* cmd)
    {
        QStringList reservedNames = component->componentModel()->getBusInterfaceNames();

        for (BusInterfaceCopyData const& instance : collection.instances)
        {
            QString uniqueBusName = generateUniqueName(instance.busInterface->name(), reservedNames);
            reservedNames.append(uniqueBusName);

            QSharedPointer<AL_IPXACTModels::BusInterface> interfaceCopy;
            if (!component->isDraft())
            {
                interfaceCopy = QSharedPointer<AL_IPXACTModels::BusInterface>(new AL_IPXACTModels::BusInterface(*instance.busInterface));
            }
            else
            {
                interfaceCopy = QSharedPointer<AL_IPXACTModels::BusInterface>(new AL_IPXACTModels::BusInterface());
                interfaceCopy->setInterfaceMode(instance.busInterface->getInterfaceMode());
            }

            interfaceCopy->setName(uniqueBusName);

            ActiveBusInterfaceItemEx* interfaceItem =
                new ActiveBusInterfaceItemEx(interfaceCopy, getDesignInterface(), component);
            interfaceItem->setPos(snapPointToGrid(component->mapFromScene(contextMenuPosition())));

            // Lock the interface type for non-draft interfaces.
            interfaceItem->setTemporary(true);
            interfaceItem->setTypeLocked(interfaceCopy->getInterfaceMode() != General::INTERFACE_MODE_COUNT);


            // TODO New Design widget Command
            QMap<QString, QPointF> oldLocations = component->getBusInterfacePositions();

            PortPasteCommandEx* pasteCmd = new PortPasteCommandEx(component, interfaceItem, this, cmd);

            if (!component->isDraft())
            {
                copyPortMapsAndPhysicalPorts(instance.srcComponent, instance.busInterface, instance.containingItem,
                    interfaceItem, pasteCmd);
            }

            pasteCmd->redo();

            QMap<QString, QPointF>::iterator current = oldLocations.begin();
            while (current != oldLocations.end())
            {
                if (component->getBusPort(current.key())->pos() != current.value())
                {
                    new PortMoveCommandEx(component->getBusPort(current.key()), current.value(), this, pasteCmd);
                }
                ++current;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::pasteTopLevelInterfaces()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::pasteTopLevelInterfaces(BusInterfaceCollectionCopyData const& collection,
        QUndoCommand* cmd, bool useCursorPos)
    {
        Q_UNUSED(cmd);
        Q_UNUSED(useCursorPos);

        if (topIoItem_ == 0)
        {
            if (getDesign())
            {
                getDesign()->ensureTopIoSchematic();
                createTopIoItem(getDesign());
            }
        }

        if (topIoItem_ == 0)
        {
            return;
        }

        foreach (BusInterfaceCopyData const& interfaceData, collection.instances)
        {
            QSharedPointer<AL_IPXACTModels::BusInterface> copyBusIf(new AL_IPXACTModels::BusInterface(*interfaceData.busInterface));

            QStringList reservedNames = getTopLevelInterfaceNames();
            copyBusIf->setName(generateUniqueName(copyBusIf->name(), reservedNames));

            getEditedComponent()->getBusInterfaces()->append(copyBusIf);

            QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> dataGroup =
                findOrCreateInterfaceExtensionGroup(getDesign(), copyBusIf->name());

            HierarchicalBusInterfaceItemEx* pastedItem =
                new HierarchicalBusInterfaceItemEx(
                    getEditedComponent(),
                    copyBusIf,
                    dataGroup,
                    getDesignInterface());

            pastedItem->setTemporary(true);

            topIoItem_->addBusInterface(pastedItem);
        }

        topIoItem_->layoutBusInterfaces();

        // NOTE:
        // This function currently updates topology/layout only.
        // It does not assign a new scene selection by itself, so it must not call
        // commitSelection() directly.
        //
        // If a future change adds auto-selection for pasted interfaces, that
        // selection write must be followed by commitSelection() in the same leaf
        // function.
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::pasteTopLevelInterfaces()
    //-----------------------------------------------------------------------------
    //void HWDesignDiagramEx::pasteTopLevelInterfaces(BusInterfaceCollectionCopyData const& collection,
    //                                                QUndoCommand* cmd,
    //                                                bool useCursorPos)
    //{
    //    QStringList existingNames = getTopLevelInterfaceNames();

    //    for (BusInterfaceCopyData const& instance : collection.instances)
    //    {
    //        GraphicsColumn* targetColumn = column;
    //        if (!targetColumn->getContentType() == ColumnTypes::IO)
    //        {
    //            targetColumn = 0;

    //            for (GraphicsColumn* otherColumn : getLayout()->getColumns())
    //            {
    //                if (otherColumn->getContentType() == ColumnTypes::IO)
    //                {
    //                    targetColumn = otherColumn;
    //                    break;
    //                }
    //            }
    //        }

    //        if (targetColumn != 0)
    //        {
    //            // Bus interface must have a unique name within the component.
    //            QString uniqueBusName = generateUniqueName(instance.busInterface->name(), existingNames);
    //            existingNames.append(uniqueBusName);

    //            QSharedPointer<BusInterface> copyBusIf(new BusInterface(*instance.busInterface));
    //            copyBusIf->setName(uniqueBusName);

    //            QSharedPointer<InterfaceGraphicsData> dataGroup(new InterfaceGraphicsData(copyBusIf->name()));

    //            HierarchicalBusInterfaceItemEx* pastedItem = new HierarchicalBusInterfaceItemEx(
    //                getEditedComponent(), copyBusIf, dataGroup, getDesignInterface(), targetColumn);

    //            // TODO New Design widget Command
    ////            BusInterfacePasteCommand* pasteCmd = new BusInterfacePasteCommand(getEditedComponent(), pastedItem,
    ////                targetColumn, this, cmd);

    ////            copyPortMapsAndPhysicalPorts(instance.srcComponent, instance.busInterface, instance.containingItem,
    ////                pastedItem, pasteCmd);

    ////            if (useCursorPos)
    ////            {
    ////                pastedItem->setPos(findCursorPositionMappedToScene());
    ////            }
    ////            else
    ////            {
    ////                pastedItem->setPos(instance.position);
    ////            }

    ////            // Store the positions of other interfaces.
    ////            QMap<HierarchicalBusInterfaceItemEx*, QPointF> oldPositions;
    ////            for (QGraphicsItem* item : targetColumn->childItems())
    ////            {
    ////                if (item->type() == HierarchicalBusInterfaceItemEx::Type)
    ////                {
    ////                    HierarchicalBusInterfaceItemEx* interface = static_cast<HierarchicalBusInterfaceItemEx*>(item);
    ////                    oldPositions.insert(interface, interface->scenePos());
    ////                }
    ////            }

    ////            // Paste interface to component.
    ////            pasteCmd->redo();

    ////            // Determine if the other interfaces changed their position and create undo commands for them.
    ////            QMap<HierarchicalBusInterfaceItemEx*, QPointF>::iterator cur = oldPositions.begin();

    ////            while (cur != oldPositions.end())
    ////            {
    ////                if (cur.key()->scenePos() != cur.value())
    ////                {
    ////                    new ItemMoveCommand(cur.key(), cur.value(), targetColumn, this, pasteCmd);
    ////                }
    ////                ++cur;
    ////            }
    //        }
    //    }
    //}

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createComponentPasteCommand()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::createComponentPasteCommand(ComponentCollectionCopyData const& collection,
                                                        QUndoCommand* parentCommand,
                                                        bool useCursorPos)
    {
        Q_UNUSED(parentCommand);

        if (collection.instances.isEmpty() || !getDesign())
        {
            return;
        }

        QList<HWComponentItemEx*> pastedItems;

        QPointF basePosition;
        bool basePositionInitialized = false;

        foreach (ComponentInstanceCopyData const& instanceData, collection.instances)
        {
            if (instanceData.instance.isNull())
            {
                continue;
            }

            QSharedPointer<AL_IPXACTModels::Component> componentCopy = instanceData.component;
            if (!componentCopy.isNull() && !componentCopy->getVlnv().isValid())
            {
                componentCopy = QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component(*instanceData.component));
            }

            QSharedPointer<AL_IPXACTModels::ComponentInstance> pastedInstance(new AL_IPXACTModels::ComponentInstance(*instanceData.instance));
            QString uniqueInstanceName = createInstanceName(instanceData.instance->getInstanceName());
            pastedInstance->setInstanceName(uniqueInstanceName);

            HWComponentItemEx* newItem =
                new HWComponentItemEx(getDesignInterface(), getLibraryInterface(), pastedInstance, componentCopy);

            // Changed: 24.10.2026 — Snapshot bus interface names of the pasted component.
            SetInstanceBusInterfaceSnapshot(componentCopy);

            QPointF resolvedPos = resolveInitialComponentPos(pastedInstance, getDesign());
            QSizeF resolvedSize = resolveInitialComponentSize(pastedInstance, getDesign());

            if (!basePositionInitialized)
            {
                basePosition = resolvedPos;
                basePositionInitialized = true;
            }

            QPointF targetPos = resolvedPos + QPointF(2 * GridSize, 2 * GridSize);
            if (useCursorPos)
            {
                QPointF cursorPos = snapPointToGrid(findCursorPositionMappedToScene());
                targetPos = cursorPos + (resolvedPos - basePosition);
            }

            targetPos = snapPointToGrid(targetPos);
            QPointF constrainedPos = constrainItemScenePosition(newItem, targetPos, resolvedSize);

            upsertComponentSchematic(
                pastedInstance,
                uniqueInstanceName,
                constrainedPos,
                resolvedSize);

            newItem->setPos(constrainedPos);
            addItem(newItem);
            bringComponentToFront(newItem);

            connect(newItem, SIGNAL(geometryPersistenceRequested(ComponentItemEx*)),
                this, SLOT(onComponentGeometryPersistenceRequested(ComponentItemEx*)),
                Qt::UniqueConnection);

            getDesign()->getComponentInstances()->append(pastedInstance);
            persistComponentSchematic(newItem);
            onComponentInstanceAdded(newItem);

            pastedItems.append(newItem);
        }

        clearSelection();

        foreach (HWComponentItemEx* pastedItem, pastedItems)
        {
            if (pastedItem != 0)
            {
                pastedItem->setSelected(true);
            }
        }

        if (!pastedItems.isEmpty())
        {
            commitSelection();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createAdhocItem()
    //-----------------------------------------------------------------------------
    AdHocItemEx* HWDesignDiagramEx::createAdhocItem(QString const& portName)
    {
        QSharedPointer<AL_IPXACTModels::VendorExtension> adhocExtension = getDesign()->getAdHocPortPositions();
        QSharedPointer<AL_IPXACTModels::Kactus2Group> adhocGroup = adhocExtension.dynamicCast<AL_IPXACTModels::Kactus2Group>();

        if (!adhocGroup)
        {
            adhocGroup = QSharedPointer<AL_IPXACTModels::Kactus2Group>(new AL_IPXACTModels::Kactus2Group("kactus2:adHocVisibilities"));
            getDesign()->getVendorExtensions()->append(adhocGroup);
        }

        QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> adhocData(new AL_IPXACTModels::Kactus2Placeholder("kactus2:adHocVisible"));
        adhocGroup->addToGroup(adhocData);

        HierarchicalPortItemEx* adHocIf;

        QSharedPointer<AL_IPXACTModels::Port> adhocPort = getEditedComponent()->getPort(portName);
        if (adhocPort)
        {
            adHocIf = new HierarchicalPortItemEx(getEditedComponent(), adhocPort, adhocData, 0);
        }
        else
        {
            adHocIf = createMissingHierarchicalAdHocPort(portName, adhocData, 0);
        }

        return adHocIf;
    }

    // Changed: 22.10.2026 — Reattach the port to Top I/O and restore its
    // kactus2:adHocVisible design extension so undo survives save and reload.
    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::showAdhocPort()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::showAdhocPort(AdHocItemEx* portItem)
    {
        HierarchicalPortItemEx* interfaceItem = dynamic_cast<HierarchicalPortItemEx*>(portItem);
        if (interfaceItem == 0)
        {
            return;
        }

        if (topIoItem_ != 0)
        {
            topIoItem_->addBusInterface(interfaceItem);
            topIoItem_->layoutBusInterfaces();
        }
        else
        {
            addItem(interfaceItem);
        }

        // Changed: 22.10.2026 — Put the visibility placeholder back when Delete removed it.
        if (getDesign())
        {
            QSharedPointer<AL_IPXACTModels::VendorExtension> adhocExtension = getDesign()->getAdHocPortPositions();
            QSharedPointer<AL_IPXACTModels::Kactus2Group> adhocGroup =
                adhocExtension.dynamicCast<AL_IPXACTModels::Kactus2Group>();

            if (adhocGroup.isNull())
            {
                adhocGroup = QSharedPointer<AL_IPXACTModels::Kactus2Group>(
                    new AL_IPXACTModels::Kactus2Group(QStringLiteral("kactus2:adHocVisibilities")));
                getDesign()->getVendorExtensions()->append(adhocGroup);
            }

            // Existing design entry for this port name, if Delete did not remove it. Added: 22.10.2026
            QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> existingExtension =
                findAdHocPortPositionExtension(getDesign(), interfaceItem->name());

            if (existingExtension.isNull())
            {
                // Placeholder kept by the graphics item, or a new one when none exists. Added: 22.10.2026
                QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> portExtension = interfaceItem->getDataGroup();
                if (portExtension.isNull())
                {
                    portExtension = QSharedPointer<AL_IPXACTModels::Kactus2Placeholder>(
                        new AL_IPXACTModels::Kactus2Placeholder(QStringLiteral("kactus2:adHocVisible")));
                    portExtension->setAttribute(QStringLiteral("portName"), interfaceItem->name());
                    interfaceItem->setDataGroup(portExtension);
                }

                adhocGroup->addToGroup(portExtension);
            }
        }

        emit contentChanged();
    }

    // Changed: 22.10.2026 — Detach the port and remove its design visibility entry.
    // The graphics item stays alive because the undo command still uses it.
    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::hideAdhocPort()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::hideAdhocPort(AdHocItemEx* portItem)
    {
        HierarchicalPortItemEx* interfaceItem = dynamic_cast<HierarchicalPortItemEx*>(portItem);
        if (interfaceItem == 0)
        {
            return;
        }

        if (topIoItem_ != 0)
        {
            topIoItem_->removeBusInterface(interfaceItem);
            topIoItem_->layoutBusInterfaces();
        }
        else
        {
            removeItem(interfaceItem);
        }

        // Changed: 22.10.2026 — Drop kactus2:adHocVisible so reload does not recreate the port.
        if (getDesign())
        {
            QSharedPointer<AL_IPXACTModels::VendorExtension> adhocExtension = getDesign()->getAdHocPortPositions();
            QSharedPointer<AL_IPXACTModels::Kactus2Group> adhocGroup =
                adhocExtension.dynamicCast<AL_IPXACTModels::Kactus2Group>();

            if (!adhocGroup.isNull())
            {
                // Visibility placeholders whose portName matches the hidden port. Added: 22.10.2026
                QList<QSharedPointer<AL_IPXACTModels::VendorExtension> > matchingExtensions;

                foreach (QSharedPointer<AL_IPXACTModels::VendorExtension> extension,
                    adhocGroup->getByType(QStringLiteral("kactus2:adHocVisible")))
                {
                    QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> portExtension =
                        extension.dynamicCast<AL_IPXACTModels::Kactus2Placeholder>();
                    if (!portExtension.isNull() &&
                        portExtension->getAttributeValue(QStringLiteral("portName")) == interfaceItem->name())
                    {
                        matchingExtensions.append(extension);
                    }
                }

                foreach (QSharedPointer<AL_IPXACTModels::VendorExtension> extension, matchingExtensions)
                {
                    adhocGroup->removeFromGroup(extension);
                }

                if (adhocGroup->getByType(QStringLiteral("kactus2:adHocVisible")).isEmpty())
                {
                    getDesign()->getVendorExtensions()->removeAll(adhocExtension);
                }
            }
        }

        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::showAdhocPort()
    //-----------------------------------------------------------------------------
    //void HWDesignDiagramEx::showAdhocPort(AdHocItemEx* portItem)
    //{
    //    HierarchicalPortItemEx* interfaceItem = dynamic_cast<HierarchicalPortItemEx*>(portItem);
    //    if (interfaceItem)
    //    {
    //        QPointF interfacePosition = interfaceItem->scenePos();

    //        GraphicsColumn* targetColumn = getLayout()->findColumnAt(interfacePosition);

    //        if (targetColumn->isItemAllowed(interfaceItem))
    //        {
    //            targetColumn->addItem(interfaceItem);
    //        }
    //        else
    //        {
    //            getLayout()->addItem(interfaceItem);
    //        }
    //    }

    //    QSharedPointer<VendorExtension> adhocExtension = getDesign()->getAdHocPortPositions();
    //    QSharedPointer<Kactus2Group> adhocGroup = adhocExtension.dynamicCast<Kactus2Group>();
    //    if (!adhocGroup)
    //    {
    //        adhocGroup = QSharedPointer<Kactus2Group>(new Kactus2Group("kactus2:adHocVisibilities"));
    //        getDesign()->getVendorExtensions()->append(adhocGroup);
    //    }

    //    for (QSharedPointer<VendorExtension> extension : adhocGroup->getByType("kactus2:adHocVisible"))
    //    {
    //        QSharedPointer<Kactus2Placeholder> portExtension = extension.dynamicCast<Kactus2Placeholder>();
    //        if (portExtension->getAttributeValue("portName") == portItem->name())
    //        {
    //            return;
    //        }
    //    }

    //    QSharedPointer<Kactus2Placeholder> newPortExtension = interfaceItem->getDataGroup();
    //    if (newPortExtension.isNull())
    //    {
    //        newPortExtension = QSharedPointer<Kactus2Placeholder>(new Kactus2Placeholder("kactus2:adHocVisible"));
    //        newPortExtension->setAttribute("portName", portItem->name());
    //        newPortExtension->setAttribute("x", QString::number(portItem->scenePos().x()));
    //        newPortExtension->setAttribute("y", QString::number(portItem->scenePos().y()));

    //        interfaceItem->setDataGroup(newPortExtension);
    //    }

    //    adhocGroup->addToGroup(newPortExtension);
    //}

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::hideAdhocPort()
    //-----------------------------------------------------------------------------
    //void HWDesignDiagramEx::hideAdhocPort(AdHocItemEx* portItem)
    //{
    //    QSharedPointer<VendorExtension> adhocExtension = getDesign()->getAdHocPortPositions();
    //    QSharedPointer<Kactus2Group> adhocGroup = adhocExtension.dynamicCast<Kactus2Group>();

    //    HierarchicalPortItemEx* interfaceItem = dynamic_cast<HierarchicalPortItemEx*>(portItem);
    //    if (adhocGroup && interfaceItem && interfaceItem->parentItem())
    //    {
    //        static_cast<GraphicsColumn*>(interfaceItem->parentItem())->removeItem(interfaceItem);

    //        for (QSharedPointer<VendorExtension> extension : adhocGroup->getByType("kactus2:adHocVisible"))
    //        {
    //            QSharedPointer<Kactus2Placeholder> portExtension = extension.dynamicCast<Kactus2Placeholder>();
    //            if (portExtension->getAttributeValue("portName") == interfaceItem->name())
    //            {
    //                adhocGroup->removeFromGroup(portExtension);
    //            }
    //        }

    //        if (adhocGroup->getByType("kactus2:adHocVisible").isEmpty())
    //        {
    //            getDesign()->getVendorExtensions()->removeAll(adhocExtension);
    //        }
    //    }
    //}

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createUniqueName()
    //-----------------------------------------------------------------------------
    QString HWDesignDiagramEx::generateUniqueName(QString const& name, QStringList const& reservedNames) const
    {
        QString uniqueName = name;
        QRegularExpression trailingCount("_\\d+$");

        int count = 0;

        while (reservedNames.contains(uniqueName))
        {
            uniqueName.remove(trailingCount);
            count++;
            uniqueName.append("_");
            uniqueName.append(QString::number(count));
        }

        return uniqueName;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::getTopLevelInterfaceNames()
    //-----------------------------------------------------------------------------
    QStringList HWDesignDiagramEx::getTopLevelInterfaceNames() const
    {
        QStringList existingNames;
        for (QGraphicsItem* item : items())
        {
            if (item->type() == HierarchicalBusInterfaceItemEx::Type)
            {
                HierarchicalBusInterfaceItemEx* interface = static_cast<HierarchicalBusInterfaceItemEx*>(item);
                existingNames.append(interface->name());
            }
        }

        return existingNames;
    }
    void HWDesignDiagramEx::copySceneSelectionSnapshot(QList<QGraphicsItem*> const& items,
        SceneSelectionSnapshotCopyData& snapshot)
    {
        QList<QGraphicsItem*> componentItems;
        QList<QGraphicsItem*> topLevelInterfaceItems;

        foreach (QGraphicsItem* item, items)
        {
            if (item == 0)
            {
                continue;
            }

            if (item->type() == HWComponentItemEx::Type)
            {
                componentItems.append(item);
            }
            else if (item->type() == HierarchicalBusInterfaceItemEx::Type ||
                     item->type() == ActiveBusInterfaceItemEx::Type)
            {
                if (item->parentItem() != topIoItem_)
                {
                    topLevelInterfaceItems.append(item);
                }
            }
            else if (item->type() == TopIoItemEx::Type)
            {
                copyTopIoItem(static_cast<TopIoItemEx*>(item), snapshot.topIo);
                snapshot.hasTopIo = true;
            }
        }

        if (!componentItems.isEmpty())
        {
            copyInstances(componentItems, snapshot.components);
            snapshot.hasComponents = !snapshot.components.instances.isEmpty();
        }

        if (!topLevelInterfaceItems.isEmpty())
        {
            copyInterfaces(topLevelInterfaceItems, snapshot.topLevelInterfaces);
            snapshot.hasTopLevelInterfaces = !snapshot.topLevelInterfaces.instances.isEmpty();
        }

        copySnapshotConnections(items, snapshot);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::pasteSceneSelectionSnapshot()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::pasteSceneSelectionSnapshot(SceneSelectionSnapshotCopyData const& snapshot)
    {
        QSharedPointer<QUndoCommand> pasteUndoCommand(new QUndoCommand());

        // NOTE:
        // This function is a dispatcher only.
        // Selection commit must happen in the leaf paste handlers that actually
        // modify the scene selection state:
        // - createComponentPasteCommand(...)
        // - pasteTopIoItem(...)
        //
        // Do NOT add a trailing commitSelection() here, because individual paste
        // branches may already finalize selection and duplicate commits would
        // unnecessarily rerun selection post-processing.

        if (!snapshot.components.instances.isEmpty())
        {
            ComponentCollectionCopyData componentCollection = snapshot.components;
            createComponentPasteCommand(componentCollection, pasteUndoCommand.data(), true);
        }

        if (!snapshot.topLevelInterfaces.instances.isEmpty())
        {
            pasteTopLevelInterfaces(snapshot.topLevelInterfaces, pasteUndoCommand.data(), true);
        }

        if (snapshot.hasTopIo)
        {
            pasteTopIoItem(snapshot.topIo, pasteUndoCommand.data(), false);
        }

        if (pasteUndoCommand->childCount() > 0)
        {
            getEditProvider()->addCommand(pasteUndoCommand);
        }
    }

    void HWDesignDiagramEx::copySnapshotConnections(QList<QGraphicsItem*> const& selectedRoots,
        SceneSelectionSnapshotCopyData& snapshot)
    {
        QSet<QGraphicsItem*> selectedSet;
        foreach (QGraphicsItem* item, selectedRoots)
        {
            if (item != 0)
            {
                selectedSet.insert(item);
            }
        }

        foreach (QGraphicsItem* item, items())
        {
            if (item == 0 || item->type() != GraphicsConnectionEx::Type)
            {
                continue;
            }

            GraphicsConnectionEx* connection = static_cast<GraphicsConnectionEx*>(item);
            ConnectionEndpointEx* start = connection->endpoint1();
            ConnectionEndpointEx* end = connection->endpoint2();

            if (start == 0 || end == 0)
            {
                continue;
            }

            QGraphicsItem* startRoot = normalizeSelectionAuthorityItem(start);
            QGraphicsItem* endRoot = normalizeSelectionAuthorityItem(end);

            if (startRoot == 0 || endRoot == 0)
            {
                continue;
            }

            if (!selectedSet.contains(startRoot) || !selectedSet.contains(endRoot))
            {
                continue;
            }

            // Component-to-component connections are already recreated by the existing
            // component collection paste path. Do not duplicate them here.
            if (!start->isHierarchical() && !end->isHierarchical())
            {
                continue;
            }

            SceneSelectionSnapshotCopyData::ConnectionCopyData data;
            if (!resolveConnectionEndpointReference(start, data, true))
            {
                continue;
            }

            if (!resolveConnectionEndpointReference(end, data, false))
            {
                continue;
            }

            snapshot.connections.append(data);
        }

        snapshot.hasConnections = !snapshot.connections.isEmpty();
    }

    bool HWDesignDiagramEx::resolveConnectionEndpointReference(ConnectionEndpointEx* endpoint,
        SceneSelectionSnapshotCopyData::ConnectionCopyData& out,
        bool isStart)
    {
        if (endpoint == 0)
        {
            return false;
        }

        QString componentRef;
        QString interfaceName = endpoint->name();
        bool isTopLevel = false;
        bool isTopIo = false;

        if (endpoint->isHierarchical())
        {
            isTopIo = (endpoint->parentItem() == topIoItem_);
            isTopLevel = !isTopIo;
        }
        else
        {
            ComponentItemEx* owner = endpoint->encompassingComp();
            if (owner == 0)
            {
                return false;
            }

            componentRef = owner->name();
        }

        if (isStart)
        {
            out.startComponentRef = componentRef;
            out.startInterfaceName = interfaceName;
            out.startIsTopLevel = isTopLevel;
            out.startIsTopIo = isTopIo;
        }
        else
        {
            out.endComponentRef = componentRef;
            out.endInterfaceName = interfaceName;
            out.endIsTopLevel = isTopLevel;
            out.endIsTopIo = isTopIo;
        }

        return true;
    }

    void HWDesignDiagramEx::pasteSnapshotConnections(SceneSelectionSnapshotCopyData const& snapshot,
        SnapshotPasteContext const& context,
        QUndoCommand* parentCommand)
    {
        Q_UNUSED(parentCommand);

        foreach (SceneSelectionSnapshotCopyData::ConnectionCopyData const& connectionData, snapshot.connections)
        {
            QString startComponentRef = connectionData.startComponentRef;
            QString endComponentRef = connectionData.endComponentRef;

            if (!connectionData.startIsTopLevel && !connectionData.startIsTopIo)
            {
                startComponentRef = context.oldToNewComponentRef.value(startComponentRef, startComponentRef);
            }

            if (!connectionData.endIsTopLevel && !connectionData.endIsTopIo)
            {
                endComponentRef = context.oldToNewComponentRef.value(endComponentRef, endComponentRef);
            }

            ConnectionEndpointEx* startEndpoint = findSnapshotEndpoint(
                startComponentRef,
                connectionData.startInterfaceName,
                connectionData.startIsTopLevel,
                connectionData.startIsTopIo,
                context);

            ConnectionEndpointEx* endEndpoint = findSnapshotEndpoint(
                endComponentRef,
                connectionData.endInterfaceName,
                connectionData.endIsTopLevel,
                connectionData.endIsTopIo,
                context);

            if (startEndpoint == 0 || endEndpoint == 0)
            {
                continue;
            }

            createConnectionBetweenEndPoints(startEndpoint, endEndpoint);
        }
    }

    ConnectionEndpointEx* HWDesignDiagramEx::findSnapshotEndpoint(QString const& componentRef,
        QString const& interfaceName,
        bool isTopLevel,
        bool isTopIo,
        SnapshotPasteContext const& context) const
    {
        Q_UNUSED(context);

        if (isTopIo)
        {
            if (topIoItem_ == 0)
            {
                return 0;
            }

            foreach (QGraphicsItem* child, topIoItem_->childItems())
            {
                if (child == 0)
                {
                    continue;
                }

                if (child->type() == HierarchicalBusInterfaceItemEx::Type)
                {
                    HierarchicalBusInterfaceItemEx* interfaceItem =
                        static_cast<HierarchicalBusInterfaceItemEx*>(child);

                    if (interfaceItem->name() == interfaceName)
                    {
                        return interfaceItem;
                    }
                }
                else if (child->type() == ActiveBusInterfaceItemEx::Type)
                {
                    ActiveBusInterfaceItemEx* interfaceItem =
                        static_cast<ActiveBusInterfaceItemEx*>(child);

                    if (interfaceItem->name() == interfaceName)
                    {
                        return interfaceItem;
                    }
                }
            }

            return 0;
        }

        if (isTopLevel)
        {
            foreach (QGraphicsItem* item, items())
            {
                if (item == 0)
                {
                    continue;
                }

                if (item->parentItem() == topIoItem_)
                {
                    continue;
                }

                if (item->type() == HierarchicalBusInterfaceItemEx::Type)
                {
                    HierarchicalBusInterfaceItemEx* interfaceItem =
                        static_cast<HierarchicalBusInterfaceItemEx*>(item);

                    if (interfaceItem->name() == interfaceName)
                    {
                        return interfaceItem;
                    }
                }
                else if (item->type() == ActiveBusInterfaceItemEx::Type)
                {
                    ActiveBusInterfaceItemEx* interfaceItem =
                        static_cast<ActiveBusInterfaceItemEx*>(item);

                    if (interfaceItem->name() == interfaceName)
                    {
                        return interfaceItem;
                    }
                }
            }

            return 0;
        }

        HWComponentItemEx* componentItem =
            const_cast<HWDesignDiagramEx*>(this)->getComponentItem(componentRef);

        if (componentItem == 0)
        {
            return 0;
        }

        return componentItem->getBusPort(interfaceName);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::referenceFinderContainsComponent()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagramEx::referenceFinderContainsComponent(QSharedPointer<AL_IPXACTModels::Component> component)
    {
        for (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance : *getDesign()->getComponentInstances())
        {
            if (instance->getComponentRef())
            {
                AL_KactusAPI::LibraryInterface* libraryInterface = getInterface(*instance->getComponentRef().data());

                QSharedPointer<AL_IPXACTModels::Document> componentDocument =
                    libraryInterface->getModel(*instance->getComponentRef().data());
                if (componentDocument)
                {
                    QSharedPointer<AL_IPXACTModels::Component> instancedComponent = componentDocument.dynamicCast<AL_IPXACTModels::Component>();
                    if (instancedComponent && instancedComponent->getVlnv() == component->getVlnv())
                    {
                        return true;
                    }
                }
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createAutoConnector()
    //-----------------------------------------------------------------------------
    ComponentItemAutoConnector* HWDesignDiagramEx::createAutoConnector(ComponentItemEx* firstItem) const
    {
    //    QString firstItemName = firstItem->name();
    //    QString firstItemVisibleName = getVisibleNameForComponentItem(firstItem);
    //    QString secondItemName = "";
    //    QString secondItemVisibleName = "";
    //    QSharedPointer<AL_IPXACTModels::Component> firstComponent = firstItem->componentModel();
    //    QSharedPointer<AL_IPXACTModels::Component> secondComponent;

    //    TableItemMatcher* busItemMatcher;
    //    TableAutoConnector* busAutoConnector;
    //    TableItemMatcher* portItemMatcher;
    //    TableAutoConnector* portAutoConnector;

    //    AutoConnectorItem::ContainerType secondContainerType;

    //    if (selectedItems().count() == 1)
    //    {
    //        secondComponent = getEditedComponent();
    //        secondItemName = secondComponent->getVlnv().getName();
    //        secondItemVisibleName = secondItemName;

    //        busItemMatcher = new HierarchicalBusInterfaceItemMatcher(getDesignInterface());
    //        busAutoConnector = new HierarchicalBusInterfaceTableAutoConnector(getDesignInterface());

    //        portItemMatcher = new HierarchicalPortItemMatcher();
    //        portAutoConnector = new HierarchicalPortTableAutoConnector();

    //        secondContainerType = AutoConnectorItem::TOP_COMPONENT;
    //    }
    //    else
    //    {
    //        QGraphicsItem* secondItem = selectedItems().first();
    //        if (secondItem == firstItem)
    //        {
    //            secondItem = selectedItems().last();
    //        }

    //        ComponentItemEx* secondComponentItem = dynamic_cast<ComponentItemEx*>(secondItem);

    //        secondItemName = secondComponentItem->name();
    //        secondItemVisibleName = getVisibleNameForComponentItem(secondComponentItem);
    //        secondComponent = secondComponentItem->componentModel();

    //        busItemMatcher = new BusInterfaceItemMatcher(getDesignInterface());
    //        busAutoConnector = new BusInterfaceTableAutoConnector(getDesignInterface());

    //        portItemMatcher = new PortItemMatcher();
    //        portAutoConnector = new PortTableAutoConnector();

    //        secondContainerType = AutoConnectorItem::COMPONENT_ITEM;
    //    }

    //    // NOTE : Need to make converter for AutoConnector
    //    //        AutoContainer, AutoConnector, ComponentItemAutoConnector...

    //    ComponentItemAutoConnector::AutoContainer firstContainer;
    //    firstContainer.component_ = firstComponent;
    //    firstContainer.name_ = firstItemName;
    //    firstContainer.visibleName_ = firstItemVisibleName;
    //    ComponentItemAutoConnector::AutoContainer secondContainer;
    //    secondContainer.component_ = secondComponent;
    //    secondContainer.name_ = secondItemName;
    //    secondContainer.visibleName_ = secondItemVisibleName;
    //    ComponentItemAutoConnector::TableTools busTools;
    //    busTools.itemMatcher_ = busItemMatcher;
    //    busTools.tableConnector_ = busAutoConnector;
    //    ComponentItemAutoConnector::TableTools portTools;
    //    portTools.itemMatcher_ = portItemMatcher;
    //    portTools.tableConnector_ = portAutoConnector;

    //    ComponentItemAutoConnector* autoConnector = new ComponentItemAutoConnector(
    //        firstContainer, secondContainer, busTools, portTools, secondContainerType, getParent());

    //    return autoConnector;



        QString firstItemName = firstItem->name();
        QString firstItemVisibleName = getVisibleNameForComponentItem(firstItem);
        QString secondItemName = "";
        QString secondItemVisibleName = "";
        QSharedPointer<AL_IPXACTModels::Component> firstComponent = firstItem->componentModel();
        QSharedPointer<AL_IPXACTModels::Component> secondComponent = nullptr;

        TableItemMatcher* busItemMatcher;
        TableAutoConnector* busAutoConnector;
        TableItemMatcher* portItemMatcher;
        TableAutoConnector* portAutoConnector;

        AutoConnectorItem::ContainerType secondContainerType;

        AL_KactusAPI::LibraryInterface* firstCompLibrary = nullptr;
        AL_KactusAPI::LibraryInterface* secondCompLibrary = nullptr;


        if (selectedItems().count() == 1)
        {
            secondComponent = getEditedComponent();
            secondItemName = secondComponent->getVlnv().getName();
            secondItemVisibleName = secondItemName;
        
            busItemMatcher = new HierarchicalBusInterfaceItemMatcher(getDesignInterface());
            busAutoConnector = new HierarchicalBusInterfaceTableAutoConnector(getDesignInterface());
        
            portItemMatcher = new HierarchicalPortItemMatcher();
            portAutoConnector = new HierarchicalPortTableAutoConnector();
        
            secondContainerType = AutoConnectorItem::TOP_COMPONENT;

            secondCompLibrary = this->getDesignInterface();
        }
        else
        {
            QGraphicsItem* secondItem = selectedItems().first();
            if (secondItem == firstItem)
            {
                secondItem = selectedItems().last();
            }
        
            ComponentItemEx* secondComponentItem = dynamic_cast<ComponentItemEx*>(secondItem);
        
            secondItemName = secondComponentItem->name();
            secondItemVisibleName = getVisibleNameForComponentItem(secondComponentItem);
            secondComponent = secondComponentItem->componentModel();
        
            busItemMatcher = new BusInterfaceItemMatcher(getDesignInterface());
            busAutoConnector = new BusInterfaceTableAutoConnector(getDesignInterface());
        
            portItemMatcher = new PortItemMatcher();
            portAutoConnector = new PortTableAutoConnector();
        
            secondContainerType = AutoConnectorItem::COMPONENT_ITEM;
        }

        Q_ASSERT(firstComponent);
        if (this->getLibraryInterface()->contains(firstComponent->getVlnv())) {
            firstCompLibrary = this->getLibraryInterface();
        }
        else if (this->getDesignInterface()->contains(firstComponent->getVlnv())) {
            firstCompLibrary = this->getDesignInterface();
        }
        else {
            Q_ASSERT(false);
        }

        Q_ASSERT(secondComponent);
        if (this->getLibraryInterface()->contains(secondComponent->getVlnv())) {
            secondCompLibrary = this->getLibraryInterface();
        }
        else if (this->getDesignInterface()->contains(secondComponent->getVlnv())) {
            secondCompLibrary = this->getDesignInterface();
        }
        else {
            Q_ASSERT(false);
        }


        ComponentItemAutoConnector::AutoContainer firstContainer(firstComponent, firstItemName, firstItemVisibleName, firstCompLibrary);
        //firstContainer.component_ = firstComponent;
        //firstContainer.name_ = firstItemName;
        //firstContainer.visibleName_ = firstItemVisibleName;
        ComponentItemAutoConnector::AutoContainer secondContainer(secondComponent, secondItemName, secondItemName, secondCompLibrary);
        //secondContainer.component_ = secondComponent;
        //secondContainer.name_ = secondItemName;
        //secondContainer.visibleName_ = secondItemName;
        //ComponentItemAutoConnector::TableTools busTools;
        //busTools.itemMatcher_ = busItemMatcher;
        //busTools.tableConnector_ = busAutoConnector;
        //busTools.listFiller_ = QSharedPointer<BusInterfaceListFiller>(new BusInterfaceListFiller());
        //ComponentItemAutoConnector::TableTools portTools;
        //portTools.itemMatcher_ = portItemMatcher;
        //portTools.tableConnector_ = portAutoConnector;
        //portTools.listFiller_ = QSharedPointer<PortListFiller>(new PortListFiller());

        ComponentItemAutoConnector::TableTools busTools(busItemMatcher, busAutoConnector, QSharedPointer<BusInterfaceListFiller>(new BusInterfaceListFiller()));
        ComponentItemAutoConnector::TableTools portTools(portItemMatcher, portAutoConnector, QSharedPointer<PortListFiller>(new PortListFiller()));

        ComponentItemAutoConnector* autoConnector = new ComponentItemAutoConnector(firstContainer, secondContainer, busTools, portTools, secondContainerType, getDesign(), getParent());

        // Changed: 15.09.2026 — Wire diagram libraries into AutoConnector (Ex path
        // previously omitted setters; Auto connect all then saw null member libs).
        autoConnector->setLibraryInterface(this->getLibraryInterface());
        autoConnector->setDesignInterface(this->getDesignInterface());

        return autoConnector;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::getEndPointForItem()
    //-----------------------------------------------------------------------------
    ConnectionEndpointEx* HWDesignDiagramEx::getEndPointForItem(AutoConnectorItem* connectorItem)
    {
        if (connectorItem->getContainterType() == AutoConnectorItem::COMPONENT_ITEM)
        {
            return getEndPointFromComponentItem(connectorItem);
        }
        else
        {
            return getEndPointForTopComponentItem(connectorItem);
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::getEndPointFromComponentItem()
    //-----------------------------------------------------------------------------
    ConnectionEndpointEx* HWDesignDiagramEx::getEndPointFromComponentItem(AutoConnectorItem* connectorItem)
    {
        HWComponentItemEx* containingItem = getComponentItem(connectorItem->getContainingItem());
        QString itemName = connectorItem->getName();
        if (connectorItem->getItemType() == AutoConnectorItem::PORT)
        {
            for (auto const& endpoint : containingItem->getEndpoints())
            {
                if (endpoint->isAdHoc() && endpoint->name() == itemName)
                {
                    return endpoint;
                }
            }


            // TODO New Design widget Command
            for (auto const& port : *containingItem->componentModel()->getPorts())
            {
                if (port->name() == itemName)
                {
                    AdHocVisibilityChangeCommandEx* newVisibilityCommand =
                        new AdHocVisibilityChangeCommandEx(containingItem, itemName, true);
                    newVisibilityCommand->redo();

                    for (auto const& endpoint : containingItem->getEndpoints())
                    {
                        if (endpoint->isAdHoc() && endpoint->getPort()->name() == itemName)
                        {
                            return endpoint;
                        }
                    }
                }
            }
        }
        else if (connectorItem->getItemType() == AutoConnectorItem::BUS_INTERFACE)
        {
            for (auto const& endPoint : containingItem->getEndpoints())
            {
                if (endPoint->isBus() && endPoint->name() == itemName)
                {
                    return endPoint;
                }
            }
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::getEndPointForTopComponentItem()
    //-----------------------------------------------------------------------------
    ConnectionEndpointEx* HWDesignDiagramEx::getEndPointForTopComponentItem(AutoConnectorItem* connectorItem)
    {
        QString itemName = connectorItem->getName();
        if (connectorItem->getItemType() == AutoConnectorItem::PORT)
        {
            HWConnectionEndPointEx* portEndPoint = getDiagramAdHocPort(itemName);
            if (!portEndPoint && getEditedComponent()->hasPort(itemName))
            {
                // TODO New Design widget Command
    //            TopAdHocVisibilityChangeCommand* adHocCommand =
    //                new TopAdHocVisibilityChangeCommand(this, itemName, true);
    //            adHocCommand->redo();
                portEndPoint = getDiagramAdHocPort(itemName);
            }

            return portEndPoint;
        }
        else
        {
            return findOrCreateHierarchicalInterface(itemName);
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createTopIoItem()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::createTopIoItem(QSharedPointer<AL_IPXACTModels::Design> design)
    {
        if (topIoItem_ != 0)
        {
            removeItem(topIoItem_);
            delete topIoItem_;
            topIoItem_ = 0;
        }

        QPointF itemPos = design->getTopIoItemPos();
        QSizeF itemSize = design->getTopIoItemSize();

        topIoItem_ = new TopIoItemEx(QRectF(0, 0, itemSize.width(), itemSize.height()));
        topIoItem_->setItemName(QStringLiteral("Top I/O"));

        addItem(topIoItem_);

        topIoItem_->setPos(itemPos);
        topIoItem_->setItemSize(itemSize);
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::createConnectionBetweenEndPoints()
    //-----------------------------------------------------------------------------
    void HWDesignDiagramEx::createConnectionBetweenEndPoints(ConnectionEndpointEx* startPoint,
        ConnectionEndpointEx* endPoint)
    {
        if (startPoint->isAdHoc() || startPoint->isBus())
        {
            GraphicsConnectionEx* newConnection = createConnection(startPoint, endPoint);

            startPoint->onConnect(endPoint);
            startPoint->onConnect(endPoint);

            startPoint->addConnection(newConnection);
            endPoint->addConnection(newConnection);

            if (startPoint->isAdHoc() && endPoint->isAdHoc())
            {
                AdHocConnectionItemEx* adhocItem = dynamic_cast<AdHocConnectionItemEx*>(newConnection);
                addItem(adhocItem);

                getDesign()->getAdHocConnections()->append(adhocItem->getAdHocConnection());
                getDesign()->addRoute(adhocItem->getRouteExtension());
            }
            else if (startPoint->isBus() && endPoint->isBus())
            {
                HWConnectionEx* hwConnectionItem = dynamic_cast<HWConnectionEx*>(newConnection);

                addItem(hwConnectionItem);

                getDesign()->getInterconnections()->append(hwConnectionItem->getInterconnection());
                getDesign()->addRoute(hwConnectionItem->getRouteExtension());
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWDesignDiagramEx::addAutoConnectorActionToContextMenu()
    //-----------------------------------------------------------------------------
    bool HWDesignDiagramEx::addAutoConnectorActionToContextMenu() const
    {
        return true;
    }
}