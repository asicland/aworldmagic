
#include <AL_View/BuildOptions.h>
#include <AL_View/TextArea/Log.h>


namespace AL_View
{
	namespace TextArea
	{
		Log::Log(QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent)
			: Base(QUrl("qrc:/qml/TextArea/LogFast.qml"), viewModel, parent)
		{
			// Changed: 22.12.2026 — Load QML after TextArea::Base sets ClipboardHelper.
			this->LoadQml();
		}

	}

} // end of 'namespace AL_UI'



