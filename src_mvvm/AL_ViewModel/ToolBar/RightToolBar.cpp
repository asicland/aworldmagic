#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_ViewModel/ToolBar/RightToolBar.h>

namespace AL_ViewModel
{
	RightToolBar::RightToolBar(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent)
		: Base(modelMain, parent)
	{
		

	}

	const QAbstractItemModel* RightToolBar::GetModelData()
	{
		return nullptr;
	}

	void RightToolBar::SetupSignal(QObject* qmlObject)
	{
		connect(qmlObject, SIGNAL(signalDesignButtonChecked(int, bool)), this, SLOT(slotDesignButtonChecked(int, bool)));
		connect(qmlObject, SIGNAL(signalDesignButtonClicked(int)), this, SLOT(slotDesignButtonClicked(int)));
	}

	void RightToolBar::slotDesignButtonChecked(int menuId, bool checked)
	{
		//ALOGD(QString("menuId=%1 checked=%2").arg((int)menuId).arg(checked));
		if (checked) {
			AwmSignal::GetInst()->signalMenuActionChecked((EMainMenu)menuId);
		}
		else {
			AwmSignal::GetInst()->signalMenuActionUnChecked((EMainMenu)menuId);
		}
	}

	//-----
	// Function: RightToolBar::slotDesignButtonClicked()
	// Changed: 02.11.2026 — Host id 0 keeps dock clicks on the primary board.
	//-----
	void RightToolBar::slotDesignButtonClicked(int menuId)
	{
		AwmSignal::GetInst()->signalMenuActionClick((EMainMenu)menuId, 0);
	}
	
}; // end of 'namespace AL_ViewModel'

