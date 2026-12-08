#pragma once

namespace AL_Interface
{

    class AL_INTERFACE_EXPORT BehaviorIPXactModels_Design
    {
    public:
        virtual QStringList GetAllAdHocConnectionsStringList() const = 0;
        virtual QStringList GetAdHocConnectionsBetweenComponentInstancesStringList(
            const QString& componentInstanceA,
            const QString& componentInstanceB) const = 0;
        virtual QStringList GetAdHocConnectionsForComponentInstanceStringList(
            const QString& componentInstance) const = 0;
        virtual QStringList GetAdHocConnectionsForPortStringList(
            const QString& componentInstance,
            const QString& portRef) const = 0;
        virtual QStringList GetAdHocConnectionsBetweenPortsStringList(
            const QString& componentInstanceA,
            const QString& portRefA,
            const QString& componentInstanceB,
            const QString& portRefB) const = 0;
        virtual bool ComponentInstanceHasBusInterface(
            const QString& componentInstanceName,
            const QString& busInterfaceName) const = 0;
        virtual QStringList GetPhysicalPortNamesForBusInterface(
            const QString& componentInstanceName,
            const QString& busInterfaceName) const = 0;
        virtual QStringList GetAdHocConnectionsForBusInterfaceStringList(
            const QString& componentInstanceName,
            const QString& busInterfaceName) const = 0;
        virtual QStringList DeleteAdHocConnectionsForPort(
            const QString& componentInstance,
            const QString& portRef) = 0;
        virtual QStringList DeleteAdHocConnectionsBetweenPorts(
            const QString& componentInstanceA,
            const QString& portRefA,
            const QString& componentInstanceB,
            const QString& portRefB) = 0;
        virtual bool SetBusPhysicalPortsAdHocVisible(
            const QString& componentInstanceName,
            const QString& busInterfaceName,
            bool visible,
            QStringList& changedPortNames) = 0;
        virtual bool SetAdHocConnectionRouteOffPage(const QString& connectionName, bool offPage) = 0;
        virtual int SetAllAdHocConnectionRoutesOffPage(bool offPage) = 0;
        virtual int SetAllAdHocConnectionRoutesOffPageRecursive(bool offPage, int* outDesignCount) = 0;
    };

}