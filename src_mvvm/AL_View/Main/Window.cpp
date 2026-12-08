#include <AL_View/BuildOptions.h>
#include <AL_View/Main/Window.h>

namespace AL_View
{
    namespace Main
    {
        Window::Window(QSharedPointer<AL_Interface::ViewModel> viewModel,
            QApplication* app, QMainWindow* wnd)
            : _ViewModel(viewModel)
        {

        }

    } // end of 'namespace Main'

} // end of 'namespace AL_View'

