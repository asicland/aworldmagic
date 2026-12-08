#include <IPXACTModels/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
//-----------------------------------------------------------------------------
// File: Design.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 17.08.2015
//
// Description:
// Describes the ipxact:design element in an IP-XACT document
//-----------------------------------------------------------------------------

#include "Design.h"







namespace AL_IPXACTModels
{
    //-----------------------------------------------------------------------------
    // Function: Design::Design()
    //-----------------------------------------------------------------------------
    Design::Design(const VLNV& vlnv) :
        Document(vlnv),
        componentInstances_(new QList<QSharedPointer<ComponentInstance> >()),
        interconnections_(new QList<QSharedPointer<Interconnection> >()),
        monitorInterconnections_(new QList<QSharedPointer<MonitorInterconnection> >()),
        adHocConnections_(new QList<QSharedPointer<AdHocConnection> >())
    {

    }

    //-----------------------------------------------------------------------------
    // Function: Design::Design()
    //-----------------------------------------------------------------------------
    Design::Design() :
        Document(),
        componentInstances_(new QList<QSharedPointer<ComponentInstance> >()),
        interconnections_(new QList<QSharedPointer<Interconnection> >()),
        monitorInterconnections_(new QList<QSharedPointer<MonitorInterconnection> >()),
        adHocConnections_(new QList<QSharedPointer<AdHocConnection> >())
    {

    }

    //-----------------------------------------------------------------------------
    // Function: Design::Design()
    //-----------------------------------------------------------------------------
    Design::Design(Design const& other) :
        Document(other),
        componentInstances_(new QList<QSharedPointer<ComponentInstance> >()),
        interconnections_(new QList<QSharedPointer<Interconnection> >()),
        monitorInterconnections_(new QList<QSharedPointer<MonitorInterconnection> >()),
        adHocConnections_(new QList<QSharedPointer<AdHocConnection> >())
    {
        copySharedLists(other);
    }

    //-----------------------------------------------------------------------------
    // Function: Design::operator=()
    //-----------------------------------------------------------------------------
    Design& Design::operator=(const Design& other)
    {
        if (this != &other)
        {
            Document::operator=(other);

            componentInstances_->clear();
            interconnections_->clear();
            monitorInterconnections_->clear();
            adHocConnections_->clear();

            copySharedLists(other);
        }
        return *this;
    }

    //-----------------------------------------------------------------------------
    // Function: Design::~Design()
    //-----------------------------------------------------------------------------
    Design::~Design()
    {
        componentInstances_.clear();
        interconnections_.clear();
        monitorInterconnections_.clear();
        adHocConnections_.clear();
    }

    //-----------------------------------------------------------------------------
    // Function: Design::close()
    //-----------------------------------------------------------------------------
    QSharedPointer<Document> Design::clone() const
    {
        return QSharedPointer<Document>(new Design(*this));
    }

    //-----------------------------------------------------------------------------
    // Function: Design::findComponentInstance()
    //-----------------------------------------------------------------------------
    QSharedPointer<ComponentInstance> Design::findComponentInstance(QString const& instanceName) const
    {
        foreach(QSharedPointer<ComponentInstance> instance, *componentInstances_)
        {
            if (instance->getInstanceName() == instanceName)
            {
                return instance;
            }
        }

        return QSharedPointer<ComponentInstance>();
    }

    //-----------------------------------------------------------------------------
    // Function: Design::getComponentInstances()
    //-----------------------------------------------------------------------------
    QSharedPointer<QList<QSharedPointer<ComponentInstance>>> Design::getComponentInstances() const
    {
        Q_ASSERT(componentInstances_ != nullptr);

        return componentInstances_;
    }

    //-----------------------------------------------------------------------------
    // Function: Design::getInterconnections()
    //-----------------------------------------------------------------------------
    QSharedPointer<QList<QSharedPointer<Interconnection> > > Design::getInterconnections() const
    {
        return interconnections_;
    }

    //-----------------------------------------------------------------------------
    // Function: Design::getAdHocConnections()
    //-----------------------------------------------------------------------------
    QSharedPointer<QList<QSharedPointer<AdHocConnection> > > Design::getAdHocConnections() const
    {
        return adHocConnections_;
    }

    //-----------------------------------------------------------------------------
    // Function: Design::setComponentInstances()
    //-----------------------------------------------------------------------------
    void Design::setComponentInstances(QSharedPointer<QList<QSharedPointer<ComponentInstance> > > newComponentInstances)
    {
        componentInstances_ = newComponentInstances;
    }

    //-----------------------------------------------------------------------------
    // Function: Design::setInterconnections()
    //-----------------------------------------------------------------------------
    void Design::setInterconnections(QSharedPointer<QList<QSharedPointer<Interconnection> > > newInterconnections)
    {
        interconnections_ = newInterconnections;
    }

    //-----------------------------------------------------------------------------
    // Function: Design::setAdHocConnections()
    //-----------------------------------------------------------------------------
    void Design::setAdHocConnections(QSharedPointer<QList<QSharedPointer<AdHocConnection> > > newAdHocConnections)
    {
        adHocConnections_ = newAdHocConnections;
    }

    //-----------------------------------------------------------------------------
    // Function: Design::getDependentFiles()
    //-----------------------------------------------------------------------------
    QStringList Design::getDependentFiles() const
    {
        // TODO implement this
        return QStringList();
    }
    QStringList Design::AL_GetDependentFiles() const
    {
        // TODO implement this
        return QStringList();
    }
    //-----------------------------------------------------------------------------
    // Function: Design::getDependentVLNVs()
    //-----------------------------------------------------------------------------
    QList<VLNV> Design::getDependentVLNVs() const
    {
        QList<VLNV> instanceList;

        // go through all component instances within the design
        foreach(QSharedPointer<ComponentInstance> instance, *componentInstances_)
        {
            // if the pointer is valid and it is not already added to the list of
            // component instances (two instances of same component are not added twice)
            QSharedPointer<ConfigurableVLNVReference> componentReference = instance->getComponentRef();

            if (componentReference->isValid() && !instanceList.contains(*componentReference))
            {
                instanceList.append(*componentReference);
            }
        }

        return instanceList;
    }

    //-----------------------------------------------------------------------------
    // Function: Design::getPortAdHocVisibilities()
    //-----------------------------------------------------------------------------
    QMap<QString, bool> Design::getPortAdHocVisibilities() const
    {
        QList<QSharedPointer<VendorExtension> > portAdHocExtensions =
            getGroupedExtensionsByType(QStringLiteral("kactus2:adHocVisibilities"),
                QStringLiteral("kactus2:adHocVisible"));

        QMap<QString, bool> portAdHocVisibilities;

        foreach(QSharedPointer<VendorExtension> extension, portAdHocExtensions)
        {
            QSharedPointer<Kactus2Placeholder> portAdHocVisibility = extension.dynamicCast<Kactus2Placeholder>();

            QString portName = portAdHocVisibility->getAttributeValue(QStringLiteral("portName"));

            portAdHocVisibilities.insert(portName, true);
        }

        return portAdHocVisibilities;
    }

    //-----------------------------------------------------------------------------
    // Function: Design::getAdHocPortPositions()
    //-----------------------------------------------------------------------------
    QSharedPointer<VendorExtension> Design::getAdHocPortPositions() const
    {
        foreach(QSharedPointer<VendorExtension> extension, *getVendorExtensions())
        {
            if (extension->type() == QLatin1String("kactus2:adHocVisibilities"))
            {
                return extension;
            }
        }

        return QSharedPointer<VendorExtension>();
    }

    //-----------------------------------------------------------------------------
    // Function: Design::getColumns()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<ColumnDesc> > Design::getColumns() const
    {
        QList<QSharedPointer<ColumnDesc> > columnList;

        QSharedPointer<Kactus2Group> columnExtensions = getLayoutExtension();
        if (!columnExtensions.isNull())
        {
            QString columnIdentifier = QStringLiteral("kactus2:column");
            foreach(QSharedPointer<VendorExtension> extension, columnExtensions->getByType(columnIdentifier))
            {
                columnList.append(extension.dynamicCast<ColumnDesc>());
            }
        }

        return columnList;
    }

    //-----------------------------------------------------------------------------
    // Function: Design::getRoutes()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<AL_IPXACTModels::ConnectionRoute> > Design::getRoutes() const
    {
        QList<QSharedPointer<AL_IPXACTModels::ConnectionRoute> > routes;

        QSharedPointer<Kactus2Group> routeExtensions = getRoutesExtension();
        if (!routeExtensions.isNull())
        {
            QString routeIdentifier = QStringLiteral("kactus2:route");
            foreach(QSharedPointer<VendorExtension> extension, routeExtensions->getByType(routeIdentifier))
            {
                routes.append(extension.dynamicCast<AL_IPXACTModels::ConnectionRoute>());
            }
        }

        return routes;
    }

    //-----------------------------------------------------------------------------
    // Function: Design::setAdHocPortPositions()
    //-----------------------------------------------------------------------------
    void Design::setAdHocPortPositions(QMap<QString, QPointF> const& val)
    {
        foreach(QSharedPointer<VendorExtension> extension, *getVendorExtensions())
        {
            if (extension->type() == QLatin1String("kactus2:adHocVisibilities"))
            {
                getVendorExtensions()->removeAll(extension);
                break;
            }
        }

        if (!val.isEmpty())
        {
            QSharedPointer<Kactus2Group> portAdHocs(new Kactus2Group(QStringLiteral("kactus2:adHocVisibilities")));

            QMapIterator<QString, QPointF> positionIterator(val);

            while (positionIterator.hasNext())
            {
                positionIterator.next();

                QSharedPointer<Kactus2Placeholder> newAdHocPort(new Kactus2Placeholder(QStringLiteral("kactus2:adHocVisible")));

                newAdHocPort->setAttribute(QStringLiteral("portName"), positionIterator.key());
                newAdHocPort->setAttribute(QStringLiteral("x"), QString::number(positionIterator.value().x()));
                newAdHocPort->setAttribute(QStringLiteral("y"), QString::number(positionIterator.value().y()));

                portAdHocs->addToGroup(newAdHocPort);
            }

            getVendorExtensions()->append(portAdHocs);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: Design::setVlnv()
    //-----------------------------------------------------------------------------
    void Design::setVlnv(VLNV const& vlnv)
    {
        VLNV designVLNV(vlnv);
        designVLNV.setType(VLNV::DESIGN);
        Document::setVlnv(vlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: Design::setApiConnections()
    //-----------------------------------------------------------------------------
    void Design::setApiConnections(QList<QSharedPointer<ApiInterconnection> > newApiConnections)
    {
        foreach(QSharedPointer<VendorExtension> extension, *getVendorExtensions())
        {
            if (extension->type() == QLatin1String("kactus2:apiConnections"))
            {
                getVendorExtensions()->removeAll(extension);
                break;
            }
        }

        if (!newApiConnections.isEmpty())
        {
            QSharedPointer<Kactus2Group> newApiConnectionGroup(
                new Kactus2Group(QStringLiteral("kactus2:apiConnections")));

            foreach(QSharedPointer<ApiInterconnection> connection, newApiConnections)
            {
                newApiConnectionGroup->addToGroup(connection);
            }

            getVendorExtensions()->append(newApiConnectionGroup);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: Design::setComConnections()
    //-----------------------------------------------------------------------------
    void Design::setComConnections(QList<QSharedPointer<ComInterconnection> > newComConnections)
    {
        foreach(QSharedPointer<VendorExtension> extension, *getVendorExtensions())
        {
            if (extension->type() == QLatin1String("kactus2:comConnections"))
            {
                getVendorExtensions()->removeAll(extension);
                break;
            }
        }

        if (!newComConnections.isEmpty())
        {
            QSharedPointer<Kactus2Group> newComConnectionGroup(
                new Kactus2Group(QStringLiteral("kactus2:comConnections")));

            foreach(QSharedPointer<ComInterconnection> connection, newComConnections)
            {
                newComConnectionGroup->addToGroup(connection);
            }

            getVendorExtensions()->append(newComConnectionGroup);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: Design::getApiDependencies()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<ApiInterconnection> > Design::getApiConnections() const
    {
        QList<QSharedPointer<VendorExtension> > apiConnectionExtensions =
            getGroupedExtensionsByType(QStringLiteral("kactus2:apiConnections"), QStringLiteral("kactus2:apiConnection"));

        QList<QSharedPointer<ApiInterconnection> > connectionList;

        foreach(QSharedPointer<VendorExtension> extension, apiConnectionExtensions)
        {
            connectionList.append(extension.dynamicCast<ApiInterconnection>());
        }

        return connectionList;
    }

    //-----------------------------------------------------------------------------
    // Function: Design::getComConnections()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<ComInterconnection> > Design::getComConnections() const
    {
        QList<QSharedPointer<VendorExtension> > comConnectionExtensions =
            getGroupedExtensionsByType(QStringLiteral("kactus2:comConnections"), QStringLiteral("kactus2:comConnection"));

        QList<QSharedPointer<ComInterconnection> > comConnectionList;

        foreach(QSharedPointer<VendorExtension> extension, comConnectionExtensions)
        {
            comConnectionList.append(extension.dynamicCast<ComInterconnection>());
        }

        return comConnectionList;
    }

    //-----------------------------------------------------------------------------
    // Function: design::hasInterconnection()
    //-----------------------------------------------------------------------------
    bool Design::hasInterconnection(QString const& instanceName, QString const& interfaceName) const
    {
        foreach(QSharedPointer<Interconnection> interconnection, *interconnections_)
        {
            if (interconnection->hasInterfaceReferencingComponent(instanceName, interfaceName))
            {
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: design::getHWComponentVLNV()
    //-----------------------------------------------------------------------------
    VLNV Design::getHWComponentVLNV(QString const& instanceName) const
    {
        foreach(QSharedPointer<ComponentInstance> instance, *componentInstances_)
        {
            // if instance is found
            if (instanceName.compare(instance->getInstanceName(), Qt::CaseInsensitive) == 0)
            {
                //return instance.getComponentRef();
                return *instance->getComponentRef();
            }
        }

        // no instance was found
        return VLNV();
    }

    //-----------------------------------------------------------------------------
    // Function: design::containsHWInstance()
    //-----------------------------------------------------------------------------
    bool Design::containsHWInstance(QString const& instanceName) const
    {
        foreach(QSharedPointer<ComponentInstance> instance, *componentInstances_)
        {
            // if instance is found
            if (instanceName.compare(instance->getInstanceName(), Qt::CaseInsensitive) == 0)
            {
                return true;
            }
        }

        // no instance with given name was found
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: design::hasConfElementValue()
    //-----------------------------------------------------------------------------
    bool Design::hasConfElementValue(QString const& instanceName, QString const& confElementName) const
    {
        foreach(QSharedPointer<ComponentInstance> instance, *componentInstances_)
        {
            // when the instance is found
            if (instanceName.compare(instance->getInstanceName(), Qt::CaseInsensitive) == 0)
            {
                return instance->getComponentRef()->hasConfigurableElementValue(confElementName);
            }
        }

        // specified instance was not found
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: design::getConfElementValue()
    //-----------------------------------------------------------------------------
    QString Design::getConfElementValue(QString const& instanceName, QString const& confElementName) const
    {
        foreach(QSharedPointer<ComponentInstance> instance, *componentInstances_)
        {
            // when the instance is found
            if (instanceName.compare(instance->getInstanceName(), Qt::CaseInsensitive) == 0)
            {
                return instance->getComponentRef()->getSingleConfigurableElementValue(confElementName);
            }
        }

        // specified instance was not found
        return QString();
    }

    //-----------------------------------------------------------------------------
    // Function: design::setDesignImplementation()
    //-----------------------------------------------------------------------------
    void Design::setDesignImplementation(KactusAttribute::Implementation implementation)
    {
        setImplementation(implementation);
    }

    //-----------------------------------------------------------------------------
    // Function: design::getDesignImplementation()
    //-----------------------------------------------------------------------------
    KactusAttribute::Implementation Design::getDesignImplementation() const
    {
        return getImplementation();
    }

    //-----------------------------------------------------------------------------
    // Function: design::getHWInstanceDescription()
    //-----------------------------------------------------------------------------
    QString Design::getHWInstanceDescription(QString const& instanceName) const
    {
        foreach(QSharedPointer<ComponentInstance> instance, *componentInstances_)
        {
            if (instanceName.compare(instance->getInstanceName(), Qt::CaseInsensitive) == 0)
            {
                return instance->getDescription();
            }
        }

        return QString();
    }

    //-----------------------------------------------------------------------------
    // Function: Design::getMonitorInterconnecions()
    //-----------------------------------------------------------------------------
    QSharedPointer<QList<QSharedPointer<MonitorInterconnection> > > Design::getMonitorInterconnecions() const
    {
        return monitorInterconnections_;
    }

    //-----------------------------------------------------------------------------
    // Function: Design::setMonitorInterconnections()
    //-----------------------------------------------------------------------------
    void Design::setMonitorInterconnections(
        QSharedPointer<QList<QSharedPointer<MonitorInterconnection> > > newMonitorInterconnections)
    {
        monitorInterconnections_ = newMonitorInterconnections;
    }

    //-----------------------------------------------------------------------------
    // Function: Design::addColumn()
    //-----------------------------------------------------------------------------
    void Design::addColumn(QSharedPointer<ColumnDesc> column)
    {
        QSharedPointer<Kactus2Group> layoutGroup = getLayoutExtension();

        if (layoutGroup.isNull())
        {
            layoutGroup = QSharedPointer<Kactus2Group>(new Kactus2Group(QStringLiteral("kactus2:columnLayout")));
            getVendorExtensions()->append(layoutGroup);
        }

        layoutGroup->addToGroup(column);
    }

    //-----------------------------------------------------------------------------
    // Function: Design::removeColumn()
    //-----------------------------------------------------------------------------
    void Design::removeColumn(QSharedPointer<ColumnDesc> column)
    {
        QSharedPointer<Kactus2Group> layoutGroup = getLayoutExtension();
        if (!layoutGroup.isNull())
        {
            layoutGroup->removeFromGroup(column);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: Design::addRoute()
    //-----------------------------------------------------------------------------
    void Design::addRoute(QSharedPointer<AL_IPXACTModels::ConnectionRoute> route)
    {
        QSharedPointer<Kactus2Group> routesGroup = getRoutesExtension();

        if (routesGroup.isNull())
        {
            routesGroup = QSharedPointer<Kactus2Group>(new Kactus2Group(QStringLiteral("kactus2:routes")));
            getVendorExtensions()->append(routesGroup);
        }

        routesGroup->addToGroup(route);
    }

    //-----------------------------------------------------------------------------
    // Function: Design::removeRoute()
    //-----------------------------------------------------------------------------
    void Design::removeRoute(QSharedPointer<AL_IPXACTModels::ConnectionRoute> route)
    {
        QSharedPointer<Kactus2Group> routesGroup = getRoutesExtension();

        if (!routesGroup.isNull())
        {
            routesGroup->removeFromGroup(route);

            if (routesGroup->getByType(QStringLiteral("kactus2:route")).isEmpty())
            {
                getVendorExtensions()->removeAll(routesGroup);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: Design::copySharedLists()
    //-----------------------------------------------------------------------------
    void Design::copySharedLists(Design const& other)
    {
        foreach(QSharedPointer<ComponentInstance> instance, *other.componentInstances_)
        {
            if (instance)
            {
                QSharedPointer<ComponentInstance> copy(new ComponentInstance(*instance));
                componentInstances_->append(copy);
            }
        }

        foreach(QSharedPointer<Interconnection> monitorConnection, *other.interconnections_)
        {
            if (monitorConnection)
            {
                QSharedPointer<Interconnection> interconnectionCopy(new Interconnection(*monitorConnection));
                interconnections_->append(interconnectionCopy);
            }
        }

        foreach(QSharedPointer<MonitorInterconnection> monitorConnection, *other.monitorInterconnections_)
        {
            if (monitorConnection)
            {
                QSharedPointer<MonitorInterconnection> monitorCopy(new MonitorInterconnection(*monitorConnection));
                monitorInterconnections_->append(monitorCopy);
            }
        }

        foreach(QSharedPointer<AdHocConnection> adHocConnection, *other.adHocConnections_)
        {
            if (adHocConnection)
            {
                QSharedPointer<AdHocConnection> copy(new AdHocConnection(*adHocConnection));
                adHocConnections_->append(copy);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: Design::getLayoutExtension()
    //-----------------------------------------------------------------------------
    QSharedPointer<Kactus2Group> Design::getLayoutExtension() const
    {
        foreach(QSharedPointer<VendorExtension> extension, *getVendorExtensions())
        {
            if (extension->type() == QLatin1String("kactus2:columnLayout"))
            {
                return extension.dynamicCast<Kactus2Group>();
            }
        }

        return QSharedPointer<Kactus2Group>();
    }

    //-----------------------------------------------------------------------------
    // Function: Design::getRoutesExtension()
    //-----------------------------------------------------------------------------
    QSharedPointer<Kactus2Group> Design::getRoutesExtension() const
    {
        foreach(QSharedPointer<VendorExtension> extension, *getVendorExtensions())
        {
            if (extension->type() == QLatin1String("kactus2:routes"))
            {
                return extension.dynamicCast<Kactus2Group>();
            }
        }

        return QSharedPointer<Kactus2Group>();
    }

    //-----------------------------------------------------------------------------
    // Function: Design::getInterfacePositions()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<InterfaceGraphicsData> > Design::getInterfaceGraphicsData() const
    {
        QList<QSharedPointer<InterfaceGraphicsData> > interfaceGrahics;

        foreach(QSharedPointer<VendorExtension> extension, *getVendorExtensions())
        {
            if (extension->type() == AwmConst::Inst()->getXmlTagName_kactus2_interfaceGraphics())
            {
                QSharedPointer<InterfaceGraphicsData> graphicsData = extension.dynamicCast<InterfaceGraphicsData>();
                if (graphicsData)
                {
                    interfaceGrahics.append(extension.dynamicCast<InterfaceGraphicsData>());
                }
            }
        }

        return interfaceGrahics;
    }

#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)
    namespace
    {
        QString const AwmSchematicType = QStringLiteral("awm:schematic");
        QString const AwmItemPosType = QStringLiteral("awm:itemPos");
        QString const AwmItemSizeType = QStringLiteral("awm:itemSize");
        QString const AwmItemMetaType = QStringLiteral("awm:itemMeta");
        QString const AwmAttrX = QStringLiteral("x");
        QString const AwmAttrY = QStringLiteral("y");
        QString const AwmAttrWidth = QStringLiteral("width");
        QString const AwmAttrHeight = QStringLiteral("height");
        QString const AwmAttrRole = QStringLiteral("role");
        QString const AwmAttrName = QStringLiteral("name");
        QString const AwmAttrInstance = QStringLiteral("instanceName");
        QString const AwmRoleComponent = QStringLiteral("component");
        QString const AwmRoleTopIo = QStringLiteral("topIo");

        QSharedPointer<Kactus2Placeholder> findPlaceholderByType(
            QSharedPointer<Kactus2Group> const& group,
            QString const& typeName)
        {
            if (group.isNull())
            {
                return QSharedPointer<Kactus2Placeholder>();
            }

            foreach (QSharedPointer<VendorExtension> extension, group->getByType(typeName))
            {
                QSharedPointer<Kactus2Placeholder> placeholder = extension.dynamicCast<Kactus2Placeholder>();
                if (!placeholder.isNull())
                {
                    return placeholder;
                }
            }

            return QSharedPointer<Kactus2Placeholder>();
        }

        void upsertItemPos(QSharedPointer<Kactus2Group> schematic, QPointF const& itemPos)
        {
            if (schematic.isNull())
            {
                return;
            }

            QSharedPointer<Kactus2Placeholder> itemPosExtension =
                findPlaceholderByType(schematic, AwmItemPosType);
            if (itemPosExtension.isNull())
            {
                itemPosExtension = QSharedPointer<Kactus2Placeholder>(new Kactus2Placeholder(AwmItemPosType));
                schematic->addToGroup(itemPosExtension);
            }

            itemPosExtension->setAttribute(AwmAttrX, QString::number(itemPos.x()));
            itemPosExtension->setAttribute(AwmAttrY, QString::number(itemPos.y()));
        }

        void upsertItemSize(QSharedPointer<Kactus2Group> schematic, QSizeF const& itemSize)
        {
            if (schematic.isNull())
            {
                return;
            }

            QSharedPointer<Kactus2Placeholder> itemSizeExtension =
                findPlaceholderByType(schematic, AwmItemSizeType);
            if (itemSizeExtension.isNull())
            {
                itemSizeExtension = QSharedPointer<Kactus2Placeholder>(new Kactus2Placeholder(AwmItemSizeType));
                schematic->addToGroup(itemSizeExtension);
            }

            itemSizeExtension->setAttribute(AwmAttrWidth, QString::number(itemSize.width()));
            itemSizeExtension->setAttribute(AwmAttrHeight, QString::number(itemSize.height()));
        }

        QPointF readItemPos(QSharedPointer<Kactus2Group> const& schematic)
        {
            QSharedPointer<Kactus2Placeholder> itemPosExtension =
                findPlaceholderByType(schematic, AwmItemPosType);
            if (itemPosExtension.isNull())
            {
                return QPointF();
            }

            return QPointF(
                itemPosExtension->getAttributeValue(AwmAttrX).toDouble(),
                itemPosExtension->getAttributeValue(AwmAttrY).toDouble());
        }

        QSizeF readItemSize(QSharedPointer<Kactus2Group> const& schematic)
        {
            QSharedPointer<Kactus2Placeholder> itemSizeExtension =
                findPlaceholderByType(schematic, AwmItemSizeType);
            if (itemSizeExtension.isNull())
            {
                return QSizeF();
            }

            return QSizeF(
                itemSizeExtension->getAttributeValue(AwmAttrWidth).toDouble(),
                itemSizeExtension->getAttributeValue(AwmAttrHeight).toDouble());
        }

        QSharedPointer<Kactus2Group> findSchematicByRole(
            QSharedPointer<QList<QSharedPointer<VendorExtension>>> extensions,
            QString const& role,
            QString const& instanceName = QString())
        {
            if (extensions.isNull())
            {
                return QSharedPointer<Kactus2Group>();
            }

            foreach (QSharedPointer<VendorExtension> extension, *extensions)
            {
                if (extension.isNull() || extension->type() != AwmSchematicType)
                {
                    continue;
                }

                QSharedPointer<Kactus2Group> group = extension.dynamicCast<Kactus2Group>();
                if (group.isNull())
                {
                    continue;
                }

                QSharedPointer<Kactus2Placeholder> itemMeta =
                    findPlaceholderByType(group, AwmItemMetaType);
                if (itemMeta.isNull() || itemMeta->getAttributeValue(AwmAttrRole) != role)
                {
                    continue;
                }

                if (!instanceName.isEmpty() &&
                    itemMeta->getAttributeValue(AwmAttrInstance) != instanceName)
                {
                    continue;
                }

                return group;
            }

            return QSharedPointer<Kactus2Group>();
        }

        void upsertSchematicMeta(
            QSharedPointer<Kactus2Group> schematic,
            QString const& role,
            QString const& instanceName)
        {
            if (schematic.isNull())
            {
                return;
            }

            QSharedPointer<Kactus2Placeholder> itemMeta =
                findPlaceholderByType(schematic, AwmItemMetaType);
            if (itemMeta.isNull())
            {
                itemMeta = QSharedPointer<Kactus2Placeholder>(new Kactus2Placeholder(AwmItemMetaType));
                schematic->addToGroup(itemMeta);
            }

            itemMeta->setAttribute(AwmAttrRole, role);
            if (!instanceName.isEmpty())
            {
                itemMeta->setAttribute(AwmAttrName, instanceName);
                itemMeta->setAttribute(AwmAttrInstance, instanceName);
            }
        }
    }

    //-----
    // Function: Design::hasTopIoSchematic()
    // Date: 27.08.2026
    // Returns true when Design vendor extensions contain awm:schematic for Top I/O.
    //-----
    bool Design::hasTopIoSchematic() const
    {
        return !findSchematicByRole(getVendorExtensions(), AwmRoleTopIo).isNull();
    }

    //-----
    // Function: Design::ensureTopIoSchematic()
    // Date: 27.08.2026
    // Creates a default Top I/O awm:schematic when the Design has none.
    //-----
    void Design::ensureTopIoSchematic()
    {
        if (hasTopIoSchematic())
        {
            return;
        }

        setTopIoSchematic(QPointF(20.0, 20.0), QSizeF(260.0, 180.0));
    }

    //-----
    // Function: Design::getTopIoItemPos()
    // Date: 27.08.2026
    // Reads Top I/O position from Design-level awm:schematic.
    //-----
    QPointF Design::getTopIoItemPos() const
    {
        return readItemPos(findSchematicByRole(getVendorExtensions(), AwmRoleTopIo));
    }

    //-----
    // Function: Design::getTopIoItemSize()
    // Date: 27.08.2026
    // Reads Top I/O size from Design-level awm:schematic.
    //-----
    QSizeF Design::getTopIoItemSize() const
    {
        QSizeF itemSize = readItemSize(findSchematicByRole(getVendorExtensions(), AwmRoleTopIo));
        if (!itemSize.isValid() || itemSize.width() <= 0.0 || itemSize.height() <= 0.0)
        {
            return QSizeF(260.0, 180.0);
        }

        return itemSize;
    }

    //-----
    // Function: Design::setTopIoSchematic()
    // Date: 27.08.2026
    // Writes Top I/O position/size into Design vendor extensions (awm:schematic).
    //-----
    void Design::setTopIoSchematic(QPointF const& itemPos, QSizeF const& itemSize)
    {
        QSharedPointer<Kactus2Group> schematic =
            findSchematicByRole(getVendorExtensions(), AwmRoleTopIo);
        if (schematic.isNull())
        {
            schematic = QSharedPointer<Kactus2Group>(new Kactus2Group(AwmSchematicType));
            getVendorExtensions()->append(schematic);
        }

        upsertSchematicMeta(schematic, AwmRoleTopIo, QString());
        upsertItemPos(schematic, itemPos);
        upsertItemSize(schematic, itemSize);
    }

    //-----
    // Function: Design::hasComponentSchematic()
    // Date: 27.08.2026
    // Returns true when the named component instance stores awm:schematic.
    //-----
    bool Design::hasComponentSchematic(QString const& instanceName) const
    {
        QSharedPointer<ComponentInstance> instance = findComponentInstance(instanceName);
        if (instance.isNull())
        {
            return false;
        }

        return !findSchematicByRole(instance->getVendorExtensions(), AwmRoleComponent, instanceName).isNull();
    }

    //-----
    // Function: Design::ensureComponentSchematic()
    // Date: 27.08.2026
    // Creates instance-level awm:schematic with the given default geometry when missing.
    //-----
    void Design::ensureComponentSchematic(QString const& instanceName,
        QPointF const& defaultPos,
        QSizeF const& defaultSize)
    {
        if (hasComponentSchematic(instanceName))
        {
            return;
        }

        setComponentSchematic(instanceName, defaultPos, defaultSize);
    }

    //-----
    // Function: Design::getComponentItemPos()
    // Date: 27.08.2026
    // Reads component item position from instance-level awm:schematic.
    //-----
    QPointF Design::getComponentItemPos(QString const& instanceName) const
    {
        QSharedPointer<ComponentInstance> instance = findComponentInstance(instanceName);
        if (instance.isNull())
        {
            return QPointF();
        }

        return readItemPos(
            findSchematicByRole(instance->getVendorExtensions(), AwmRoleComponent, instanceName));
    }

    //-----
    // Function: Design::getComponentItemSize()
    // Date: 27.08.2026
    // Reads component item size from instance-level awm:schematic.
    //-----
    QSizeF Design::getComponentItemSize(QString const& instanceName) const
    {
        QSharedPointer<ComponentInstance> instance = findComponentInstance(instanceName);
        if (instance.isNull())
        {
            return QSizeF();
        }

        return readItemSize(
            findSchematicByRole(instance->getVendorExtensions(), AwmRoleComponent, instanceName));
    }

    //-----
    // Function: Design::setComponentSchematic()
    // Date: 27.08.2026
    // Writes component position/size into the instance vendor extensions (awm:schematic).
    //-----
    void Design::setComponentSchematic(QString const& instanceName, QPointF const& itemPos, QSizeF const& itemSize)
    {
        QSharedPointer<ComponentInstance> instance = findComponentInstance(instanceName);
        if (instance.isNull())
        {
            return;
        }

        QSharedPointer<Kactus2Group> schematic =
            findSchematicByRole(instance->getVendorExtensions(), AwmRoleComponent, instanceName);
        if (schematic.isNull())
        {
            schematic = QSharedPointer<Kactus2Group>(new Kactus2Group(AwmSchematicType));
            instance->getVendorExtensions()->append(schematic);
        }

        upsertSchematicMeta(schematic, AwmRoleComponent, instanceName);
        upsertItemPos(schematic, itemPos);
        upsertItemSize(schematic, itemSize);
    }
#endif

    //-----------------------------------------------------------------------------
    // Function: Design::removeInterfacePosition()
    //-----------------------------------------------------------------------------
    void Design::removeInterfaceGraphicsData(QString const& name)
    {
        foreach(QSharedPointer<InterfaceGraphicsData> containedInterface, getInterfaceGraphicsData())
        {
            if (name == containedInterface->getName())
            {
                getVendorExtensions()->removeAll(containedInterface);
                return;
            }
        }
    }

}