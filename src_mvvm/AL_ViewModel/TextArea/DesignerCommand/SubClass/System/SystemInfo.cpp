#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/AwmConst.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/System/SystemInfo.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace SystemCommand
            {
                SystemInfo::SystemInfo()
                {
                }

                SystemInfo::SystemInfo(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                    Q_UNUSED(modelMain)
                }

                QString SystemInfo::Help()
                {
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  system info\n"
                        "\n"
                        "Show AwmConst runtime environment (layout, paths, user, platform).\n");

                    return helpText;
                }

                QPair<int, QString> SystemInfo::Execute(int argc, const char* argv[])
                {
                    Q_UNUSED(argc)
                    Q_UNUSED(argv)

                    const AwmConst* awmConst = AwmConst::Inst();
                    if (awmConst == nullptr) {
                        return { TCL_ERROR, QString("[ ERROR ] | System - Info | AwmConst is not initialized.") };
                    }

                    const QString debugText = awmConst->IsDebug()
                        ? QStringLiteral("true")
                        : QStringLiteral("false");

                    const QString resultText = QString(
                        "[ SYSTEM ] | System - Info\n"
                        "    BaseLayOutName      : %1\n"
                        "    AwmDataRootPath     : %2\n"
                        "    AwmDataRootPath_ini : %3\n"
                        "    OrganizationName    : %4\n"
                        "    UserID              : %5\n"
                        "    MachineName         : %6\n"
                        "    OsPlatformName      : %7\n"
                        "    IsDebug             : %8")
                        .arg(awmConst->GetBaseLayOutName())
                        .arg(awmConst->GetAwmDataRootPath())
                        .arg(awmConst->GetAwmDataRootPath_ini())
                        .arg(awmConst->GetOrganizationName())
                        .arg(awmConst->GetUserID())
                        .arg(awmConst->GetMachineName())
                        .arg(awmConst->GetOsPlatformName())
                        .arg(debugText);

                    return { TCL_OK, resultText };
                }
            }
        }
    }
}
