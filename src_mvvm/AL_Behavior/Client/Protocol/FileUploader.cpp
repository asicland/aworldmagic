#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Client/Protocol/FileUploader.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Protocol
        {
            FileUploader::FileUploader(
                EWorkType eWorkType, 
                const QString& localPathFileName, 
                const QString& remotePathFileName) :
                _eWorkType(eWorkType)
                , _LocalPathFileName(localPathFileName)
                , _RemotePathFileName(remotePathFileName)
            {

                
            }

            bool FileUploader::Run(QSharedPointer<Protocol::Wire> wire)
            {
                return wire->FileUpload(_LocalPathFileName, _RemotePathFileName);
            }

            const QString& FileUploader::LocalPathFileName()
            {
                return _LocalPathFileName;
            }

            const QString& FileUploader::RemotePathFileName()
            {
                return _RemotePathFileName;
            }

        };  // end of 'namespace Protocol'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'

