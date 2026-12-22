#pragma once

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            class Manager;

            namespace Sdc
            {
                class Base : public DesignerCommand::Base
                {
                    friend class AL_ViewModel::TextArea::DesignerCommand::Manager;

                public:
                    /*!
                     * Usage text for the sdc command.
                     * Added: 12.12.2026
                     *
                     * Lists sdc filelist. Details are printed by help sdc filelist.
                     *
                     * @return Short usage string for the sdc command set.
                     */
                    QString Help();

                private:
                    /*!
                     * Register the Tcl command sdc.
                     * Added: 12.12.2026
                     *
                     * @param [in] tcl_Interp Designer Shell interpreter.
                     * @param [in] modelMain Application model passed to each subcommand.
                     */
                    Base(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

                    Tcl_Interp* _TCL_Interp;
                    QSharedPointer<AL_Interface::ModelMain> _ModelMain;

                    QPair<int, QString> _Result;

                protected:
                    virtual QSharedPointer<ResponseR> CmdProc(int argc, const char* argv[]) override;
                    virtual void CmdDeleteProc() override;
                };
            }
        }
    }
}
