#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Behavior/Python/CreateProjectDesign.h>

namespace AL_Behavior
{
    namespace Python
    {
        CreateProjectDesign::CreateProjectDesign(const VLNV& vlnv)
            : _Vlnv(vlnv)
        {

        }

        QStringList CreateProjectDesign::GetArguments()
        {
            QStringList arguments;
            
            //py name
            arguments.append(AwmProperties::Inst()->getPyName__Project__script__design__gen_xmls());

            //vendor
            arguments.append(AwmConst::Inst()->getArgName_vlnv_vendor());
            arguments.append(_Vlnv.getVendor());

            //library
            arguments.append(AwmConst::Inst()->getArgName_vlnv_library());
            arguments.append(_Vlnv.getLibrary());

            //name
            arguments.append(AwmConst::Inst()->getArgName_vlnv_name());
            arguments.append(_Vlnv.getName());

            //version
            arguments.append(AwmConst::Inst()->getArgName_vlnv_version());
            arguments.append(_Vlnv.getVersion());

            //project path
            arguments.append(AwmConst::Inst()->getArgName_prjpath());
            arguments.append(AwmProperties::Inst()->Project_Default()->Dir());

            return arguments;
        }

        void CreateProjectDesign::ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus)
        {
            bool bFlag;

            Base::ProcCb_finished(exitCode, exitStatus);

            if (exitCode == 0)
            {
                //emit AwmSignal::GetInst()->signalLogApp("Success: Create Project Design");
                bFlag = true;
            }
            else {
                //emit AwmSignal::GetInst()->signalLogApp("FAIL: Create Project Design");
                bFlag = false;
            }

            emit AwmSignal2::GetInst()->signalProjectNewDesignDone(bFlag, _Vlnv);
        }
    }
};

