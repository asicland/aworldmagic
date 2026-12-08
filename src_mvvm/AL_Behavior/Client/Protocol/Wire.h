#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>
#include <AL_Behavior/Client/AwmSocket/Base_awmsock.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Protocol
        {
            class Wire
            {
            private:
                QSharedPointer<AwmSocket::Base> _Socket;
                EWorkType _eWorkType;

            public:
                explicit Wire(QSharedPointer<AwmSocket::Base> socket, EWorkType eWorkType);

            public:
                bool WriteLine(const QByteArray& line);
                QByteArray ReadLine();
                bool WriteSize64(qint64 value);
                bool ReadSize32(qint32& value);
                bool ReadPID(qint32& value);

                QStringList ReadOUT();
                qint64  FileDownloadReadFileSize(const QString& remotePathFileName);
                QByteArray FileDownloadReadFile(const QString& remotePathFileName, qint64 readPos, qint64 readSize);
                bool FileUpload(const QString& localPathFileName, const QString& remotePathFileName);

                void FlushReadBuffer();
            };

        };  // end of 'namespace Protocol'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'
