#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>

#include "BuildAndRunTestCase.h"

namespace AL_Behavior
{
    namespace Python
    {
        namespace Simulation
        {
            BuildAndRunTestCase::BuildAndRunTestCase(const QString& prjPath, const VLNV& vlnv, const QStringList& tcNameList)
                : _ProjectPath(prjPath)
                , _Vlnv(vlnv)
                , _TcNameList(tcNameList)
            {

            }

            QStringList BuildAndRunTestCase::GetArguments()
            {
                QStringList arguments;

                //py name
                arguments.append(AwmProperties::Inst()->getPyName__AMagic_core_global__script__simuation__build_and_run_testcase());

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

            void BuildAndRunTestCase::ProcCb_readyReadStandardOutput()
            {
                while (this->GetProcess()->canReadLine())
                {
                    QString output = this->GetProcess()->readLine();
                    ALOGD("output=[" << output << "]");
                    emit AwmSignal::GetInst()->signalLogSimulatorBuildAndRunTestCase(output);
                }
            }

            void BuildAndRunTestCase::ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus)
            {
                bool bFlag;

                Base::ProcCb_finished(exitCode, exitStatus);

                if (exitCode == 0)
                {
                    emit AwmSignal::GetInst()->signalLogApp("BuildAndRunTestCase Success");
                    bFlag = true;
                }
                else {
                    emit AwmSignal::GetInst()->signalLogApp("BuildAndRunTestCase FAILED!!");
                    bFlag = false;
                }
            }
        }
    }
};

