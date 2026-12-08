#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            Base::Base(const QString& commandString, const QString& descString, Tcl_Interp* tcl_Interp, QString helpText) :
                _CommandString(commandString.toLower())
                , _DescString(descString)
                , _TCL_Interp(tcl_Interp)
                , _HelpText(helpText)
            {
                Tcl_CreateCommand(_TCL_Interp, 
                    _CommandString.toUtf8().constData(),
                    Tcl_CmdProc_Stub, 
                    /*clientData*/this, 
                    Tcl_CmdDeleteProc_Stub);
            }

            Tcl_Interp* Base::TCL_Interp()
            {
                return _TCL_Interp;
            }

            QString Base::GetCommandString() const
            {
                return _CommandString;
            }

            QString Base::GetDescString() const
            {
                return _DescString;
            }

            QString Base::GetHelpText() const
            {
                return _HelpText;
            }

            //-----
            // Function: Base::QueryHelp()
            // Date: 05.10.2026
            // Calls the command help branch as [command, "help", tail...].
            //-----
            QSharedPointer<ResponseR> Base::QueryHelp(int tailArgc, const char* tailArgv[])
            {
                // Command name and the help verb must outlive CmdProc. Added: 05.10.2026
                const QByteArray commandBytes = _CommandString.toUtf8();
                const QByteArray helpBytes = QByteArrayLiteral("help");
                QVector<const char*> argv;
                argv.reserve(2 + tailArgc);
                argv.append(commandBytes.constData());
                argv.append(helpBytes.constData());
                for (int index = 0; index < tailArgc; ++index)
                {
                    argv.append(tailArgv[index]);
                }

                // Changed: 05.10.2026 — data() is const char**; constData() is const char* const* and does not match CmdProc.
                return CmdProc(static_cast<int>(argv.size()), argv.data());
            }

            int Base::Tcl_CmdProc_Stub(void* clientData, Tcl_Interp* interp, int argc, const char* argv[])
            {
                Base* pObj = (Base*)clientData;
                int ret = pObj->Tcl_CmdProc(argc, argv);

                ALOGD("ret=" << ret);
                return ret;
            }

            void Base::Tcl_CmdDeleteProc_Stub(void* clientData)
            {
                Base* pObj = (Base*)clientData;
                pObj->CmdDeleteProc();
            }

            int Base::Tcl_CmdProc(int argc, const char* argv[])
            {
                int ret;
                QSharedPointer<ResponseR> response = this->CmdProc(argc, argv);

                if (response) {
                    QByteArray resultBytes = response->GetReportString().toUtf8();

                    // Creates Tcl_Obj with refcount = 0
                    Tcl_Obj* resultObj = Tcl_NewStringObj(resultBytes.constData(), resultBytes.size());
                    // TCL takes ownership, refcount becomes 1
                    Tcl_SetObjResult(_TCL_Interp, resultObj);

                    // resultObj is now owned by TCL interpreter
                    // You should NOT call Tcl_DecrRefCount() or delete it
                    // TCL will free it automatically when:
                    //   - Next command sets a new result
                    //   - Result is retrieved and no longer needed
                    //   - Interpreter is destroyed

                    ret = response->GetValue();
                }
                else 
                {
                    ret = TCL_ERROR;
                }
                
                return ret;
            }
        } // end of 'namespace DesignerCommand'
    }
}

