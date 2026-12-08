
#include <AL_View/BuildOptions.h>
#include <AL_Model/Enum/MainMenu.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_View/ToolBar/MainToolBar.h>

#include <QVariant>

namespace AL_View
{
	MainToolBar::MainToolBar(QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent) 
		: Base(QUrl("qrc:/qml/ToolBar/MainToolBar.qml"), viewModel, parent)

	{
		//this->setSource(QUrl("qrc:/qml/ToolBar/MainToolBar.qml"));
		//this->setResizeMode(QQuickWidget::SizeRootObjectToView);
		//this->setMinimumHeight(30);
		//this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

		this->rootContext()->setContextProperty("AwmSignal", AwmSignal::GetInst());
		this->rootContext()->setContextProperty(
			"toolBarHostId",
			QVariant::fromValue(reinterpret_cast<quintptr>(parent)));
	}

}; // end of 'namespace AL_UI'

