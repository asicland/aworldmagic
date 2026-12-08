#pragma once

#include <AL_View/BuildOptionsH.h>
#include <AL_View/Base.h>


namespace AL_View
{
	namespace Project
	{
		class AL_VIEW_EXPORT Design : public Base
		{
			Q_OBJECT

		public:
			Design(QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent);
		};
	}
};

