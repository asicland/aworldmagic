#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>

#include "SyncRemoteProject.h"

namespace AL_Behavior
{
    namespace Python
    {
        namespace Simulation
        {
            SyncRemoteProject::SyncRemoteProject(const QString& prjPath, const VLNV& vlnv)
                : _ProjectPath(prjPath)
                , _Vlnv(vlnv)
            {

            }

            QStringList SyncRemoteProject::GetArguments()
            {
                QStringList arguments;

                //py name
                arguments.append(AwmProperties::Inst()->getPyName__AMagic_core_global__script__simuation__sync_remoteproject());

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

            void SyncRemoteProject::ProcCb_readyReadStandardOutput()
            {
                while (this->GetProcess()->canReadLine())
                {
                    QString output = this->GetProcess()->readLine();
                    ALOGD("output=[" << output << "]");
                    emit AwmSignal::GetInst()->signalLogSimulatorSyncRemoteProject(output);
                }
            }

            void SyncRemoteProject::ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus)
            {
                bool bFlag;

                Base::ProcCb_finished(exitCode, exitStatus);

                if (exitCode == 0)
                {
                    emit AwmSignal::GetInst()->signalLogApp("SyncRemoteProject Success");
                    bFlag = true;
                }
                else {
                    emit AwmSignal::GetInst()->signalLogApp("SyncRemoteProject FAILED!!");
                    bFlag = false;
                }

                //emit AwmSignal2::GetInst()->signalProjectCreateDone(bFlag, _ProjectName, _VendorName, _VerString);
            }
        }
    }
};

