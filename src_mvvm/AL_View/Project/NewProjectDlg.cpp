#include <AL_View/BuildOptions.h>
#include <AL_View/Project/NewProjectDlg.h>

namespace AL_View
{
	namespace Project
	{
		NewProjectDlg::NewProjectDlg(QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent)
			: BaseDlg(QUrl("qrc:/qml/Project/NewProjectDlg.qml"), 
				viewModel, 
				parent, 
				"New Project",
				// Changed: 25.08.2026 — Taller dialog so SOC Name + error text do not clip Create/Cancel.
				480, 350
			)
		{
			

		}

	}
};

