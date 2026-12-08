#pragma once

#include <AL_View/BuildOptionsH.h>
#include <AL_View/BaseDlg.h>

namespace AL_View
{
	namespace Project
	{
		class AL_VIEW_EXPORT NewProjectDlg : public BaseDlg
		{
			Q_OBJECT

		public:
			NewProjectDlg(QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent);
		};
	}
};

