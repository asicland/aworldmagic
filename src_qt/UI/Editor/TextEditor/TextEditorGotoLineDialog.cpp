#include <UI/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>

#include "TextEditorGotoLineDialog.h"

namespace AL_UI
{

    //-----
    // Function: TextEditorGotoLineDialog::TextEditorGotoLineDialog()
    // Date: 06.11.2026
    // Go to Line card: line field, reserved error line, OK/Cancel.
    //-----
    TextEditorGotoLineDialog::TextEditorGotoLineDialog(
        QWidget* parent,
        MetroDialogSettings const& settings,
        int currentLine,
        int maxLine)
        : MetroBaseDialog(parent, settings)
        , _LineField(nullptr)
        , _ErrorLabel(nullptr)
        , _OkButton(nullptr)
        , _CancelButton(nullptr)
        , _Accepted(false)
        , _LineNumber(0)
        , _MaxLine(maxLine < 1 ? 1 : maxLine)
    {
        SetTitle(QStringLiteral("Go to Line"));
        SetupForm();

        // Prefill clamped into 1..maxLine so the field starts on a real line. Added: 06.11.2026
        int const shownLine = currentLine < 1 ? 1 : (currentLine > _MaxLine ? _MaxLine : currentLine);
        if (_LineField->LineEdit() != nullptr)
        {
            _LineField->LineEdit()->setText(QString::number(shownLine));
        }
    }

    //-----
    // Function: TextEditorGotoLineDialog::Exec()
    // Date: 06.11.2026
    // Modal MetroWidgetDialog host. Copies the line before the window is deleted.
    //-----
    bool TextEditorGotoLineDialog::Exec(QWidget* owner, int currentLine, int maxLine, int* outLine)
    {
        MetroDialogSettings settings;
        settings.AffirmativeButtonText = QStringLiteral("OK");
        settings.NegativeButtonText = QStringLiteral("Cancel");
        settings.ColorScheme = EMetroDialogColorScheme::Theme;
        settings.AnimateShow = false;
        settings.AnimateHide = false;
        settings.ContentSideMarginPx = 10;

        auto* dialog = new TextEditorGotoLineDialog(nullptr, settings, currentLine, maxLine);
        auto* window = new MetroWidgetDialog(owner);
        window->SetShrinkToHintOnCenter(false);
        window->SetDialog(dialog);
        // Changed: 06.11.2026 — Host floors small cards at up to 640px. This card is one field, so keep half that width.
        // Half of the host width chosen by SetDialog. Added: 06.11.2026
        int const halfWidth = window->width() / 2;
        window->setFixedWidth(halfWidth);
        window->CenterOnOwner();
        QObject::connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
        window->exec();

        // Copy the line before MetroWidgetDialog::deleteLater destroys the card. Added: 06.11.2026
        bool const accepted = dialog->Accepted();
        if (accepted && outLine != nullptr)
        {
            *outLine = dialog->LineNumber();
        }
        window->deleteLater();
        return accepted;
    }

    //-----
    // Function: TextEditorGotoLineDialog::showEvent()
    // Date: 06.11.2026
    // Select the prefilled line so typing replaces it.
    //-----
    void TextEditorGotoLineDialog::showEvent(QShowEvent* event)
    {
        MetroBaseDialog::showEvent(event);
        FocusLineField();
    }

    //-----
    // Function: TextEditorGotoLineDialog::SetupForm()
    // Date: 06.11.2026
    // Line field, reserved error slot, then OK/Cancel.
    // Enter on the field calls OnAffirmative because MetroBaseDialog ignores Enter.
    //-----
    void TextEditorGotoLineDialog::SetupForm()
    {
        QWidget* host = ContentHost();
        auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
        if (!rootLayout)
        {
            rootLayout = new QVBoxLayout(host);
        }
        rootLayout->setContentsMargins(0, 0, 0, 0);
        rootLayout->setSpacing(10);

        _LineField = new MetroLineEdit(host);
        _LineField->SetWatermark(QStringLiteral("Line"));
        _LineField->SetFloatingWatermark(true);
        _LineField->setMinimumHeight(32);

        _ErrorLabel = new QLabel(host);
        _ErrorLabel->setStyleSheet(QStringLiteral("color: #E81123;"));
        _ErrorLabel->setWordWrap(true);
        _ErrorLabel->setMinimumHeight(36);
        _ErrorLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        _ErrorLabel->clear();

        auto* buttonRow = new QWidget(host);
        auto* buttonLayout = new QHBoxLayout(buttonRow);
        buttonLayout->setContentsMargins(0, 12, 0, 16);
        buttonLayout->setSpacing(8);
        buttonLayout->addStretch(1);
        _OkButton = CreateDialogButton(
            _Settings.AffirmativeButtonText.isEmpty()
                ? QStringLiteral("OK")
                : _Settings.AffirmativeButtonText,
            true);
        _CancelButton = CreateDialogButton(
            _Settings.NegativeButtonText.isEmpty()
                ? QStringLiteral("Cancel")
                : _Settings.NegativeButtonText,
            false);
        buttonLayout->addWidget(_OkButton);
        buttonLayout->addWidget(_CancelButton);

        rootLayout->addWidget(_LineField);
        rootLayout->addWidget(_ErrorLabel);
        rootLayout->addWidget(buttonRow);

        connect(_OkButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });
        connect(_CancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });
        if (_LineField->LineEdit() != nullptr)
        {
            connect(_LineField->LineEdit(), &QLineEdit::returnPressed, this, [this]() { OnAffirmative(); });
        }

        QWidget::setTabOrder(_LineField, _OkButton);
        QWidget::setTabOrder(_OkButton, _CancelButton);
    }

    //-----
    // Function: TextEditorGotoLineDialog::SetErrorMessage()
    // Date: 06.11.2026
    // Keep the error label visible with reserved min height.
    //-----
    void TextEditorGotoLineDialog::SetErrorMessage(QString const& message)
    {
        _ErrorLabel->setText(message);
    }

    //-----
    // Function: TextEditorGotoLineDialog::FocusLineField()
    // Date: 06.11.2026
    // Focus the line field and select its text.
    //-----
    void TextEditorGotoLineDialog::FocusLineField()
    {
        if (_LineField->LineEdit() == nullptr)
        {
            return;
        }

        _LineField->LineEdit()->setFocus();
        _LineField->LineEdit()->selectAll();
    }

    //-----
    // Function: TextEditorGotoLineDialog::OnAffirmative()
    // Date: 06.11.2026
    // Accept only an integer from 1 through the document block count.
    //-----
    void TextEditorGotoLineDialog::OnAffirmative()
    {
        if (_LineField->LineEdit() == nullptr)
        {
            return;
        }

        // Trimmed field text. Added: 06.11.2026
        QString const text = _LineField->LineEdit()->text().trimmed();
        // True when the whole field is an integer. Added: 06.11.2026
        bool isInt = false;
        // Parsed 1-based line. Added: 06.11.2026
        int const lineNum = text.toInt(&isInt);
        if (!isInt)
        {
            SetErrorMessage(QStringLiteral("Enter an integer greater than 0."));
            FocusLineField();
            return;
        }

        if (lineNum < 1 || lineNum > _MaxLine)
        {
            SetErrorMessage(
                QStringLiteral("Line is out of range. This file has %1 lines.").arg(_MaxLine));
            FocusLineField();
            return;
        }

        _LineNumber = lineNum;
        _Accepted = true;
        emit signalFinished();
    }

    //-----
    // Function: TextEditorGotoLineDialog::OnCancel()
    // Date: 06.11.2026
    // Escape / Cancel closes the card without a line number.
    //-----
    void TextEditorGotoLineDialog::OnCancel()
    {
        _Accepted = false;
        _LineNumber = 0;
        emit signalFinished();
    }

}
