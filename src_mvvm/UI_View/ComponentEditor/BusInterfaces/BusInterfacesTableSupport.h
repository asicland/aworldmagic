#pragma once

#include <UI_View/BuildOptionsH.h>
#include <UI_View/Base.h>

namespace UI_View
{
	namespace ComponentEditor
	{
		class UI_VIEW_EXPORT BusInterfacesTableSupport : public Base
		{
			Q_OBJECT

		private:

		public:
			BusInterfacesTableSupport(QWidget* parent);

		private slots:
			void slotFilterStringSent(QString var);

		signals:
			void signalBusInterfacesFilterStringSent(QString filterString);
		};
		
	} // end of 'namespace ComponentEditor'
} // end of 'namespace UI_View'

