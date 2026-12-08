//-----------------------------------------------------------------------------
// File: DeleteWorkspaceDialog.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 24.1.2012
//
// Description:
// Dialog for deleting workspaces.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! DeleteWorkspaceDialog class
    //-----------------------------------------------------------------------------
    class AL_UI_EXPORT DeleteWorkspaceDialog : public QDialog
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor which initializes the dialog.
         *
         *      @param [in] parent   The parent widget.
         */
        DeleteWorkspaceDialog(QWidget* parent = 0);

        /*!
         *  Destructor.
         */
        ~DeleteWorkspaceDialog() = default;

        /*!
         *  Adds a workspace name to the dialog.
         *
         *      @param [in] name The name of the existing workspace.
         */
        void addWorkspaceName(QString const& name);

        /*!
         *  Returns the name of the workspace to delete.
         */
        QString name() const;

    private:
        // Disable copying.
        DeleteWorkspaceDialog(DeleteWorkspaceDialog const& rhs);
        DeleteWorkspaceDialog& operator=(DeleteWorkspaceDialog const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Combo box for selecting the workspace to delete.
        QComboBox* workspaceCombo_;

        //! The OK button.
        QPushButton* btnOk_;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'


