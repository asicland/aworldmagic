#pragma once

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            class Manager;

            namespace Sim
            {
                class Base : public DesignerCommand::Base
                {
                    friend class AL_ViewModel::TextArea::DesignerCommand::Manager;

                public:
                    // Changed: 20.11.2026 — sim tb summary includes delete.
                    // Changed: 20.11.2026 — sim tb summary includes option.
                    /*!
                     * Usage text for the sim command.
                     * Added: 19.11.2026
                     *
                     * Lists sim tc, sim tb, and sim regression. sim tb includes delete.
                     * Details are printed by help sim tc, help sim tb, and help sim regression.
                     *
                     * @return Short usage string for the sim command set.
                     */
                    QString Help();

                private:
                    /*!
                     * Register the Tcl command sim.
                     * Added: 19.11.2026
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
