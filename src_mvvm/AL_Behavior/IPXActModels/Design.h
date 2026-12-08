#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>


namespace AL_Behavior
{
    namespace IPXActModels
    {
        class Design : public AL_Interface::BehaviorIPXactModels_Design
        {
        private:
              QSharedPointer<AL_IPXACTModels::Design> _Design;
              QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;
              QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;

        public:
            explicit Design(
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler,
                QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
                QSharedPointer<AL_IPXACTModels::Design> design);
            explicit Design(
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler,
                QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
                const VLNV& designVlnv);

        public:
            QStringList GetAllAdHocConnectionsStringList() const override final;
            QStringList GetAdHocConnectionsBetweenComponentInstancesStringList(
                const QString& componentInstanceA,
                const QString& componentInstanceB) const override final;
            QStringList GetAdHocConnectionsForComponentInstanceStringList(
                const QString& componentInstance) const override final;
            QStringList GetAdHocConnectionsForPortStringList(
                const QString& componentInstance,
                const QString& portRef) const override final;
            QStringList GetAdHocConnectionsBetweenPortsStringList(
                const QString& componentInstanceA,
                const QString& portRefA,
                const QString& componentInstanceB,
                const QString& portRefB) const override final;
            bool ComponentInstanceHasBusInterface(
                const QString& componentInstanceName,
                const QString& busInterfaceName) const override final;
            QStringList GetPhysicalPortNamesForBusInterface(
                const QString& componentInstanceName,
                const QString& busInterfaceName) const override final;
            QStringList GetAdHocConnectionsForBusInterfaceStringList(
                const QString& componentInstanceName,
                const QString& busInterfaceName) const override final;
            QStringList DeleteAdHocConnectionsForPort(
                const QString& componentInstance,
                const QString& portRef) override final;
            QStringList DeleteAdHocConnectionsBetweenPorts(
                const QString& componentInstanceA,
                const QString& portRefA,
                const QString& componentInstanceB,
                const QString& portRefB) override final;
            bool SetBusPhysicalPortsAdHocVisible(
                const QString& componentInstanceName,
                const QString& busInterfaceName,
                bool visible,
                QStringList& changedPortNames) override final;
            bool SetAdHocConnectionRouteOffPage(const QString& connectionName, bool offPage) override final;
            int SetAllAdHocConnectionRoutesOffPage(bool offPage) override final;
            int SetAllAdHocConnectionRoutesOffPageRecursive(bool offPage, int* outDesignCount) override final;
        };
    }
};

