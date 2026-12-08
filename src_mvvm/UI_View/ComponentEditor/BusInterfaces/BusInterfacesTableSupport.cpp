
#include <UI_View/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include "BusInterfacesTableSupport.h"


namespace UI_View
{
	namespace ComponentEditor
	{
		BusInterfacesTableSupport::BusInterfacesTableSupport(QWidget* parent)
			: Base(QUrl("qrc:/UI_View/ComponentEditor/BusInterfaces/BusInterfacesTableSupport.qml"), parent)
		{
			this->rootContext()->setContextProperty("ModelData", (QAbstractItemModel*)nullptr);

			// Connect to statusChanged signal to know when QML is ready
			//connect(this, &QQuickWidget::statusChanged, this, &BusInterfacesTableSupport::onStatusChanged);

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

		void BusInterfacesTableSupport::slotFilterStringSent(QString filterString)
		{
			emit signalBusInterfacesFilterStringSent(filterString);
			emit AwmSignal2::GetInst()->signalComponentEditorBusInterfacesFilterStringSent(filterString);
			emit AwmSignal2::GetInst()->signalComponentEditorBusInterfacesModelUpdate();
		}

	}

} // end of 'namespace AL_UI'



