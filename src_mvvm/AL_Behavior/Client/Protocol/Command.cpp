#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Client/Protocol/Command.h>

#define INVALID_PID_VALUE  -1

namespace AL_Behavior
{
    namespace Client
    {
        namespace Protocol
        {
            Command::Command(EWorkType eWorkType, const QString& cmd) :
                _eWorkType(eWorkType)
                , _CmdString(cmd)
                , _LastPid(INVALID_PID_VALUE)
                , _eStatus(EStatus::None)
            {

                
            }

            QStringList Command::Run(QSharedPointer<Wire> wire)
            {
                QStringList resultStringList;

                Q_ASSERT(_eStatus == EStatus::None);

                //QStringList parts = cmd.trimmed().split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);
                //if (parts.isEmpty())
                //    return resultStringList;
                //QString prog = parts.takeFirst();
                //QString path = prog.contains(QLatin1Char('/')) ? prog : QStringLiteral("/usr/bin/") + prog;
                //int n = parts.size();
                int n = 0;
                
                //////////////////////
                //Send Command

                _eStatus = EStatus::TrySendCMD;

                if (!wire->WriteLine("CMD") || !wire->WriteLine(_CmdString.toUtf8()) || !wire->WriteLine(QByteArray::number(n))) {
                    ALOGD("FAIL");
                    return resultStringList;
                }

                //emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Info, QStringLiteral("[SendCommand] Cmd="));

                //////////////////////
                //Read PID
                _eStatus = EStatus::TryReadPID;

                qint32 pid;
                if (!wire->ReadPID(pid)) {
                    ALOGD("FAIL");
                    return resultStringList;
                }
                _LastPid = pid;
                //emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Info, QStringLiteral("[SendCommand] PID=%1").arg(pid));

                //////////////////////
                //Read OUT
                _eStatus = EStatus::TryReadOUT;
                resultStringList = wire->ReadOUT();

                _eStatus = EStatus::Finish;
                //emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Info, QStringLiteral("[SendCommand] Fishsh=%1").arg(pid));

                return resultStringList;
            }

            qint32 Command::GetLastPid()
            {
                return _LastPid;
            }

            bool Command::IsValidLastPid()
            {
                return _LastPid != INVALID_PID_VALUE;
            }

            bool Command::IsTryRun()
            {
                return _eStatus != EStatus::None;
            }

            bool Command::IsFinish()
            {
                return _eStatus == EStatus::Finish;
            }

            QString Command::GetCommandString()
            {
                return _CmdString;
            }

        };  // end of 'namespace Protocol'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'

