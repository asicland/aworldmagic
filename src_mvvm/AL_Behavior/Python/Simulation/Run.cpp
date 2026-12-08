#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>

#include "Run.h"

namespace AL_Behavior
{
    namespace Python
    {
        namespace Simulation
        {
            Run::Run(const QString& prjPath, const VLNV& vlnv, const QStringList& tcNameList)
                : _ProjectPath(prjPath)
                , _Vlnv(vlnv)
                , _TcNameList(tcNameList)
            {

            }

            QStringList Run::GetArguments()
            {
                QStringList arguments;

                //py name
                arguments.append(AwmProperties::Inst()->getPyName__AMagic_core_global__script__simuation__run_testcase());

                //project name
                arguments.append(AwmConst::Inst()->getArgName_prjpath());
                arguments.append(_ProjectPath);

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

                //test case
                arguments.append(AwmConst::Inst()->getArgName_simulation_tescase());
                
                if (_TcNameList.count() == 1) {
                    arguments.append(_TcNameList[0]);
                }
                else {
                    QString tcNames = "";
                    for (auto s : _TcNameList) {
                        tcNames += (s + ';');
                    }
                    arguments.append(tcNames);
                }

                return arguments;
            }

            void Run::ProcCb_readyReadStandardOutput()
            {
                while (this->GetProcess()->canReadLine())
                {
                    QString output = this->GetProcess()->readLine();
                    ALOGD("output=[" << output << "]");
                    emit AwmSignal::GetInst()->signalLogSimulatorRun(output);
                }
            }

            void Run::ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus)
            {
                bool bFlag;

                Base::ProcCb_finished(exitCode, exitStatus);

                if (exitCode == 0)
                {
                    emit AwmSignal::GetInst()->signalLogApp("Run Success");
                    bFlag = true;
                }
                else {
                    emit AwmSignal::GetInst()->signalLogApp("Run FAILED!!");
                    bFlag = false;
                }

                //emit AwmSignal2::GetInst()->signalProjectCreateDone(bFlag, _ProjectName, _VendorName, _VerString);
            }
        }
    }
};

