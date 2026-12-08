#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Behavior/Python/CreateProject.h>

namespace AL_Behavior
{
    namespace Python
    {
        CreateProject::CreateProject(const QString& prjName, const QString& vendorName, const QString verString, ECpuType cpuType)
            : _ProjectName(prjName)
            , _VendorName(vendorName)
            , _VerString(verString)
            , _CpuType(cpuType)
        {

        }

        QStringList CreateProject::GetArguments()
        {
            QStringList arguments;
            
            //py name
            arguments.append(AwmProperties::Inst()->getPyName__AMagic_core_global__script__project__create());

            //project name
            arguments.append(AwmConst::Inst()->getArgName_prjpath());
            arguments.append(AwmProperties::Inst()->getDir_AMagic_project(_ProjectName));

            //vendor name
            arguments.append(AwmConst::Inst()->getArgName_vlnv_vendor());
            arguments.append(_VendorName);

            ///version 
            arguments.append(AwmConst::Inst()->getArgName_vlnv_version());
            arguments.append(_VerString);

            if (_CpuType != ECpuType::Unknown) {
                arguments.append(AwmConst::Inst()->getArgName_cpu_type());
                arguments.append(AwmConst::Inst()->GetECpuTypeToPyArgString(_CpuType));
            }

            return arguments;
        }

        void CreateProject::ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus)
        {
            bool bFlag;

            Base::ProcCb_finished(exitCode, exitStatus);

            if (exitCode == 0)
            {
                emit AwmSignal::GetInst()->signalLogApp("Create Project Success");
                bFlag = true;
            }
            else {
                emit AwmSignal::GetInst()->signalLogApp("Create Project FAILED!!");
                bFlag = false;
            }

            emit AwmSignal2::GetInst()->signalProjectCreateDone(
                bFlag,
                _ProjectName,
                _VendorName,
                _VerString,
                EProjectVersionType::Ver_0,
                _CpuType,
                AwmProperties::Inst()->getDir_AMagic_project(_ProjectName),
                QString());
        }
    }
};

