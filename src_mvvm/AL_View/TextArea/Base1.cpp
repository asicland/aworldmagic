#include <AL_View/BuildOptions.h>
#include <AL_View/TextArea/Base1.h>

namespace AL_View
{
    namespace TextArea
    {
        Base::Base(QUrl url, QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent)
            : AL_View::Base(url, viewModel, parent)
            , _ClipboardHelper(QScopedPointer<ClipboardHelper>(new ClipboardHelper()))
        {

            this->rootContext()->setContextProperty("ClipboardHelper", _ClipboardHelper.get());
            // Changed: 22.12.2026 — ClipboardHelper must exist before Log/DesignerShell LoadQml().
        };

    }
};

