#include <AL_View/BuildOptions.h>
#include <AL_View/Project/File.h>


namespace AL_View
{
	namespace Project
	{
		File::File(QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent)
			: Base(QUrl("qrc:/qml/Project/File.qml"), viewModel, parent)
		{

		}
	}

};
