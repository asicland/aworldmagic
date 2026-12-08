#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/MetroFilterBar.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>

//-----
// Function: MetroFilterBar::MetroFilterBar()
// Changed: 16.11.2026 — Send is half its previous width and the same height as the filter field.
//-----
//-----
// Function: MetroFilterBar::MetroFilterBar()
// Date: 16.11.2026
// Filter label, Metro field, Send, and the yellow Current Filter value.
//-----
MetroFilterBar::MetroFilterBar(QWidget* parent)
    : QWidget(parent)
    , _Field(nullptr)
    , _CurrentValue(nullptr)
{
    setObjectName(QStringLiteral("MetroFilterBar"));

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 8, 0, 0);
    layout->setSpacing(10);

    auto* filterLabel = new QLabel(QStringLiteral("Filter"), this);
    layout->addWidget(filterLabel);

    _Field = new MetroLineEdit(this);
    _Field->setMinimumWidth(200);
    _Field->setMaximumWidth(200);
    _Field->SetFloatingWatermark(false);
    _Field->SetClearButton(false);
    layout->addWidget(_Field);

    auto* sendButton = new QPushButton(QStringLiteral("Send"), this);
    sendButton->setObjectName(QStringLiteral("MetroFilterSendButton"));
    sendButton->setProperty(QByteArrayLiteral("awmRole"), QStringLiteral("dialog"));
    sendButton->setAutoDefault(false);
    sendButton->setDefault(false);
    sendButton->style()->unpolish(sendButton);
    sendButton->style()->polish(sendButton);
    // Changed: 16.11.2026 — Half the polished dialog-button width. Height matches the filter field.
    // The dialog QSS min-width/min-height would otherwise keep the 80x35 button.
    sendButton->ensurePolished();
    int const sendWidth = qMax(1, sendButton->sizeHint().width() / 2);
    int const fieldHeight = qMax(1, _Field->sizeHint().height());
    sendButton->setStyleSheet(QStringLiteral(
        "QPushButton#MetroFilterSendButton {"
        "  min-width: %1px;"
        "  max-width: %1px;"
        "  min-height: %2px;"
        "  max-height: %2px;"
        "  padding: 0px;"
        "}").arg(sendWidth).arg(fieldHeight));
    sendButton->setFixedSize(sendWidth, fieldHeight);
    layout->addWidget(sendButton, 0, Qt::AlignVCenter);

    auto* currentLabel = new QLabel(QStringLiteral("Current Filter :"), this);
    layout->addWidget(currentLabel);

    _CurrentValue = new QLabel(QStringLiteral("*"), this);
    _CurrentValue->setStyleSheet(QStringLiteral(
        "QLabel { background-color: #FFFFE0; color: #000000; padding: 2px 6px; }"));
    layout->addWidget(_CurrentValue);
    layout->addStretch(1);

    connect(sendButton, &QPushButton::clicked, this, &MetroFilterBar::slotSend);
    if (_Field->LineEdit() != nullptr)
    {
        connect(_Field->LineEdit(), &QLineEdit::returnPressed, this, &MetroFilterBar::slotSend);
    }
}

//-----
// Function: MetroFilterBar::PublishFilter()
// Date: 16.11.2026
// Remember the sent text, show "*" when it is empty, clear the field, then emit.
//-----
void MetroFilterBar::PublishFilter(QString const& text)
{
    _AppliedFilter = text;
    if (_CurrentValue != nullptr)
    {
        _CurrentValue->setText(text.isEmpty() ? QStringLiteral("*") : text);
    }
    if (_Field != nullptr && _Field->LineEdit() != nullptr)
    {
        _Field->LineEdit()->clear();
    }
    emit signalFilterStringSent(text);
}

//-----
// Function: MetroFilterBar::slotSend()
// Date: 16.11.2026
// Send and Enter publish the current field text.
//-----
void MetroFilterBar::slotSend()
{
    QString text;
    if (_Field != nullptr && _Field->LineEdit() != nullptr)
    {
        text = _Field->LineEdit()->text();
    }
    PublishFilter(text);
}
