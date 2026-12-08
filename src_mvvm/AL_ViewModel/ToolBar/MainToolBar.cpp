#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_ViewModel/ToolBar/MainToolBar.h>

namespace AL_ViewModel
{
	MainToolBar::MainToolBar(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent)
		: Base(modelMain, parent)
	{
		connect(AwmSignal::GetInst(), &AwmSignal::signalDesignWidgetZoomChanged, this, &MainToolBar::slotDesignWidgetZoomChanged);

	}

	const QAbstractItemModel* MainToolBar::GetModelData()
	{
		return nullptr;
	}

	//-----
	// Function: MainToolBar::SetToolBarHostId()
	// Date: 02.11.2026
	// Stores the owning QMainWindow so design clicks target that window's tab.
	//-----
	void MainToolBar::SetToolBarHostId(quintptr toolBarHostId)
	{
		_ToolBarHostId = toolBarHostId;
	}

	void MainToolBar::SetupSignal(QObject* qmlObject)
	{
		connect(qmlObject, SIGNAL(signalNormalButtonClicked(int)), this, SLOT(slotNormalButtonClicked(int)));
		connect(qmlObject, SIGNAL(signalDesignButtonChecked(int,bool)), this, SLOT(slotDesignButtonChecked(int, bool)));
		connect(qmlObject, SIGNAL(signalDesignButtonClicked(int)), this, SLOT(slotDesignButtonClicked(int)));
	}

//-----
// Function: MainToolBar::slotNormalButtonClicked()
// Changed: 14.10.2026 — Drop Project Configure and Global Library Configure cases.
// Those actions remain on the menu only.
//-----
	void MainToolBar::slotNormalButtonClicked(int menuId)
	{
		EMainMenu eMenuId = (EMainMenu)menuId;

		switch (eMenuId) {

			case EMainMenu::File_Manual_Reload:
				// Changed: 09.09.2026 — Delegate to Window (close all tabs, then Busy + App Manual Reload).
				// Changed: 05.09.2026 — Same Busy Show as Menu, then App Manual Reload.
				emit AwmSignal2::GetInst()->signalWindowFileManualReload();
				break;

			case EMainMenu::File_Save_Current:
				emit AwmSignal2::GetInst()->signalWindowFileSaveCurrent();
				break;

			case EMainMenu::File_Save_All:
				emit AwmSignal2::GetInst()->signalWindowFileSaveAll();
				break;
		
		}

	}

	//-----
	// Function: MainToolBar::slotDesignButtonChecked()
	// Changed: 04.11.2026 — Pass this toolbar's window id so Select, Connect,
	// and the other draw-mode tools apply to that window's current tab.
	//-----
	void MainToolBar::slotDesignButtonChecked(int menuId, bool checked)
	{
		//ALOGD(QString("menuId=%1 checked=%2").arg((int)menuId).arg(checked));
		if (checked) {
			AwmSignal::GetInst()->signalMenuActionChecked((EMainMenu)menuId, _ToolBarHostId);
		}
		else {
			AwmSignal::GetInst()->signalMenuActionUnChecked((EMainMenu)menuId, _ToolBarHostId);
		}
	}

	//-----
	// Function: MainToolBar::slotDesignButtonClicked()
	// Changed: 02.11.2026 — Pass this toolbar's window id so Add Column, zoom,
	// and the Verilog generator apply to that window's current tab.
	//-----
	void MainToolBar::slotDesignButtonClicked(int menuId)
	{
		emit AwmSignal::GetInst()->signalMenuActionClick((EMainMenu)menuId, _ToolBarHostId);
	}

	void MainToolBar::slotDesignWidgetZoomChanged()
	{
		ALOGD("slotDesignWidgetZoomChanged ^^^^^^^^^^^^^^^^^^^");
	}
	
	
}; // end of 'namespace AL_ViewModel'

