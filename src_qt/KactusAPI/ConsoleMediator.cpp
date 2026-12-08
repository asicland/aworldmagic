#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ConsoleMediator.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 13.02.2018
//
// Description:
// Console output for user messages.
//-----------------------------------------------------------------------------



#include <iostream>



//-----------------------------------------------------------------------------
// Function: ConsoleMediator::ConsoleMediator()
//-----------------------------------------------------------------------------
ConsoleMediator::ConsoleMediator()
{

}

//-----------------------------------------------------------------------------
// Function: ConsoleMediator::~ConsoleMediator()
//-----------------------------------------------------------------------------
ConsoleMediator::~ConsoleMediator()
{

}

//-----------------------------------------------------------------------------
// Function: ConsoleMediator::showMessage()
//-----------------------------------------------------------------------------
void ConsoleMediator::showMessage(QString const& message) const
{
    static QTextStream out(stdout); 
#if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))
    out << message << Qt::endl;
#else	
    out << message << endl;    //. not surported Qt.5.14 부터 지원
#endif	
}

//-----------------------------------------------------------------------------
// Function: ConsoleMediator::showError()
//-----------------------------------------------------------------------------
void ConsoleMediator::showError(QString const& error) const
{
    static QTextStream err(stderr);
#if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))
    err << error << Qt::endl;
#else	
    err << error << endl;    //. not surported Qt.5.14 부터 지원
#endif	
}

//-----------------------------------------------------------------------------
// Function: ConsoleMediator::showFailure()
//-----------------------------------------------------------------------------
void ConsoleMediator::showFailure(QString const& error) const
{
    showError(error);
}

//-----------------------------------------------------------------------------
// Function: ConsoleMediator::showStatusMessage()
//-----------------------------------------------------------------------------
void ConsoleMediator::showStatusMessage(QString const& status) const
{
    showMessage(status);
}
