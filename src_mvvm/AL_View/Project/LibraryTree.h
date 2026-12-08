#pragma once

#include <AL_View/BuildOptionsH.h>
#include <AL_View/Base.h>

namespace AL_View
{
	namespace Project
	{
		class AL_VIEW_EXPORT LibraryTree : public Base
		{
			Q_OBJECT

		public:
			LibraryTree(QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent);
		};
	}
};

