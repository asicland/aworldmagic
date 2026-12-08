//-----------------------------------------------------------------------------
// File: NewPluginsDialog.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 14.1.2014
//
// Description:
// Dialog for displaying new plugins.
//-----------------------------------------------------------------------------

#pragma once

namespace AL_UI2
{

    //-----------------------------------------------------------------------------
    //! Plugin list dialog.
    //-----------------------------------------------------------------------------
    class NewPluginsDialog : public QDialog
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] parent     The parent widget.
         */
        NewPluginsDialog(QWidget* parent);

        /*!
         *  Destructor.
         */
        virtual ~NewPluginsDialog() = default;

        //! Disable copying.
        NewPluginsDialog(NewPluginsDialog const& rhs) = delete;
        NewPluginsDialog& operator=(NewPluginsDialog const& rhs) = delete;

        /*!
         *  Adds a plugin to the plugin list.
         *
         *      @param [in] plugin The plugin to add.
         */
        void addPlugin(AL_KactusAPI::IPlugin* plugin);

        /*!
         *  Adds plugins to the plugin list.
         *
         *      @param [in] plugins The plugins to add.
         */
        void addPlugins(QList<AL_KactusAPI::IPlugin*> plugins);

    private slots:

        //! Called when the plugin selection has changed.
        void selectionChanged();

    private:
        //! Sets the widget layout.
        void setupLayout();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Plugins list widget.
        QListWidget pluginsList_;

        //! Stack for displaying information of the selected plugin.
        QStackedWidget detailsStack_;

        //! Button box.
        QDialogButtonBox buttonBox_;
    };

}; // end of 'namespace AL_UI'

//-----------------------------------------------------------------------------

