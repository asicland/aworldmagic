
#include <UI_View/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include "WirePortsTableSupport.h"


namespace UI_View
{
	WirePortsTableSupport::WirePortsTableSupport(QWidget* parent)
		: Base(QUrl("qrc:/UI_View/ComponentEditor/ports/WirePortsTableSupport.qml"), parent)
	{
		this->rootContext()->setContextProperty("ModelData", (QAbstractItemModel*)nullptr);

		// Connect to statusChanged signal to know when QML is ready
		//connect(this, &QQuickWidget::statusChanged, this, &WirePortsTableSupport::onStatusChanged);

		QQuickItem* rootObject = this->rootObject();
		if (rootObject) {
			QObject* qmlObject = qobject_cast<QObject*>(rootObject);
			if (qmlObject) {
				// Connect the QML signal to C++ slot
				// Note: QML string parameter will be automatically converted to QVariant
				connect(qmlObject, SIGNAL(signalFilterStringSent(QString)), this, SLOT(slotFilterStringSent(QString)), Qt::QueuedConnection);
			}
		}
	}
	
	void WirePortsTableSupport::slotFilterStringSent(QString filterString)
	{
		emit AwmSignal2::GetInst()->signalComponentEditorPortWireFilterStringSent(filterString);
		emit AwmSignal2::GetInst()->signalComponentEditorPortWireModelUpdate();
	}

} // end of 'namespace AL_UI'



