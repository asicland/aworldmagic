#include <AL_View/BuildOptions.h>
#include <AL_View/Project/Design.h>


namespace AL_View
{
	namespace Project
	{
		Design::Design(QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent)
			: Base(QUrl("qrc:/qml/Project/Design.qml"), viewModel, parent)
		{
			// Changed: 22.12.2026 — Load QML after Base can bind ModelData in LoadQml().
			this->LoadQml();
		}
	}

};
