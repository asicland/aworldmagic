#include <UI/BuildOptions.h>
#include <AL_Comm/Utils/String/Filter.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <AL_Theme/Widgets/MetroFilterBar.h>

#include "MetroTestCaseSelectDialog.h"

namespace AL_UI2
{

namespace
{
    namespace Local
    {
        constexpr int NameRole = Qt::UserRole;
        constexpr int CheckedRole = Qt::UserRole + 1;

        struct TestCaseRow
        {
            //! Column 0. Added: 16.11.2026
            QString _Name;
            //! Column 1. Added: 16.11.2026
            QString _Argument;
            //! Column 2. Added: 16.11.2026
            QString _AbsolutePath;
        };

        //-----
        // Function: Local::SnapshotRows()
        // Date: 16.11.2026
        // Copy name, argument, and absolute path so the card does not watch the model.
        //-----
        QList<TestCaseRow> SnapshotRows(QAbstractItemModel const* model)
        {
            QList<TestCaseRow> rows;
            if (model == nullptr)
            {
                return rows;
            }

            int const count = model->rowCount();
            for (int row = 0; row < count; ++row)
            {
                TestCaseRow snapshot;
                snapshot._Name = model->index(row, 0).data(Qt::DisplayRole).toString();
                snapshot._Argument = model->index(row, 1).data(Qt::DisplayRole).toString();
                snapshot._AbsolutePath = model->index(row, 2).data(Qt::DisplayRole).toString();
                rows.append(snapshot);
            }
            return rows;
        }

        //-----
        // Function: Local::MutedColor()
        // Date: 16.11.2026
        // Theme text with alpha so the secondary lines stay readable on light and dark cards.
        //-----
        QColor MutedColor(QWidget const* widget, int alpha)
        {
            QColor color = widget != nullptr
                ? widget->palette().color(QPalette::WindowText)
                : QColor(Qt::gray);
            color.setAlpha(alpha);
            return color;
        }

        //-----
        // Function: Local::ColorStyle()
        // Changed: 16.11.2026 — Keep the label background transparent so list stripes show through.
        // Date: 16.11.2026
        // Stylesheet color that keeps the alpha from MutedColor().
        //-----
        QString ColorStyle(QColor const& color)
        {
            return QStringLiteral("color: rgba(%1, %2, %3, %4); background: transparent;")
                .arg(color.red())
                .arg(color.green())
                .arg(color.blue())
                .arg(color.alpha());
        }
    }

    /*!
     * Single-line label that elides when the row is narrower than the text.
     * Added: 16.11.2026
     */
    class ElideLabel : public QLabel
    {
    public:
        ElideLabel(Qt::TextElideMode mode, QWidget* parent)
            : QLabel(parent)
            , _Mode(mode)
        {
            setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
        }

        /*!
         * Store the full string and elide to the current width.
         * Added: 16.11.2026
         *
         * @param [in] text Unelided label text.
         */
        void SetFullText(QString const& text)
        {
            _FullText = text;
            ApplyElide();
        }

        /*!
         * One text line, with no contribution to the row width.
         * Added: 16.11.2026
         *
         * A long path must not widen the Metro card. The list stretches the label,
         * and resizeEvent elides to that width.
         */
        QSize sizeHint() const override
        {
            return QSize(0, fontMetrics().height());
        }

        /*!
         * Same as sizeHint() so the layout does not reserve the full path width.
         * Added: 16.11.2026
         */
        QSize minimumSizeHint() const override
        {
            return sizeHint();
        }

    protected:
        void resizeEvent(QResizeEvent* event) override
        {
            QLabel::resizeEvent(event);
            ApplyElide();
        }

    private:
        //-----
        // Function: ElideLabel::ApplyElide()
        // Date: 16.11.2026
        // Replace the visible text with the elided full string for the current width.
        //-----
        void ApplyElide()
        {
            if (width() <= 0)
            {
                QLabel::setText(_FullText);
                return;
            }
            QLabel::setText(fontMetrics().elidedText(_FullText, _Mode, width()));
        }

        //! Elide mode chosen by the caller. Added: 16.11.2026
        Qt::TextElideMode _Mode;
        //! Text before elide. Added: 16.11.2026
        QString _FullText;
    };
}

//-----
// Function: MetroTestCaseSelectDialog::MetroTestCaseSelectDialog()
// Changed: 16.11.2026 — MetroFilterBar under the list. Send filters names.
// Date: 16.11.2026
// Check list, inline error, and OK / Cancel under the Metro card title.
//-----
MetroTestCaseSelectDialog::MetroTestCaseSelectDialog(QWidget* parent,
    MetroDialogSettings const& settings,
    QAbstractItemModel const* model)
    : MetroBaseDialog(parent, settings)
    , _List(nullptr)
    , _FilterBar(nullptr)
    , _ErrorLabel(nullptr)
    , _Accepted(false)
{
    SetTitle(QStringLiteral("TestCase Select"));
    setWindowTitle(QStringLiteral("TestCase Select"));
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    auto* bodyLayout = qobject_cast<QVBoxLayout*>(ContentHost()->layout());
    if (bodyLayout == nullptr)
    {
        return;
    }

    _List = new QListWidget(ContentHost());
    _List->setObjectName(QStringLiteral("TestCaseSelectList"));
    _List->setMinimumSize(900, 460);
    _List->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    _List->setSelectionMode(QAbstractItemView::NoSelection);
    _List->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    _List->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    _List->setSpacing(2);
    _List->setAlternatingRowColors(true);
    bodyLayout->addWidget(_List, 1);

    QList<Local::TestCaseRow> const rows = Local::SnapshotRows(model);
    for (Local::TestCaseRow const& row : rows)
    {
        AddRow(row._Name, row._Argument, row._AbsolutePath);
    }

    // Changed: 17.12.2026 — One group, Name. The list still filters the test-case name.
    _FilterBar = new MetroFilterBar(QStringList{ QStringLiteral("Name") }, ContentHost());
    bodyLayout->addWidget(_FilterBar);
    connect(_FilterBar, &MetroFilterBar::signalFilterStringSent,
        this, &MetroTestCaseSelectDialog::slotFilterStringSent);

    _ErrorLabel = new QLabel(ContentHost());
    _ErrorLabel->setStyleSheet(QStringLiteral("color: #E81123;"));
    _ErrorLabel->setWordWrap(true);
    _ErrorLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    _ErrorLabel->setMinimumHeight(24);
    _ErrorLabel->clear();
    bodyLayout->addWidget(_ErrorLabel);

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
    GiveListVerticalStretch();
}

//-----
// Function: MetroTestCaseSelectDialog::Exec()
// Date: 16.11.2026
// Modal 960x640 Metro host. Copies checked names before the window is deleted.
//-----
bool MetroTestCaseSelectDialog::Exec(QWidget* owner,
    QAbstractItemModel const* model,
    QStringList* selectedNames)
{
    if (selectedNames != nullptr)
    {
        selectedNames->clear();
    }

    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("OK");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;
    settings.ContentSideMarginPx = 16;

    auto* dialog = new MetroTestCaseSelectDialog(nullptr, settings, model);
    auto* window = new MetroWidgetDialog(owner);
    window->SetShrinkToHintOnCenter(false);
    window->SetDialog(dialog);
    window->resize(960, 640);
    window->CenterOnOwner();
    QObject::connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    window->exec();

    bool const accepted = dialog->Accepted();
    if (accepted && selectedNames != nullptr)
    {
        *selectedNames = dialog->SelectedNames();
    }
    window->deleteLater();
    return accepted;
}

//-----
// Function: MetroTestCaseSelectDialog::showEvent()
// Date: 16.11.2026
// Focus the list so the wheel scrolls the test cases.
//-----
void MetroTestCaseSelectDialog::showEvent(QShowEvent* event)
{
    MetroBaseDialog::showEvent(event);
    if (_List != nullptr)
    {
        _List->setFocus();
    }
}

//-----
// Function: MetroTestCaseSelectDialog::eventFilter()
// Date: 16.11.2026
// One click on a row toggles its check. Child widgets do not see the mouse.
//-----
bool MetroTestCaseSelectDialog::eventFilter(QObject* watched, QEvent* event)
{
    if (event != nullptr
        && event->type() == QEvent::MouseButtonRelease
        && watched != nullptr
        && watched->objectName() == QStringLiteral("TestCaseSelectRow"))
    {
        auto* mouse = static_cast<QMouseEvent*>(event);
        if (mouse->button() == Qt::LeftButton)
        {
            ToggleRow(qobject_cast<QWidget*>(watched));
            return true;
        }
    }
    return MetroBaseDialog::eventFilter(watched, event);
}

//-----
// Function: MetroTestCaseSelectDialog::GiveListVerticalStretch()
// Date: 16.11.2026
// Stretch the content host so the list fills the 960x640 card.
//-----
void MetroTestCaseSelectDialog::GiveListVerticalStretch()
{
    ContentHost()->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QWidget* const center = ContentHost()->parentWidget();
    if (center == nullptr)
    {
        return;
    }

    center->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    if (auto* centerLayout = qobject_cast<QVBoxLayout*>(center->layout()))
    {
        centerLayout->setStretchFactor(ContentHost(), 1);
    }

    QWidget* const midRow = center->parentWidget();
    if (midRow == nullptr)
    {
        return;
    }

    midRow->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    if (auto* rootLayout = qobject_cast<QVBoxLayout*>(layout()))
    {
        rootLayout->setStretchFactor(midRow, 1);
    }
}

//-----
// Function: MetroTestCaseSelectDialog::AddRow()
// Date: 16.11.2026
// Checkbox plus bold name, optional argument, and middle-elided path.
//-----
void MetroTestCaseSelectDialog::AddRow(QString const& name, QString const& argument, QString const& absolutePath)
{
    if (_List == nullptr)
    {
        return;
    }

    auto* item = new QListWidgetItem(_List);
    item->setData(Local::NameRole, name);
    item->setData(Local::CheckedRole, false);

    auto* row = new QWidget(_List);
    row->setObjectName(QStringLiteral("TestCaseSelectRow"));
    row->setCursor(Qt::PointingHandCursor);
    row->setAutoFillBackground(false);
    row->setStyleSheet(QStringLiteral("QWidget#TestCaseSelectRow { background: transparent; }"));
    row->installEventFilter(this);

    auto* rowLayout = new QHBoxLayout(row);
    rowLayout->setContentsMargins(8, 4, 8, 4);
    rowLayout->setSpacing(8);

    auto* checkBox = new QCheckBox(row);
    checkBox->setAttribute(Qt::WA_TransparentForMouseEvents);
    checkBox->setChecked(false);
    rowLayout->addWidget(checkBox, 0, Qt::AlignTop);

    auto* textColumn = new QVBoxLayout();
    textColumn->setContentsMargins(0, 0, 0, 0);
    textColumn->setSpacing(2);

    auto* nameLabel = new ElideLabel(Qt::ElideRight, row);
    QFont nameFont = nameLabel->font();
    nameFont.setBold(true);
    nameLabel->setFont(nameFont);
    nameLabel->SetFullText(name);
    nameLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    textColumn->addWidget(nameLabel);

    if (!argument.isEmpty())
    {
        auto* argumentLabel = new ElideLabel(Qt::ElideRight, row);
        argumentLabel->setStyleSheet(Local::ColorStyle(Local::MutedColor(this, 180)));
        argumentLabel->SetFullText(argument);
        argumentLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
        textColumn->addWidget(argumentLabel);
    }

    if (!absolutePath.isEmpty())
    {
        auto* pathLabel = new ElideLabel(Qt::ElideMiddle, row);
        pathLabel->setStyleSheet(Local::ColorStyle(Local::MutedColor(this, 140)));
        pathLabel->SetFullText(absolutePath);
        pathLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
        textColumn->addWidget(pathLabel);
    }

    rowLayout->addLayout(textColumn, 1);
    row->adjustSize();
    item->setSizeHint(row->sizeHint());
    _List->setItemWidget(item, row);
}

//-----
// Function: MetroTestCaseSelectDialog::ToggleRow()
// Date: 16.11.2026
// Flip one row. A new check clears the empty-selection error.
//-----
void MetroTestCaseSelectDialog::ToggleRow(QWidget* rowWidget)
{
    if (_List == nullptr || rowWidget == nullptr)
    {
        return;
    }

    for (int row = 0; row < _List->count(); ++row)
    {
        QListWidgetItem* item = _List->item(row);
        if (item == nullptr || _List->itemWidget(item) != rowWidget)
        {
            continue;
        }

        bool const checked = !item->data(Local::CheckedRole).toBool();
        item->setData(Local::CheckedRole, checked);
        if (auto* checkBox = rowWidget->findChild<QCheckBox*>())
        {
            checkBox->setChecked(checked);
        }
        if (checked)
        {
            SetErrorMessage(QString());
        }
        return;
    }
}

//-----
// Function: MetroTestCaseSelectDialog::CheckedNames()
// Changed: 16.11.2026 — Skip hidden rows so a filtered-out check is not returned.
// Date: 16.11.2026
// Names of checked rows from top to bottom.
//-----
QStringList MetroTestCaseSelectDialog::CheckedNames() const
{
    QStringList names;
    if (_List == nullptr)
    {
        return names;
    }

    for (int row = 0; row < _List->count(); ++row)
    {
        QListWidgetItem const* item = _List->item(row);
        if (item == nullptr || _List->isRowHidden(row) || !item->data(Local::CheckedRole).toBool())
        {
            continue;
        }
        names.append(item->data(Local::NameRole).toString());
    }
    return names;
}

//-----
// Function: MetroTestCaseSelectDialog::ApplyNameFilter()
// Date: 16.11.2026
// Hide rows whose name fails the Physical Ports wildcard. Empty and "*" show all.
//-----
void MetroTestCaseSelectDialog::ApplyNameFilter(QString const& filterText)
{
    if (_List == nullptr)
    {
        return;
    }

    for (int row = 0; row < _List->count(); ++row)
    {
        QListWidgetItem* item = _List->item(row);
        if (item == nullptr)
        {
            continue;
        }

        QString const name = item->data(Local::NameRole).toString();
        bool const visible = AL_Comm::Utils::String::Filter::IsAvail(filterText, name);
        _List->setRowHidden(row, !visible);
    }
}

//-----
// Function: MetroTestCaseSelectDialog::slotFilterStringSent()
// Changed: 17.12.2026 — Accept the group name. The only group is Name, so rows still match the name.
//-----
//-----
// Function: MetroTestCaseSelectDialog::slotFilterStringSent()
// Date: 16.11.2026
// MetroFilterBar Send and Enter apply the name filter.
//-----
void MetroTestCaseSelectDialog::slotFilterStringSent(QString const& filterGroup, QString const& filterText)
{
    Q_UNUSED(filterGroup);
    ApplyNameFilter(filterText);
}

//-----
// Function: MetroTestCaseSelectDialog::SetErrorMessage()
// Date: 16.11.2026
// Fill the reserved line above OK. An empty string keeps the height.
//-----
void MetroTestCaseSelectDialog::SetErrorMessage(QString const& message)
{
    if (_ErrorLabel != nullptr)
    {
        _ErrorLabel->setText(message);
    }
}

//-----
// Function: MetroTestCaseSelectDialog::OnAffirmative()
// Date: 16.11.2026
// Refuse OK when nothing is checked; otherwise keep the checked names.
//-----
void MetroTestCaseSelectDialog::OnAffirmative()
{
    if (CheckedNames().isEmpty())
    {
        SetErrorMessage(QStringLiteral("Please select at least one test case."));
        return;
    }

    SetErrorMessage(QString());
    Finish(true);
}

//-----
// Function: MetroTestCaseSelectDialog::OnCancel()
// Date: 16.11.2026
// Cancel and Esc drop the selection.
//-----
void MetroTestCaseSelectDialog::OnCancel()
{
    Finish(false);
}

//-----
// Function: MetroTestCaseSelectDialog::Finish()
// Date: 16.11.2026
// Snapshot the checked names, then close the MetroWidgetDialog host.
//-----
void MetroTestCaseSelectDialog::Finish(bool accepted)
{
    _Accepted = accepted;
    if (accepted)
    {
        _SelectedNames = CheckedNames();
    }
    else
    {
        _SelectedNames.clear();
    }
    emit signalFinished();
}

}
