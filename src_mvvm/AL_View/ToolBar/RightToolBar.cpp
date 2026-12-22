#include <AL_View/BuildOptions.h>
#include <AL_Model/Enum/MainMenu.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_View/ToolBar/RightToolBar.h>

#include <QVariant>

namespace AL_View
{
	// Changed: 02.09.2026 — Expose toolBarHostId like MainToolBar so ToolButtonDesignIcon
	// can filter signalMenuRequestEnabled/Checked without ReferenceError (parent may be null → 0).
	RightToolBar::RightToolBar(QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent)
		: Base(QUrl("qrc:/qml/ToolBar/RightToolBar.qml"), viewModel, parent)

	{
		//this->setMinimumHeight(30);
		//this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
		// Changed: 22.12.2026 — Set AwmSignal/toolBarHostId before LoadQml so
		// ToolButtonDesignIcon Connections can resolve those context properties.
		this->rootContext()->setContextProperty("AwmSignal", AwmSignal::GetInst());
		// Broadcast host id when parent is null (factory creates RightToolBar with nullptr). Added: 02.09.2026
		this->rootContext()->setContextProperty(
			"toolBarHostId",
			QVariant::fromValue(reinterpret_cast<quintptr>(parent)));

		// Changed: 22.12.2026 — Keep the right QToolBar from collapsing when QML sizeHint is empty.
		this->setMinimumWidth(36);
		this->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
		this->LoadQml();
	}

}; // end of 'namespace AL_UI'
