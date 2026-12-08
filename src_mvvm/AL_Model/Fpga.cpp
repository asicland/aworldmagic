#include <AL_Model/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>


#include <AL_Model/Fpga.h>

#include <AL_Comm/Behavior/Base.hpp>
#include <AL_Behavior/Factory.h>

namespace AL_Model
{
    Fpga::Fpga(QSharedPointer<MessageMediator> mediator) 
        : _reloadWatcher(new QFutureWatcher<void>(this))
    {
        AL_AwmApi::FPGAHandler::initialize(mediator.data());
        QSharedPointer<AL_AwmApi::FPGAHandler> fpga(AL_AwmApi::FPGAHandler::getInstance());

                
        _FpgaHandler = fpga;
        
        //connect(AwmSignal::GetInst(), &AwmSignal::signalFpgaCreateRun, this, &Fpga::slotFpgaCreateRun);
        //connect(AwmSignal::GetInst(), &AwmSignal::signalFpgaCreateDone, this, &Fpga::slotFpgaCreateDone);
        //connect(AwmSignal::GetInst(), &AwmSignal::signalFpgaManualReloadRun, this, &Fpga::slotFpgaManualReloadRun);
        

        connect(_reloadWatcher.get(), &QFutureWatcher<void>::finished, this, [this]() {
            emit AwmSignal::GetInst()->signalFpgaManualReloadDone(true);
            });
    }
        
    QSharedPointer<AL_AwmApi::FPGAHandler> Fpga::GetFpgaHandler()
    {
        return _FpgaHandler;
    }

    

} // end of 'namespace AL_Model'

