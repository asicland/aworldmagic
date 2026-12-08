//-----------------------------------------------------------------------------
// File: PluginConfigurationManager.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 21.04.2023
//
// Description:
// Manager for storing and restoring plugin editor configurations.
//-----------------------------------------------------------------------------

#pragma once

#include <Plugins/common/ConfigurationManager.h>



namespace AL_Plugins
{

//-----------------------------------------------------------------------------
//! Manager for storing and restoring plugin editor configurations.
//-----------------------------------------------------------------------------
class PluginConfigurationManager : public ConfigurationManager
{

public:
    
    /*!
     *  The constructor.
     */
    PluginConfigurationManager(AL_KactusAPI::IPluginUtility* utility);
    
    /*!
     * The destructor.
     */
    ~PluginConfigurationManager() = default;

private:

    /*!
     *  Print the selected error.
     *
     *      @param [in] errorMessage    The selected error message.
     */
    virtual void printError(QString const& errorMessage) const override final;

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

    //! Utility for plugins.
    AL_KactusAPI::IPluginUtility* utility_;
};

} // namespace AL_Plugins

