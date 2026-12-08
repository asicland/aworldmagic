#include <AL_MainWindow/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>

#include "SettingManager.h"

namespace AL_MainWindow
{

    SettingManager::SettingManager()
    {

    }

    const QString SettingManager::getRootLocation()
    {
        return AwmProperties::Inst()->getDir_AMagic();
    }

    const QString SettingManager::getProjectLocation()
    {
        return AwmProperties::Inst()->getDir_AMagic_project();
    }

    const QString SettingManager::getDefaultLibraryLocation()
    {
        return AwmProperties::Inst()->getDir_GlobalLibrary_Default();
    }

    

}