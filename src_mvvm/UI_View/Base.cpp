#include <UI_View/BuildOptions.h>
#include <UI_View/Base.h>

namespace UI_View
{
	Base::Base(QUrl qmlUrl, QWidget* parent, const QString& name)
		: QQuickWidget(parent)
		, _Name(name)
	{
		// Set the QML source file
		this->setSource(qmlUrl);

		// Optional: Set resize mode
		this->setResizeMode(QQuickWidget::SizeRootObjectToView);

		// Optional: Expose C++ objects to QML
		//qmlWidget_->rootContext()->setContextProperty("widgetWindow", this);

		//_TreeFilter->setSourceModel(_DataModel);
		//const QAbstractItemModel *modelData = viewModel->GetModelData();
		//if (modelData != nullptr)
		//{
			//this->rootContext()->setContextProperty("ModelData", (QAbstractItemModel*)modelData);
		//}

	}

	QString Base::GetName()
	{
		return _Name;
	}

	
}; // end of 'namespace AL_View'


