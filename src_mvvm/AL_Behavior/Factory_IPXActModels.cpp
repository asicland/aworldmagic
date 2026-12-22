#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Factory.h>
#include <AL_Behavior/IPXActModels/Design.h>
#include <AL_Behavior/IPXActModels/Sdc.h>

namespace AL_Behavior
{
    namespace IPXActModels
    {
        //-----
        // Function: Factory::Sdc()
        // Date: 10.12.2026
        // Returns the in-memory SDC port-map writer. The design file is not written.
        //-----
        QSharedPointer<AL_Behavior::IPXActModels::Sdc> Factory::Sdc(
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
    }
}
