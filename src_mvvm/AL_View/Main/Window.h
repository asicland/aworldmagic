#pragma once

#include <AL_View/BuildOptionsH.h>
#include <AL_Interface/View.h>
#include <AL_Interface/ViewModel.h>

namespace AL_View
{
    namespace Main
    {
        class AL_VIEW_EXPORT Window : public AL_Interface::MainWindow
        {

        private:
            QSharedPointer<AL_Interface::ViewModel> _ViewModel;

        public:
            explicit Window(QSharedPointer<AL_Interface::ViewModel> viewModel, QApplication* app, QMainWindow* wnd);
        };
    }

};
