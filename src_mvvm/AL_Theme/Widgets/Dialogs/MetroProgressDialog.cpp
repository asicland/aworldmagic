#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroProgressDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>

//-----
// Function: MetroProgressController::MetroProgressController()
// Date: 03.09.2026
// Forwards progress updates to the owned dialog.
//-----
MetroProgressController::MetroProgressController(MetroProgressDialog* dialog)
    : QObject(dialog)
    , _Dialog(dialog)
    , _Canceled(false)
    , _Open(true)
{
}

void MetroProgressController::SetIndeterminate()
{
    if (_Dialog)
    {
        _Dialog->SetIndeterminate();
    }
}

void MetroProgressController::SetProgress(double value)
{
    if (_Dialog)
    {
        _Dialog->SetProgressValue(value);
    }
}

void MetroProgressController::SetMessage(QString const& message)
{
    if (_Dialog)
    {
        _Dialog->SetMessageText(message);
    }
}

void MetroProgressController::SetCancelable(bool cancelable)
{
    if (_Dialog)
    {
        _Dialog->SetCancelVisible(cancelable);
    }
}

void MetroProgressController::MarkCanceled()
{
    // Changed: 10.09.2026 — Set flag only; do not Close() (keeps controller alive for import loops).
    _Canceled = true;
    if (_Dialog)
    {
        _Dialog->SetCancelVisible(false);
    }
}

void MetroProgressController::Close()
{
    if (!_Open)
    {
        return;
    }
    _Open = false;
    emit signalCloseRequested();
}

//-----
// Function: MetroProgressDialog::MetroProgressDialog()
// Date: 03.09.2026
// Message + hidden cancel + full-width bottom MetroProgressBar.
//-----
MetroProgressDialog::MetroProgressDialog(QWidget* parent,
    QString const& title,
    QString const& message,
    MetroDialogSettings const& settings)
    : MetroBaseDialog(parent, settings)
    , _MessageLabel(nullptr)
    , _ProgressBar(nullptr)
    , _CancelButton(nullptr)
    , _Controller(new MetroProgressController(this))
{
    SetTitle(title);

    auto* bodyLayout = qobject_cast<QVBoxLayout*>(ContentHost()->layout());

    _MessageLabel = new QLabel(message, ContentHost());
    _MessageLabel->setObjectName(QStringLiteral("MetroDialogMessage"));
    _MessageLabel->setWordWrap(true);
    QFont messageFont = _MessageLabel->font();
    messageFont.setPointSize(15);
    _MessageLabel->setFont(messageFont);
    bodyLayout->addWidget(_MessageLabel);

    auto* buttonRow = new QWidget(ContentHost());
    auto* buttonLayout = new QHBoxLayout(buttonRow);
    buttonLayout->setContentsMargins(0, 16, 0, 16);
    buttonLayout->setSpacing(8);
    buttonLayout->addStretch(1);
    buttonRow->setMinimumHeight(85);

    _CancelButton = CreateDialogButton(settings.NegativeButtonText, true);
    _CancelButton->setVisible(false);
    buttonLayout->addWidget(_CancelButton);
    bodyLayout->addWidget(buttonRow);

    connect(_CancelButton, &QPushButton::clicked, this, &MetroProgressDialog::OnCancel);

    BottomHost()->setVisible(true);
    auto* bottomLayout = qobject_cast<QVBoxLayout*>(BottomHost()->layout());
    _ProgressBar = new QProgressBar(BottomHost());
    _ProgressBar->setObjectName(QStringLiteral("MetroDialogProgress"));
    _ProgressBar->setTextVisible(false);
    _ProgressBar->setRange(0, 0);
    bottomLayout->addWidget(_ProgressBar);

    // Close() maps to signalFinished so MetroWidgetDialog can accept(). Added: 03.09.2026
    connect(_Controller, &MetroProgressController::signalCloseRequested, this, [this]() {
        emit signalFinished();
    });
}

void MetroProgressDialog::SetMessageText(QString const& message)
{
    if (_MessageLabel)
    {
        _MessageLabel->setText(message);
    }
}

void MetroProgressDialog::SetIndeterminate()
{
    if (_ProgressBar)
    {
        _ProgressBar->setRange(0, 0);
    }
}

//-----
// Function: MetroProgressDialog::HidePercentBar()
// Date: 05.09.2026
// Hide the QProgressBar without changing its paint path (Busy uses a hatch).
//-----
void MetroProgressDialog::HidePercentBar()
{
    if (_ProgressBar)
    {
        _ProgressBar->hide();
    }
}

void MetroProgressDialog::SetProgressValue(double value)
{
    if (!_ProgressBar)
    {
        return;
    }
    _ProgressBar->setRange(0, 1000);
    int const clamped = qBound(0, static_cast<int>(value * 1000.0), 1000);
    _ProgressBar->setValue(clamped);
}

void MetroProgressDialog::SetCancelVisible(bool visible)
{
    if (_CancelButton)
    {
        _CancelButton->setVisible(visible);
    }
}

void MetroProgressDialog::OnAffirmative()
{
}

void MetroProgressDialog::OnCancel()
{
    if (_Controller && _CancelButton && _CancelButton->isVisible())
    {
        _Controller->MarkCanceled();
    }
}

//-----
// Function: MetroProgressDialog::Show()
// Date: 03.09.2026
// Changed: 09.09.2026 — Keep title on one line and preserve SetDialog width floor
// (avoid CenterOnOwner adjustSize shrinking the Progress card).
// Non-blocking MetroWidgetDialog host; caller Close()s via the controller.
//-----
MetroProgressController* MetroProgressDialog::Show(QWidget* owner,
    QString const& title,
    QString const& message,
    MetroDialogSettings const& settings)
{
    auto* dialog = new MetroProgressDialog(nullptr, title, message, settings);
    dialog->SetTitleWordWrap(false);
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
    // Force first paint before caller starts blocking work. Added: 03.09.2026
    QApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
    return controller;
}
