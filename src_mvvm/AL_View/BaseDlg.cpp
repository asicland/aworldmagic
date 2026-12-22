#include <AL_View/BuildOptions.h>
#include <AL_View/BaseDlg.h>

namespace AL_View
{
	BaseDlg::BaseDlg(QUrl qmlUrl, 
		QSharedPointer<AL_Interface::ViewModel> viewModel, 
		QWidget* parent, 
		const QString& name,
		int dlgWidth, int dlgHeight
	)
		: Base(qmlUrl, viewModel, parent, name)
	{
		this->setFixedSize(dlgWidth, dlgHeight);
		// Changed: 22.12.2026 — Load QML after Base context setup and dialog size.
		this->LoadQml();
	}

	
}; // end of 'namespace AL_View'


