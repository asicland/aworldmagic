#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Interface/Model.h>

namespace AL_Model
{
	class AL_MODEL_EXPORT Fpga : public AL_Interface::ModelFpga
	{
		Q_OBJECT

	private:
		QSharedPointer<AL_AwmApi::FPGAHandler> _FpgaHandler;
		QScopedPointer<QFutureWatcher<void>> _reloadWatcher;

	public:
		Fpga(QSharedPointer<MessageMediator> mediator);

	public:
		virtual QSharedPointer<AL_AwmApi::FPGAHandler> GetFpgaHandler() override;

	};
}