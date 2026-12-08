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
            class FileDownloader
            {
            private:
                EWorkType _eWorkType;
                QString _RemotePathFileName;
                QString _LocalPathFileName;

            public:
                explicit FileDownloader(EWorkType eWorkType, const QString& remotePathFileName, const QString& localPathFileName);

            public:
                bool Run(QSharedPointer<Protocol::Wire> wire);
                bool GetFileData(QSharedPointer<Protocol::Wire> wire, qint64 pos, qint64 rdSize, /*OUT*/QByteArray& byteArr);
                qint64 GetFileSize(QSharedPointer<Protocol::Wire> wire);

                const QString& LocalPathFileName();
            };

        };  // end of 'namespace Protocol'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'

