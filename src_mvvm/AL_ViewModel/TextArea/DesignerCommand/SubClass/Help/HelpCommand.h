#pragma once

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            class Manager;

            class HelpCommand : public Base
            {
                friend class Manager;

            public:
                /*!
                 * Usage text for the front-door help command.
                 * Added: 05.10.2026
                 *
                 * @return Usage string. This command does not describe itself.
                 */
                QString Help();

                /*!
                 * Remember the Manager command list used for lookup.
                 * Added: 05.10.2026
                 *
                 * The list must stay alive for the Manager lifetime and may already
                 * contain this command. Listing skips the name "help".
                 *
                 * @param [in] commandList Registered Designer Shell commands.
                 */
                void SetCommandList(QList<QSharedPointer<Base>>* commandList);

            private:
                HelpCommand(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                static int QuestionMarkStub(void* clientData, Tcl_Interp* interp, int argc, const char* argv[]);

                //! Registered commands. Not owned. Added: 05.10.2026
                QList<QSharedPointer<Base>>* _CommandList;

            protected:
                virtual QSharedPointer<ResponseR> CmdProc(int argc, const char* argv[]) override;
                virtual void CmdDeleteProc() override;
            };
        }
    }
}
