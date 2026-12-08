#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Factory.h>
#include <AL_Behavior/Archive/TarZip.h>

namespace AL_Behavior
{
    namespace Archive
    {
        //-----
        // Function: Factory::TarZip()
        // Date: 14.09.2026
        // Shared tar+JSON password-ZIP Behavior for G-Lib and Project.
        //-----
        QSharedPointer<AL_Interface::BehaviorArchive_TarZip> Factory::TarZip()
        {
            return QSharedPointer<AL_Interface::BehaviorArchive_TarZip>(
                new AL_Behavior::Archive::TarZip());
        }
    }
}
