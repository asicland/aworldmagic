#include <AL_Model/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: GraphicalMessageMediator.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 13.02.2018
//
// Description:
// Graphical output for user messages.
//-----------------------------------------------------------------------------
#include "GraphicalMessageMediator.h"
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>


namespace AL_Model
{
    //-----------------------------------------------------------------------------
    // Function: GraphicalMessageMediator::GraphicalMessageMediator()
    //-----------------------------------------------------------------------------
    GraphicalMessageMediator::GraphicalMessageMediator(QObject* parent): QObject(parent)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: GraphicalMessageMediator::showMessage()
    //-----------------------------------------------------------------------------
    void GraphicalMessageMediator::showMessage(QString const& message) const
    {
        emit noticeMessage(message);
    }

    //-----------------------------------------------------------------------------
    // Function: GraphicalMessageMediator::showError()
    //-----------------------------------------------------------------------------
    void GraphicalMessageMediator::showError(QString const& error) const
    {
        emit errorMessage(error);
    }

    //-----------------------------------------------------------------------------
    // Function: GraphicalMessageMediator::showFailure()
    // Changed: 15.09.2026 — MetroMessageDialog::ShowError instead of QMessageBox Critical+Ok.
    //-----------------------------------------------------------------------------
    void GraphicalMessageMediator::showFailure(QString const& error) const
    {
        MetroMessageDialog::ShowError(nullptr, QApplication::applicationName(), error);
    }

    //-----------------------------------------------------------------------------
    // Function: GraphicalMessageMediator::showStatusMessage()
    //-----------------------------------------------------------------------------
    void GraphicalMessageMediator::showStatusMessage(QString const& status) const
    {    
        emit statusMessage(status);
    }

}; // end of 'namespace AL_UI'