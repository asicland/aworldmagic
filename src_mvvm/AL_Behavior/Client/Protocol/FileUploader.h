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
            class FileUploader
            {
            private:
                EWorkType _eWorkType;
                QString _LocalPathFileName;
                QString _RemotePathFileName;

            public:
                explicit FileUploader(EWorkType eWorkType, const QString& localPathFileName, const QString& remotePathFileName);

            public:
                bool Run(QSharedPointer<Protocol::Wire> wire);

                const QString& LocalPathFileName();
                const QString& RemotePathFileName();
            };

        };  // end of 'namespace Protocol'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'

