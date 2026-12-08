#pragma once

#include <AL_Interface/Model.h>
#include <AL_ViewModel/TextArea/DesignerCommand/Request.h>
#include <AL_ViewModel/TextArea/DesignerCommand/Response.h>
#include <tcl.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            class Base
            {
            private:
                QString _CommandString;
                QString _DescString;
                Tcl_Interp* _TCL_Interp;
                QString _HelpText;

            protected:
                Base(const QString& commandString, const QString& descString, Tcl_Interp* tcl_Interp, QString helpText);

            private:
                static int Tcl_CmdProc_Stub(void* clientData, Tcl_Interp* interp, int argc, const char* argv[]);
                static void Tcl_CmdDeleteProc_Stub(void* clientData);

            protected:
                Tcl_Interp* TCL_Interp();
                // Changed: 05.10.2026 — Protected so HelpCommand can publish the "?" alias through the same result path.
                int Tcl_CmdProc(int argc, const char* argv[]);
                virtual QSharedPointer<ResponseR> CmdProc(int argc, const char* argv[]) = 0;
                virtual void CmdDeleteProc() = 0;
            
            public:
                /*!
                 * Run this command's existing help branch.
                 * Added: 05.10.2026
                 *
                 * Builds argv as [command, "help", tail...] and calls CmdProc so nested
                 * help text stays in each command. The caller owns tailArgv for the call.
                 *
                 * @param [in] tailArgc Number of arguments after the command name.
                 * @param [in] tailArgv Arguments that followed the command name, or nullptr when tailArgc is 0.
                 * @return Response from the command help branch.
                 */
                QSharedPointer<ResponseR> QueryHelp(int tailArgc, const char* tailArgv[]);

                QString GetCommandString() const;
                QString GetDescString() const;
                QString GetHelpText() const;
            };

        }
    }
}

