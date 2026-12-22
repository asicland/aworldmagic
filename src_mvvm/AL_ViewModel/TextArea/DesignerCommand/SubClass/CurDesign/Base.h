#pragma once

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            class Manager;

            namespace CurDesign
            {
                class Base : public DesignerCommand::Base
                {
                    friend class AL_ViewModel::TextArea::DesignerCommand::Manager;

                public:
                    /*!
                     * Usage text for the curdesign command.
                     * Added: 17.12.2026
                     *
                     * Lists vlnv, adhoc_connection, and bus_connection.
                     * Details are printed by help curdesign SUBCOMMAND.
                     *
                     * @return Short usage string for the curdesign command set.
                     */
                    QString Help();

                private:
                    /*!
                     * Register the Tcl command curdesign.
                     * Added: 17.12.2026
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
