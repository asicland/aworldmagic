#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroCheckableListDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <AL_Theme/Widgets/CheckableListBox.h>

//-----
// Function: MetroCheckableListDialog::MetroCheckableListDialog()
// Date: 08.10.2026
// CheckableListBox plus OK / Cancel under the Metro card title.
//-----
MetroCheckableListDialog::MetroCheckableListDialog(QWidget* parent,
    QString const& title,
    MetroDialogSettings const& settings,
    QStringList const& items)
    : MetroBaseDialog(parent, settings)
    , _List(nullptr)
    , _ErrorLabel(nullptr)
    , _Accepted(false)
{
    SetTitle(title);

    auto* bodyLayout = qobject_cast<QVBoxLayout*>(ContentHost()->layout());

    _List = new CheckableListBox(ContentHost());
    _List->setMinimumSize(480, 280);
    _List->SetItems(items);
    bodyLayout->addWidget(_List, 1);

    // Changed: 12.10.2026 — Keep a blank error line above OK even when the text is empty.
    _ErrorLabel = new QLabel(ContentHost());
    _ErrorLabel->setStyleSheet(QStringLiteral("color: #E81123;"));
    _ErrorLabel->setWordWrap(true);
    _ErrorLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    _ErrorLabel->setMinimumHeight(24);
    _ErrorLabel->clear();
    bodyLayout->addWidget(_ErrorLabel);

    connect(_List, &QListWidget::itemChanged, this, [this](QListWidgetItem* item) {
        if (item != nullptr && item->checkState() == Qt::Checked)
        {
            SetErrorMessage(QString());
        }
    });

    auto* buttonRow = new QWidget(ContentHost());
    auto* buttonLayout = new QHBoxLayout(buttonRow);
    buttonLayout->setContentsMargins(0, 16, 0, 16);
    buttonLayout->setSpacing(8);
    buttonLayout->addStretch(1);

    auto* okButton = CreateDialogButton(settings.AffirmativeButtonText, false);
    buttonLayout->addWidget(okButton);
    connect(okButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });

    auto* cancelButton = CreateDialogButton(settings.NegativeButtonText, false);
    buttonLayout->addWidget(cancelButton);
    connect(cancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

    bodyLayout->addWidget(buttonRow);
}

//-----
// Function: MetroCheckableListDialog::Exec()
// Date: 08.10.2026
// Modal MetroWidgetDialog host. Copies checked labels before the window is deleted.
//-----
bool MetroCheckableListDialog::Exec(QWidget* owner,
    QString const& title,
    QStringList const& items,
    QStringList* checkedItems)
{
    if (checkedItems != nullptr)
    {
        checkedItems->clear();
    }

    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("OK");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;
    settings.ContentSideMarginPx = 16;

    auto* dialog = new MetroCheckableListDialog(nullptr, title, settings, items);

    auto* window = new MetroWidgetDialog(owner);
    window->SetShrinkToHintOnCenter(false);
    window->SetDialog(dialog);
    window->CenterOnOwner();
    QObject::connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    window->exec();

    bool const accepted = dialog->Accepted();
    if (accepted && checkedItems != nullptr)
    {
        *checkedItems = dialog->CheckedItems();
    }
    window->deleteLater();
    return accepted;
}

//-----
// Function: MetroCheckableListDialog::OnAffirmative()
// Date: 08.10.2026
// Changed: 12.10.2026 — Refuse OK when nothing is checked; show the inline error.
// OK keeps the checked labels.
//-----
void MetroCheckableListDialog::OnAffirmative()
{
    if (_List == nullptr || _List->CheckedItems().isEmpty())
    {
        SetErrorMessage(QStringLiteral("Select at least one item."));
        return;
    }

    SetErrorMessage(QString());
    Finish(true);
}

//-----
// Function: MetroCheckableListDialog::SetErrorMessage()
// Date: 12.10.2026
// Fill the reserved line above OK. An empty string keeps the height.
//-----
void MetroCheckableListDialog::SetErrorMessage(QString const& message)
{
    if (_ErrorLabel != nullptr)
    {
        _ErrorLabel->setText(message);
    }
}

//-----
// Function: MetroCheckableListDialog::OnCancel()
// Date: 08.10.2026
// Cancel and Esc drop the selection.
//-----
void MetroCheckableListDialog::OnCancel()
{
    Finish(false);
}

//-----
// Function: MetroCheckableListDialog::Finish()
// Date: 08.10.2026
// Snapshot the list, then close the MetroWidgetDialog host.
//-----
void MetroCheckableListDialog::Finish(bool accepted)
{
    _Accepted = accepted;
    if (accepted && _List != nullptr)
    {
        _CheckedItems = _List->CheckedItems();
    }
    else
    {
        _CheckedItems.clear();
    }
    emit signalFinished();
}
