#include <AL_View/BuildOptions.h>
#include <AL_View/Base.h>

namespace AL_View
{
	Base::Base(QUrl qmlUrl, QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent, const QString& name)
		: AL_Interface::View(parent)
		, _ViewModel(viewModel)
		, _Name(name)
		, _QmlUrl(qmlUrl)
	{
		// Changed: 09.09.2026 — Expose Debug/Release to QML before setSource so trees can gate logs.
		// Changed: 22.12.2026 — Keep setSource out of the constructor; LoadQml() runs after
		// derived classes set the remaining context properties.
#ifdef QT_DEBUG
		const bool isDebugBuild = true;
#else
		const bool isDebugBuild = false;
#endif
		this->rootContext()->setContextProperty(QStringLiteral("IsDebugBuild"), isDebugBuild);
	}

	//-----
	// Function: Base::LoadQml()
	// Date: 22.12.2026
	// Set ModelData/ViewModel, then load QML. Log QQuickWidget errors for Release diagnosis.
	//-----
	void Base::LoadQml()
	{
		// Changed: 22.12.2026 — Bind ModelData before setSource so tree QML sees the model
		// during component completion.
		const QAbstractItemModel *modelData = _ViewModel->GetModelData();
		if (modelData != nullptr)
		{
			this->rootContext()->setContextProperty("ModelData", (QAbstractItemModel*)modelData);
			this->rootContext()->setContextProperty("ViewModel", _ViewModel.get());
		}

		this->setResizeMode(QQuickWidget::SizeRootObjectToView);
		this->setSource(_QmlUrl);

		// Changed: 22.12.2026 — Release QQuickWidget hides QML errors; write them to the log.
		if (this->status() == QQuickWidget::Error)
		{
			const QList<QQmlError> qmlErrors = this->errors();
			for (const QQmlError& qmlError : qmlErrors)
			{
				qWarning() << "QML Error:" << qmlError.toString();
			}
		}

		QQuickItem* rootObject = this->rootObject();
		if (rootObject) {
			QObject* qmlObject = qobject_cast<QObject*>(rootObject);
			if (qmlObject) {
				_ViewModel->SetupSignal(qmlObject);
			}
		}
	}

	QString Base::GetName()
	{
		return _Name;
	}

	
}; // end of 'namespace AL_View'
