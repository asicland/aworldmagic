#pragma once

#include <AL_View/BuildOptionsH.h>
#include <AL_View/TextArea/Base1.h>

namespace AL_View
{
	namespace TextArea
	{
		class AL_VIEW_EXPORT Log : public Base
		{
			Q_OBJECT

		private:

		public:
			Log(QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent);
		};

	}
}

