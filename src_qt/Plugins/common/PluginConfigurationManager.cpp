#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: PluginConfigurationManager.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 21.04.2023
//
// Description:
// Manager for storing and restoring plugin editor configurations.
//-----------------------------------------------------------------------------

#include "PluginConfigurationManager.h"

namespace AL_Plugins
{

//-----------------------------------------------------------------------------
// Function: PluginConfigurationManager::PluginConfigurationManager()
//-----------------------------------------------------------------------------
PluginConfigurationManager::PluginConfigurationManager(AL_KactusAPI::IPluginUtility* utility):
ConfigurationManager(utility->getLibraryInterface()),
utility_(utility)
{

}

//-----------------------------------------------------------------------------
// Function: PluginConfigurationManager::printError()
//-----------------------------------------------------------------------------
void PluginConfigurationManager::printError(QString const& errorMessage) const
{
    utility_->printError(errorMessage);
}

} // namespace AL_Plugins
