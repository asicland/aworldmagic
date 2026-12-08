#include <UI_View/BuildOptions.h>
#include "AbsDefWirePortsTableSupport.h"

namespace UI_View
{
	//-----
	// Function: AbsDefWirePortsTableSupport::AbsDefWirePortsTableSupport()
	// Date: 29.10.2026
	// Host the Physical Ports filter QML and keep the result on a local signal.
	//-----
	AbsDefWirePortsTableSupport::AbsDefWirePortsTableSupport(QWidget* parent)
		: Base(QUrl("qrc:/UI_View/ComponentEditor/ports/WirePortsTableSupport.qml"), parent)
	{
		this->rootContext()->setContextProperty("ModelData", (QAbstractItemModel*)nullptr);

		// Keep the bar one row tall under the wire-port table. Added: 29.10.2026
		this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
		this->setFixedHeight(40);

		QQuickItem* rootItem = this->rootObject();
		if (rootItem)
		{
			QObject* qmlObject = qobject_cast<QObject*>(rootItem);
			if (qmlObject)
			{
				connect(qmlObject, SIGNAL(signalFilterStringSent(QString)),
					this, SLOT(slotFilterStringSent(QString)), Qt::QueuedConnection);
			}
		}
	}

	//-----
	// Function: AbsDefWirePortsTableSupport::ClearAppliedFilter()
	// Date: 29.10.2026
	// Reset the QML "Current Filter" label to "*".
	//-----
	void AbsDefWirePortsTableSupport::ClearAppliedFilter()
	{
		QObject* rootItem = this->rootObject();
		if (!rootItem)
		{
			return;
		}

		rootItem->setProperty("lastAppliedFilter", QString());
	}

	//-----
	// Function: AbsDefWirePortsTableSupport::slotFilterStringSent()
	// Date: 29.10.2026
	// Publish the filter to this absDef editor only.
	//-----
	void AbsDefWirePortsTableSupport::slotFilterStringSent(QString filterString)
	{
		emit signalAbsDefWirePortsFilterStringSent(filterString);
	}

}
