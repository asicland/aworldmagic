#include <AL_View/BuildOptions.h>
#include <AL_View/Base.h>

namespace AL_View
{
	Base::Base(QUrl qmlUrl, QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent, const QString& name)
		: AL_Interface::View(parent)
		, _ViewModel(viewModel)
		, _Name(name)
	{
		// Changed: 09.09.2026 — Expose Debug/Release to QML before setSource so trees can gate logs.
#ifdef QT_DEBUG
		const bool isDebugBuild = true;
#else
		const bool isDebugBuild = false;
#endif
		this->rootContext()->setContextProperty(QStringLiteral("IsDebugBuild"), isDebugBuild);

		// Set the QML source file
		this->setSource(qmlUrl);

		// Optional: Set resize mode
		this->setResizeMode(QQuickWidget::SizeRootObjectToView);

		// Optional: Expose C++ objects to QML
		//qmlWidget_->rootContext()->setContextProperty("widgetWindow", this);

		//_TreeFilter->setSourceModel(_DataModel);
		const QAbstractItemModel *modelData = viewModel->GetModelData();
		if (modelData != nullptr)
		{
			this->rootContext()->setContextProperty("ModelData", (QAbstractItemModel*)modelData);
			this->rootContext()->setContextProperty("ViewModel", viewModel.get());
		}

		// Connect the QML signal to C++ slot
		QQuickItem* rootObject = this->rootObject();
		if (rootObject) {
			// Cast to QObject* explicitly
			QObject* qmlObject = qobject_cast<QObject*>(rootObject);
			if (qmlObject) {
				viewModel->SetupSignal(qmlObject);
			}
		}

	}

	QString Base::GetName()
	{
		return _Name;
	}

	
}; // end of 'namespace AL_View'


