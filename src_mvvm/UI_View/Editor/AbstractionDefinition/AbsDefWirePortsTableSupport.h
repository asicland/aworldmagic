#pragma once

#include <UI_View/BuildOptionsH.h>
#include <UI_View/Base.h>

namespace UI_View
{
	/*!
	 * Bottom filter bar for an abstraction-definition Wire ports table.
	 * Reuses the Physical Ports filter QML and emits only a local signal.
	 * Added: 29.10.2026
	 */
	class UI_VIEW_EXPORT AbsDefWirePortsTableSupport : public Base
	{
		Q_OBJECT

	public:
		/*!
		 * Load the shared Wire ports filter QML.
		 * Added: 29.10.2026
		 *
		 * @param [in] parent Owner widget. The bar does not broadcast to Component Editor.
		 */
		AbsDefWirePortsTableSupport(QWidget* parent);

		/*!
		 * Clear the applied filter label so Current Filter shows "*".
		 * Added: 29.10.2026
		 *
		 * Does not change the table. The caller clears the proxy filter separately.
		 */
		void ClearAppliedFilter();

	signals:
		//! Emitted when the user sends a filter string from the QML bar. Added: 29.10.2026
		void signalAbsDefWirePortsFilterStringSent(QString filterString);

	private slots:
		/*!
		 * Forward the QML filter string to signalAbsDefWirePortsFilterStringSent.
		 * Added: 29.10.2026
		 *
		 * @param [in] filterString Text the user sent. Empty shows every wire row.
		 */
		void slotFilterStringSent(QString filterString);
	};

}
