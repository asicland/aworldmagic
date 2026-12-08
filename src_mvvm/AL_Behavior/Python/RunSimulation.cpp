#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Behavior/Python/RunSimulation.h>

namespace AL_Behavior
{
    namespace Python
    {
        RunSimulation::RunSimulation(const QString& prjPath, const VLNV& vlnv)
            : _ProjectPath(prjPath)
            , _Vlnv(vlnv)
        {

        }

        QStringList RunSimulation::GetArguments()
        {
            QStringList arguments;

            //py name
            arguments.append(AwmProperties::Inst()->getPyName__AMagic_core_global__script__simuation__run());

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

            
            return arguments;
        }

        void RunSimulation::ProcCb_readyReadStandardOutput()
        {
            while (this->GetProcess()->canReadLine())
            {
                QString output = this->GetProcess()->readLine();
                //ALOGD("output=[" << output << "]");
                emit AwmSignal::GetInst()->signalLogSimulator(output);
            }
        }

        void RunSimulation::ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus)
        {
            bool bFlag;

            Base::ProcCb_finished(exitCode, exitStatus);

            if (exitCode == 0)
            {
                emit AwmSignal::GetInst()->signalLogApp("Simulation Success");
                bFlag = true;
            }
            else {
                emit AwmSignal::GetInst()->signalLogApp("Simulation FAILED!!");
                bFlag = false;
            }
        }
    }
};

