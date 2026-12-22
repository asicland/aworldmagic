#include <AL_View/BuildOptions.h>
#include <AL_View/TextArea/DesignerShell.h>

namespace AL_View
{
    namespace TextArea
    {
        DesignerShell::DesignerShell(QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent)
            : Base(QUrl("qrc:/qml/TextArea/DesignerShell.qml"), viewModel, parent)
        {
            // Changed: 22.12.2026 — Load QML after TextArea::Base sets ClipboardHelper.
            this->LoadQml();
        };

    }
};

