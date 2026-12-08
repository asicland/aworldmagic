#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Interface/Model.h>

#include <functional>


namespace AL_Model
{
	class AL_MODEL_EXPORT Main : public AL_Interface::ModelMain
	{
	private:
		//QSharedPointer<AL_AwmApi::FPGAHandler> _FPGAHandler;
		QSharedPointer<::MessageMediator> _MessageMediator;
		QSharedPointer<AL_KactusAPI::KactusAPI> _KactusAPI;

		QSharedPointer<AL_Interface::ModelGlobalLibrary> _ModelGlobalLibrary;
		QSharedPointer<AL_Interface::ModelProject> _ModelProject;
		QSharedPointer<AL_Interface::ModelFpga> _ModelFpga;
		QSharedPointer<AL_Interface::ModelWindow> _ModelWindow;
		QSharedPointer<AL_Interface::ModelTextAreaLog> _ModelTextAreaLog;

	public:
		Main();

	public:
		virtual QSharedPointer<::MessageMediator> MessageMediator();

		virtual QSharedPointer<AL_Interface::ModelGlobalLibrary> ModelGlobalLibrary() override;
		virtual QSharedPointer<AL_Interface::ModelProject>  ModelProject() override;
		virtual QSharedPointer<AL_Interface::ModelFpga>  ModelFpga() override;

		virtual QSharedPointer<AL_Interface::ModelWindow> ModelWindow() override;
		virtual QSharedPointer<AL_Interface::ModelTextAreaLog>  ModelTextAreaLog() override;

		virtual void RegisterMainWindow(QMainWindow* mainWindow, AL_UI::DrawingBoard* designTab);
	};
}