#include <AL_View/BuildOptions.h>
#include <AL_View/Project/LibraryTree.h>

namespace AL_View
{
	namespace Project
	{
		LibraryTree::LibraryTree(QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent)
			: Base(QUrl("qrc:/qml/Project/LibraryTree.qml"), viewModel, parent)

		{
			// Changed: 22.12.2026 — Load QML after Base can bind ModelData in LoadQml().
			this->LoadQml();
		}

	}
};

