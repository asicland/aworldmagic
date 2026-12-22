#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Factory.h>
#include <AL_Behavior/IPXActModels/Design.h>
#include <AL_Behavior/IPXActModels/DesignChip.h>
#include <AL_Behavior/IPXActModels/DesignCommon.h>
#include <AL_Behavior/IPXActModels/DesignPlatform.h>
#include <AL_Behavior/IPXActModels/DesignSubPlat0.h>
#include <AL_Behavior/IPXActModels/DesignSubPlat1.h>
#include <AL_Behavior/IPXActModels/DesignSystem.h>
#include <AL_Behavior/IPXActModels/Sdc.h>

namespace AL_Behavior
{
    namespace IPXActModels
    {
        //-----
        // Function: Factory::CreateSdc()
        // Changed: 15.12.2026 — Renamed from Sdc; GCC rejects a static member with the same name as class Sdc.
        // Date: 10.12.2026
        // Returns the in-memory SDC port-map writer. The design file is not written.
        //-----
        QSharedPointer<AL_Behavior::IPXActModels::Sdc> Factory::CreateSdc(
            QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler)
        {
            return QSharedPointer<AL_Behavior::IPXActModels::Sdc>(
                new AL_Behavior::IPXActModels::Sdc(projectDesignHandler));
        }

        QSharedPointer<AL_Interface::BehaviorIPXactModels_Design> Factory::Design(
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler,
            QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
            QSharedPointer<AL_IPXACTModels::Design> design)
        {
            Q_ASSERT(projectDesignHandler);
            Q_ASSERT(design);
            return QSharedPointer<AL_Interface::BehaviorIPXactModels_Design>(
                new AL_Behavior::IPXActModels::Design(projectLibraryHandler, projectDesignHandler, design));
        }

        QSharedPointer<AL_Interface::BehaviorIPXactModels_Design> Factory::Design(
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler,
            QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
            const VLNV& designVlnv)
        {
            return QSharedPointer<AL_Interface::BehaviorIPXactModels_Design>(
                new AL_Behavior::IPXActModels::Design(projectLibraryHandler, projectDesignHandler, designVlnv));
        }

        //-----
        // Function: Factory::CreateDesignCommon()
        // Date: 16.12.2026
        // Returns DesignCommon as DesignBase. The list function stays on the base.
        //-----
        QSharedPointer<DesignBase> Factory::CreateDesignCommon(
            QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
        {
            return QSharedPointer<DesignBase>(
                new DesignCommon(projectDesignHandler, projectLibraryHandler));
        }

        //-----
        // Function: Factory::CreateDesignSystem()
        // Date: 16.12.2026
        // Returns DesignSystem as DesignBase.
        //-----
        QSharedPointer<DesignBase> Factory::CreateDesignSystem(
            QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
        {
            return QSharedPointer<DesignBase>(
                new DesignSystem(projectDesignHandler, projectLibraryHandler));
        }

        //-----
        // Function: Factory::CreateDesignChip()
        // Date: 16.12.2026
        // Returns DesignChip as DesignBase.
        //-----
        QSharedPointer<DesignBase> Factory::CreateDesignChip(
            QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
        {
            return QSharedPointer<DesignBase>(
                new DesignChip(projectDesignHandler, projectLibraryHandler));
        }

        //-----
        // Function: Factory::CreateDesignPlatform()
        // Date: 16.12.2026
        // Returns DesignPlatform as DesignBase.
        //-----
        QSharedPointer<DesignBase> Factory::CreateDesignPlatform(
            QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
        {
            return QSharedPointer<DesignBase>(
                new DesignPlatform(projectDesignHandler, projectLibraryHandler));
        }

        //-----
        // Function: Factory::CreateDesignSubPlat0()
        // Date: 16.12.2026
        // Returns DesignSubPlat0 as DesignBase.
        //-----
        QSharedPointer<DesignBase> Factory::CreateDesignSubPlat0(
            QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
        {
            return QSharedPointer<DesignBase>(
                new DesignSubPlat0(projectDesignHandler, projectLibraryHandler));
        }

        //-----
        // Function: Factory::CreateDesignSubPlat1()
        // Date: 16.12.2026
        // Returns DesignSubPlat1 as DesignBase.
        //-----
        QSharedPointer<DesignBase> Factory::CreateDesignSubPlat1(
            QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
        {
            return QSharedPointer<DesignBase>(
                new DesignSubPlat1(projectDesignHandler, projectLibraryHandler));
        }
    }
}
