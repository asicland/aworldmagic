#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>
#include <AL_Behavior/Client/Protocol/Wire.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Protocol
        {
            class Command
            {
            private:
                enum class EStatus
                {
                    None,
                    TrySendCMD,
                    TryReadPID,
                    TryReadOUT,
                    Finish
                };

            private:
                EWorkType _eWorkType;
                QString _CmdString;
                qint32 _LastPid;
                EStatus _eStatus;

            public:
                explicit Command(EWorkType eWorkType, const QString& cmd);

            public:
                QStringList Run(QSharedPointer<Wire> wire);

                bool IsTryRun();
                bool IsFinish();
                
                qint32 GetLastPid();
                bool IsValidLastPid();

                QString GetCommandString();
            };

        };  // end of 'namespace Protocol'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'

