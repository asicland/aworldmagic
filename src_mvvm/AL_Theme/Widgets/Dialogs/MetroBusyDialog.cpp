#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroBusyDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroBusyHatchBar.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>

//-----
// Function: MetroBusyDialog::MetroBusyDialog()
// Date: 04.09.2026
// Changed: 05.09.2026 — Hide the percent QProgressBar; host MetroBusyHatchBar.
// Same chrome as Progress; hatch strip instead of range 0,0 chunk.
//-----
MetroBusyDialog::MetroBusyDialog(QWidget* parent,
    QString const& title,
    QString const& message,
    MetroDialogSettings const& settings)
    : MetroProgressDialog(parent, title, message, settings)
    , _HatchBar(nullptr)
{
    HidePercentBar();
    _HatchBar = new MetroBusyHatchBar(BottomHost());
    if (auto* bottomLayout = qobject_cast<QVBoxLayout*>(BottomHost()->layout()))
    {
        bottomLayout->addWidget(_HatchBar);
    }
}

//-----
// Function: MetroBusyDialog::ShowBusy()
// Date: 04.09.2026
// Same open() host as Progress::Show; do not shrink the 640x160 SetDialog size.
//-----
MetroProgressController* MetroBusyDialog::ShowBusy(QWidget* owner,
    QString const& title,
    QString const& message,
    MetroDialogSettings const& settings)
{
    auto* dialog = new MetroBusyDialog(nullptr, title, message, settings);
    auto* window = new MetroWidgetDialog(owner);
    window->SetShrinkToHintOnCenter(false);
    window->SetDialog(dialog);
    window->CenterOnOwner();

    MetroProgressController* controller = dialog->Controller();
    connect(dialog, &MetroBaseDialog::signalFinished, window, [window]() {
        window->accept();
        window->deleteLater();
    });
    window->open();
    window->raise();
    window->activateWindow();
    QApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
    return controller;
}
