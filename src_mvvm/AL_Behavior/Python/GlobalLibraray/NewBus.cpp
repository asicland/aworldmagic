#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>

#include "NewBus.h"

namespace AL_Behavior
{
    namespace Python
    {
        namespace GlobalLibrary
        {
            NewBus::NewBus(const VLNV& vlnv) :
                _Vlnv(vlnv)
            {

            }

            QStringList NewBus::GetArguments()
            {
                QStringList arguments;

                //py name
                arguments.append(AwmProperties::Inst()->getPyName__AMagic_core_global__script__global_library__io_gen_xmls());
                                
                //vendor
                arguments.append(AwmConst::Inst()->getArgName_vlnv_vendor());
                arguments.append(_Vlnv.getVendor());

                //library
                arguments.append(AwmConst::Inst()->getArgName_vlnv_library());
                arguments.append(_Vlnv.getLibrary());

                //name
                arguments.append(AwmConst::Inst()->getArgName_vlnv_name());
                arguments.append(_Vlnv.getName());

                ///version 
                arguments.append(AwmConst::Inst()->getArgName_vlnv_version());
                arguments.append(_Vlnv.getVersion());
                
                return arguments;
            }

            void NewBus::ProcCb_readyReadStandardOutput()
            {
                while (this->GetProcess()->canReadLine())
                {
                    QString output = this->GetProcess()->readLine();
                    ALOGD("output=[" << output << "]");
                    //emit AwmSignal::GetInst()->signalLogGlobalLibraryNewBus(output);
                    //emit AwmSignal::GetInst()->signalLogApp(output);
                }
            }

            void NewBus::ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus)
            {
                bool bFlag;

                Base::ProcCb_finished(exitCode, exitStatus);

                if (exitCode == 0)
                {
                    emit AwmSignal::GetInst()->signalLogApp("GlobalLibrary/NewBus was successful.");
                    emit AwmSignal2::GetInst()->signalGlobalLibraryNewBusAddDone(_Vlnv);
                    bFlag = true;
                }
                else {
                    emit AwmSignal::GetInst()->signalLogError("GlobalLibrary/NewBus was failed!!");
                    bFlag = false;
                }
            }

        } // end of 'namespace GlobalLibrary'
    
    } // end of 'namespace Python'

} // end of 'namespace AL_Behavior'

