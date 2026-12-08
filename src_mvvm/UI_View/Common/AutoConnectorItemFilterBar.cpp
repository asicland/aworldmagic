#include <UI_View/BuildOptions.h>
#include "AutoConnectorItemFilterBar.h"

namespace UI_View
{
	//-----
	// Function: AutoConnectorItemFilterBar::AutoConnectorItemFilterBar()
	// Date: 29.10.2026
	// Host the two-row Connect-dialog filter QML and keep the result local.
	//-----
	AutoConnectorItemFilterBar::AutoConnectorItemFilterBar(QWidget* parent)
		: Base(QUrl("qrc:/UI_View/Common/AutoConnectorItemFilterBar.qml"), parent)
	{
		this->rootContext()->setContextProperty("ModelData", (QAbstractItemModel*)nullptr);

		// Two rows (entry + Current Filter) under a narrow component list. Added: 29.10.2026
		this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
		this->setFixedHeight(80);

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
	// Function: AutoConnectorItemFilterBar::AppliedFilter()
	// Date: 29.10.2026
	// Read the QML Current Filter so a rebuilt list proxy can keep it.
	//-----
	QString AutoConnectorItemFilterBar::AppliedFilter() const
	{
		QObject* rootItem = this->rootObject();
		if (!rootItem)
		{
			return QString();
		}

		return rootItem->property("lastAppliedFilter").toString();
	}

	//-----
	// Function: AutoConnectorItemFilterBar::slotFilterStringSent()
	// Date: 29.10.2026
	// Publish the filter to this list only.
	//-----
	void AutoConnectorItemFilterBar::slotFilterStringSent(QString filterString)
	{
		emit signalItemFilterStringSent(filterString);
	}

}
