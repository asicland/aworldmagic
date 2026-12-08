#pragma once

#include <AL_View/BuildOptionsH.h>
#include <AL_View/Base.h>

namespace AL_View
{
	class AL_VIEW_EXPORT MainToolBar : public  Base
	{
		Q_OBJECT

	private:

	public:
		MainToolBar(QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent);

	};

}


