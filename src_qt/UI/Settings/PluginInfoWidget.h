//-----------------------------------------------------------------------------
// File: PluginInfoWidget.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 13.1.2014
//
// Description:
// Widget for displaying plugin information.
//-----------------------------------------------------------------------------

#pragma once



namespace AL_UI2
{

    //-----------------------------------------------------------------------------
    // class PluginInfoWidget.
    //-----------------------------------------------------------------------------
    class PluginInfoWidget : public QWidget
{
public:
    
    /*!
     *  <Description>.
     *
     *      @param [in] plugin   The plugin whose information to display.
     *      @param [in] parent   The parent widget.
     *
     *      @return 
     */
    PluginInfoWidget(AL_KactusAPI::IPlugin* plugin = nullptr, QWidget *parent = nullptr);

    //! The destructor.
    virtual ~PluginInfoWidget() = default;

private:
    
    //! Sets the widget layout.
    void setupLayout();

    //! The plugins whose information is displayed in this widget.
    AL_KactusAPI::IPlugin* plugin_;
};

}; // end of 'namespace AL_UI'

