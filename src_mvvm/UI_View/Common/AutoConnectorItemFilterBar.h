#pragma once

#include <UI_View/BuildOptionsH.h>
#include <UI_View/Base.h>

namespace UI_View
{
	/*!
	 * Two-row name filter bar for one Connect component instances list.
	 * Emits only a local signal so an open Component Editor is not filtered.
	 * Added: 29.10.2026
	 */
	class UI_VIEW_EXPORT AutoConnectorItemFilterBar : public Base
	{
		Q_OBJECT

	public:
		/*!
		 * Load the Connect-dialog filter QML.
		 * Added: 29.10.2026
		 *
		 * @param [in] parent Owner widget.
		 */
		AutoConnectorItemFilterBar(QWidget* parent);

		/*!
		 * Text shown as Current Filter. Empty means the bar displays "*".
		 * Added: 29.10.2026
		 *
		 * @return The last string the user sent. Empty when no filter is applied.
		 */
		QString AppliedFilter() const;

	signals:
		//! Emitted when the user sends a filter string from this bar. Added: 29.10.2026
		void signalItemFilterStringSent(QString filterString);

	private slots:
		/*!
		 * Forward the QML filter string to signalItemFilterStringSent.
		 * Added: 29.10.2026
		 *
		 * @param [in] filterString Text the user sent. Empty shows every list row.
		 */
		void slotFilterStringSent(QString filterString);
	};

}
