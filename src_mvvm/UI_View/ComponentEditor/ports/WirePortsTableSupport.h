#pragma once

#include <UI_View/BuildOptionsH.h>
#include <UI_View/Base.h>

namespace UI_View
{
	class UI_VIEW_EXPORT WirePortsTableSupport : public Base
	{
		Q_OBJECT

	private:

	public:
		WirePortsTableSupport(QWidget* parent);

		

	private slots:
		void slotFilterStringSent(QString var);
	};

}

