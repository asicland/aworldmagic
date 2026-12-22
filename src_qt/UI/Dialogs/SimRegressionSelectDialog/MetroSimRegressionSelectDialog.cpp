#include <UI/BuildOptions.h>
#include <AL_Comm/Utils/String/Filter.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <AL_Theme/Widgets/MetroFilterBar.h>

#include "MetroSimRegressionSelectDialog.h"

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
            //! Column 0. Added: 19.11.2026
            QString _Name;
            //! Column 1. Added: 19.11.2026
            QString _Argument;
            //! Column 2. Added: 19.11.2026
            QString _AbsolutePath;
        };

        //-----
        // Function: Local::SnapshotRows()
        // Date: 19.11.2026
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
        // Date: 19.11.2026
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
        // Date: 19.11.2026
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

        //-----
        // Function: Local::IsChecked()
        // Date: 19.11.2026
        // Read the check flag stored on the list item.
        //-----
        bool IsChecked(QListWidgetItem const* item)
        {
            return item != nullptr && item->data(CheckedRole).toBool();
        }

        //-----
        // Function: Local::MakeColumnLabel()
        // Date: 19.11.2026
        // Bold column caption above a list.
        //-----
        QLabel* MakeColumnLabel(QString const& text, QWidget* parent)
        {
            auto* label = new QLabel(text, parent);
            QFont font = label->font();
            font.setBold(true);
            label->setFont(font);
            return label;
        }
    }

    /*!
     * Single-line label that elides when the row is narrower than the text.
     * Added: 19.11.2026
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
         * Added: 19.11.2026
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
         * Added: 19.11.2026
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
         * Added: 19.11.2026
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
        // Date: 19.11.2026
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

        //! Elide mode chosen by the caller. Added: 19.11.2026
        Qt::TextElideMode _Mode;
        //! Text before elide. Added: 19.11.2026
        QString _FullText;
    };
}

//-----
// Function: MetroSimRegressionSelectDialog::MetroSimRegressionSelectDialog()
// Changed: 19.11.2026 — Name filter under the test-bench list, aligned with the test-case filter.
// Date: 19.11.2026
// Test-bench list, test-case check list, select all, inline error, and OK / Cancel.
//-----
MetroSimRegressionSelectDialog::MetroSimRegressionSelectDialog(QWidget* parent,
    MetroDialogSettings const& settings,
    QStringList const& testBenchNames,
    QAbstractItemModel const* testCaseModel)
    : MetroBaseDialog(parent, settings)
    , _TestBenchList(nullptr)
    , _TestCaseList(nullptr)
    , _TestBenchFilterBar(nullptr)
    , _FilterBar(nullptr)
    , _SelectAll(nullptr)
    , _ErrorLabel(nullptr)
    , _Accepted(false)
{
    SetTitle(QStringLiteral("Simulation Regression"));
    setWindowTitle(QStringLiteral("Simulation Regression"));
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    auto* bodyLayout = qobject_cast<QVBoxLayout*>(ContentHost()->layout());
    if (bodyLayout == nullptr)
    {
        return;
    }

    auto* splitter = new QSplitter(Qt::Horizontal, ContentHost());
    splitter->setObjectName(QStringLiteral("SimRegressionSelectSplitter"));
    splitter->setChildrenCollapsible(false);
    splitter->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    bodyLayout->addWidget(splitter, 1);

    auto* testBenchColumn = new QWidget();
    testBenchColumn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    auto* testBenchLayout = new QVBoxLayout(testBenchColumn);
    testBenchLayout->setContentsMargins(0, 0, 8, 0);
    testBenchLayout->setSpacing(8);
    testBenchLayout->addWidget(Local::MakeColumnLabel(QStringLiteral("TestBench"), testBenchColumn));

    _TestBenchList = new QListWidget(testBenchColumn);
    _TestBenchList->setObjectName(QStringLiteral("SimRegressionTestBenchList"));
    _TestBenchList->setMinimumSize(480, 360);
    _TestBenchList->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    _TestBenchList->setSelectionMode(QAbstractItemView::SingleSelection);
    _TestBenchList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    _TestBenchList->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    _TestBenchList->setSpacing(2);
    _TestBenchList->setAlternatingRowColors(true);
    testBenchLayout->addWidget(_TestBenchList, 1);
    for (QString const& name : testBenchNames)
    {
        AddTestBenchRow(name);
    }
    connect(_TestBenchList, &QListWidget::currentItemChanged,
        this, &MetroSimRegressionSelectDialog::slotTestBenchCurrentChanged);

    // Changed: 17.12.2026 — One group, Name. Bench rows still match the name.
    _TestBenchFilterBar = new MetroFilterBar(QStringList{ QStringLiteral("Name") }, testBenchColumn);
    testBenchLayout->addWidget(_TestBenchFilterBar);
    connect(_TestBenchFilterBar, &MetroFilterBar::signalFilterStringSent,
        this, &MetroSimRegressionSelectDialog::slotTestBenchFilterStringSent);

    // Matches the select-all row so both name filters sit on the same line. Added: 19.11.2026
    auto* testBenchFilterAlign = new QWidget(testBenchColumn);
    testBenchLayout->addWidget(testBenchFilterAlign);
    splitter->addWidget(testBenchColumn);

    auto* testCaseColumn = new QWidget();
    testCaseColumn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    auto* testCaseLayout = new QVBoxLayout(testCaseColumn);
    testCaseLayout->setContentsMargins(8, 0, 0, 0);
    testCaseLayout->setSpacing(8);
    testCaseLayout->addWidget(Local::MakeColumnLabel(QStringLiteral("TestCase"), testCaseColumn));

    _TestCaseList = new QListWidget(testCaseColumn);
    _TestCaseList->setObjectName(QStringLiteral("SimRegressionTestCaseList"));
    _TestCaseList->setMinimumSize(480, 360);
    _TestCaseList->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    _TestCaseList->setSelectionMode(QAbstractItemView::NoSelection);
    _TestCaseList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    _TestCaseList->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    _TestCaseList->setSpacing(2);
    _TestCaseList->setAlternatingRowColors(true);
    testCaseLayout->addWidget(_TestCaseList, 1);

    QList<Local::TestCaseRow> const rows = Local::SnapshotRows(testCaseModel);
    for (Local::TestCaseRow const& row : rows)
    {
        AddTestCaseRow(row._Name, row._Argument, row._AbsolutePath);
    }

    // Changed: 17.12.2026 — One group, Name. Case rows still match the name.
    _FilterBar = new MetroFilterBar(QStringList{ QStringLiteral("Name") }, testCaseColumn);
    testCaseLayout->addWidget(_FilterBar);
    connect(_FilterBar, &MetroFilterBar::signalFilterStringSent,
        this, &MetroSimRegressionSelectDialog::slotFilterStringSent);

    _SelectAll = new QCheckBox(QStringLiteral("select all"), testCaseColumn);
    testCaseLayout->addWidget(_SelectAll);
    connect(_SelectAll, &QCheckBox::toggled,
        this, &MetroSimRegressionSelectDialog::slotSelectAllChanged);
    testBenchFilterAlign->setFixedHeight(_SelectAll->sizeHint().height());
    splitter->addWidget(testCaseColumn);

    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 1);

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
    GiveListsVerticalStretch();
}

//-----
// Function: MetroSimRegressionSelectDialog::Exec()
// Date: 19.11.2026
// Modal 1200x640 Metro host. Copies the bench and case names before the window is deleted.
//-----
bool MetroSimRegressionSelectDialog::Exec(QWidget* owner,
    QStringList const& testBenchNames,
    QAbstractItemModel const* testCaseModel,
    QString* selectedTestBench,
    QStringList* selectedTestCases)
{
    if (selectedTestBench != nullptr)
    {
        selectedTestBench->clear();
    }
    if (selectedTestCases != nullptr)
    {
        selectedTestCases->clear();
    }

    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("OK");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;
    settings.ContentSideMarginPx = 16;

    auto* dialog = new MetroSimRegressionSelectDialog(nullptr, settings, testBenchNames, testCaseModel);
    auto* window = new MetroWidgetDialog(owner);
    window->SetShrinkToHintOnCenter(false);
    window->SetDialog(dialog);
    window->resize(1200, 640);
    window->CenterOnOwner();
    QObject::connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    window->exec();

    bool const accepted = dialog->Accepted();
    if (accepted)
    {
        if (selectedTestBench != nullptr)
        {
            *selectedTestBench = dialog->SelectedTestBench();
        }
        if (selectedTestCases != nullptr)
        {
            *selectedTestCases = dialog->SelectedTestCases();
        }
    }
    window->deleteLater();
    return accepted;
}

//-----
// Function: MetroSimRegressionSelectDialog::showEvent()
// Date: 19.11.2026
// Focus the test-bench list so the first click selects a bench.
//-----
void MetroSimRegressionSelectDialog::showEvent(QShowEvent* event)
{
    MetroBaseDialog::showEvent(event);
    if (_TestBenchList != nullptr)
    {
        _TestBenchList->setFocus();
    }
}

//-----
// Function: MetroSimRegressionSelectDialog::eventFilter()
// Date: 19.11.2026
// One click on a test-case row toggles its check. Child widgets do not see the mouse.
//-----
bool MetroSimRegressionSelectDialog::eventFilter(QObject* watched, QEvent* event)
{
    if (event != nullptr
        && event->type() == QEvent::MouseButtonRelease
        && watched != nullptr
        && watched->objectName() == QStringLiteral("SimRegressionTestCaseRow"))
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
// Function: MetroSimRegressionSelectDialog::GiveListsVerticalStretch()
// Date: 19.11.2026
// Stretch the content host so the two lists fill the 1200x640 card.
//-----
void MetroSimRegressionSelectDialog::GiveListsVerticalStretch()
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
// Function: MetroSimRegressionSelectDialog::AddTestBenchRow()
// Date: 19.11.2026
// One selectable name. The list itself enforces a single current row.
//-----
void MetroSimRegressionSelectDialog::AddTestBenchRow(QString const& name)
{
    if (_TestBenchList == nullptr)
    {
        return;
    }

    auto* item = new QListWidgetItem(name, _TestBenchList);
    item->setToolTip(name);
}

//-----
// Function: MetroSimRegressionSelectDialog::AddTestCaseRow()
// Date: 19.11.2026
// Checkbox plus bold name, optional argument, and middle-elided path.
//-----
void MetroSimRegressionSelectDialog::AddTestCaseRow(QString const& name, QString const& argument, QString const& absolutePath)
{
    if (_TestCaseList == nullptr)
    {
        return;
    }

    auto* item = new QListWidgetItem(_TestCaseList);
    item->setData(Local::NameRole, name);
    item->setData(Local::CheckedRole, false);

    auto* row = new QWidget(_TestCaseList);
    row->setObjectName(QStringLiteral("SimRegressionTestCaseRow"));
    row->setCursor(Qt::PointingHandCursor);
    row->setAutoFillBackground(false);
    row->setStyleSheet(QStringLiteral("QWidget#SimRegressionTestCaseRow { background: transparent; }"));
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
    _TestCaseList->setItemWidget(item, row);
}

//-----
// Function: MetroSimRegressionSelectDialog::ToggleRow()
// Date: 19.11.2026
// Flip one row. A new check clears the empty-selection error and may check select all.
//-----
void MetroSimRegressionSelectDialog::ToggleRow(QWidget* rowWidget)
{
    if (_TestCaseList == nullptr || rowWidget == nullptr)
    {
        return;
    }

    for (int row = 0; row < _TestCaseList->count(); ++row)
    {
        QListWidgetItem* item = _TestCaseList->item(row);
        if (item == nullptr || _TestCaseList->itemWidget(item) != rowWidget)
        {
            continue;
        }

        bool const checked = !Local::IsChecked(item);
        SetRowChecked(item, checked);
        SyncSelectAllBox();
        if (checked)
        {
            SetErrorMessage(QString());
        }
        return;
    }
}

//-----
// Function: MetroSimRegressionSelectDialog::SetRowChecked()
// Date: 19.11.2026
// Keep the item flag and the visible checkbox on the same value.
//-----
void MetroSimRegressionSelectDialog::SetRowChecked(QListWidgetItem* item, bool checked)
{
    if (_TestCaseList == nullptr || item == nullptr)
    {
        return;
    }

    item->setData(Local::CheckedRole, checked);
    QWidget* rowWidget = _TestCaseList->itemWidget(item);
    if (rowWidget == nullptr)
    {
        return;
    }

    if (auto* checkBox = rowWidget->findChild<QCheckBox*>())
    {
        checkBox->setChecked(checked);
    }
}

//-----
// Function: MetroSimRegressionSelectDialog::SyncSelectAllBox()
// Date: 19.11.2026
// Reflect whether every row is checked. Block the signal so one uncheck does not clear the rest.
//-----
void MetroSimRegressionSelectDialog::SyncSelectAllBox()
{
    if (_SelectAll == nullptr || _TestCaseList == nullptr || _TestCaseList->count() == 0)
    {
        return;
    }

    bool allChecked = true;
    for (int row = 0; row < _TestCaseList->count(); ++row)
    {
        if (!Local::IsChecked(_TestCaseList->item(row)))
        {
            allChecked = false;
            break;
        }
    }

    bool const blocked = _SelectAll->blockSignals(true);
    _SelectAll->setChecked(allChecked);
    _SelectAll->blockSignals(blocked);
}

//-----
// Function: MetroSimRegressionSelectDialog::SelectedTestBenchName()
// Changed: 19.11.2026 — Ignore a current row hidden by the test-bench name filter.
// Date: 19.11.2026
// Text of the current test-bench row.
//-----
QString MetroSimRegressionSelectDialog::SelectedTestBenchName() const
{
    if (_TestBenchList == nullptr || _TestBenchList->currentItem() == nullptr)
    {
        return QString();
    }

    // Changed: 19.11.2026 — A filtered-out bench is not a selection.
    int const row = _TestBenchList->row(_TestBenchList->currentItem());
    if (row < 0 || _TestBenchList->isRowHidden(row))
    {
        return QString();
    }
    return _TestBenchList->currentItem()->text();
}

//-----
// Function: MetroSimRegressionSelectDialog::AllTestCaseNames()
// Date: 19.11.2026
// Every test-case name, including rows the filter has hidden.
//-----
QStringList MetroSimRegressionSelectDialog::AllTestCaseNames() const
{
    QStringList names;
    if (_TestCaseList == nullptr)
    {
        return names;
    }

    for (int row = 0; row < _TestCaseList->count(); ++row)
    {
        QListWidgetItem const* item = _TestCaseList->item(row);
        if (item == nullptr)
        {
            continue;
        }
        names.append(item->data(Local::NameRole).toString());
    }
    return names;
}

//-----
// Function: MetroSimRegressionSelectDialog::VisibleCheckedNames()
// Date: 19.11.2026
// Checked names that the filter has not hidden.
//-----
QStringList MetroSimRegressionSelectDialog::VisibleCheckedNames() const
{
    QStringList names;
    if (_TestCaseList == nullptr)
    {
        return names;
    }

    for (int row = 0; row < _TestCaseList->count(); ++row)
    {
        QListWidgetItem const* item = _TestCaseList->item(row);
        if (item == nullptr || _TestCaseList->isRowHidden(row) || !Local::IsChecked(item))
        {
            continue;
        }
        names.append(item->data(Local::NameRole).toString());
    }
    return names;
}

//-----
// Function: MetroSimRegressionSelectDialog::ApplyTestBenchNameFilter()
// Date: 19.11.2026
// Hide test-bench rows whose name fails the wildcard. Empty and "*" show all.
// A current row that becomes hidden is cleared.
//-----
void MetroSimRegressionSelectDialog::ApplyTestBenchNameFilter(QString const& filterText)
{
    if (_TestBenchList == nullptr)
    {
        return;
    }

    for (int row = 0; row < _TestBenchList->count(); ++row)
    {
        QListWidgetItem* item = _TestBenchList->item(row);
        if (item == nullptr)
        {
            continue;
        }

        bool const visible = AL_Comm::Utils::String::Filter::IsAvail(filterText, item->text());
        _TestBenchList->setRowHidden(row, !visible);
    }

    QListWidgetItem* current = _TestBenchList->currentItem();
    if (current == nullptr)
    {
        return;
    }

    int const currentRow = _TestBenchList->row(current);
    if (currentRow >= 0 && _TestBenchList->isRowHidden(currentRow))
    {
        _TestBenchList->setCurrentItem(nullptr);
    }
}

//-----
// Function: MetroSimRegressionSelectDialog::ApplyNameFilter()
// Date: 19.11.2026
// Hide rows whose name fails the wildcard. Empty and "*" show all.
//-----
void MetroSimRegressionSelectDialog::ApplyNameFilter(QString const& filterText)
{
    if (_TestCaseList == nullptr)
    {
        return;
    }

    for (int row = 0; row < _TestCaseList->count(); ++row)
    {
        QListWidgetItem* item = _TestCaseList->item(row);
        if (item == nullptr)
        {
            continue;
        }

        QString const name = item->data(Local::NameRole).toString();
        bool const visible = AL_Comm::Utils::String::Filter::IsAvail(filterText, name);
        _TestCaseList->setRowHidden(row, !visible);
    }
}

//-----
// Function: MetroSimRegressionSelectDialog::SetErrorMessage()
// Date: 19.11.2026
// Fill the reserved line above OK. An empty string keeps the height.
//-----
void MetroSimRegressionSelectDialog::SetErrorMessage(QString const& message)
{
    if (_ErrorLabel != nullptr)
    {
        _ErrorLabel->setText(message);
    }
}

//-----
// Function: MetroSimRegressionSelectDialog::slotTestBenchCurrentChanged()
// Date: 19.11.2026
// A newly current non-empty bench clears the inline error.
//-----
void MetroSimRegressionSelectDialog::slotTestBenchCurrentChanged(QListWidgetItem* current)
{
    if (current != nullptr && !current->text().isEmpty())
    {
        SetErrorMessage(QString());
    }
}

//-----
// Function: MetroSimRegressionSelectDialog::slotTestBenchFilterStringSent()
// Changed: 17.12.2026 — Accept the group name. The only group is Name, so rows still match the name.
//-----
//-----
// Function: MetroSimRegressionSelectDialog::slotTestBenchFilterStringSent()
// Date: 19.11.2026
// Test-bench MetroFilterBar Send and Enter apply the name filter.
//-----
void MetroSimRegressionSelectDialog::slotTestBenchFilterStringSent(QString const& filterGroup, QString const& filterText)
{
    Q_UNUSED(filterGroup);
    ApplyTestBenchNameFilter(filterText);
}

//-----
// Function: MetroSimRegressionSelectDialog::slotFilterStringSent()
// Changed: 17.12.2026 — Accept the group name. The only group is Name, so rows still match the name.
//-----
//-----
// Function: MetroSimRegressionSelectDialog::slotFilterStringSent()
// Date: 19.11.2026
// MetroFilterBar Send and Enter apply the name filter.
//-----
void MetroSimRegressionSelectDialog::slotFilterStringSent(QString const& filterGroup, QString const& filterText)
{
    Q_UNUSED(filterGroup);
    ApplyNameFilter(filterText);
}

//-----
// Function: MetroSimRegressionSelectDialog::slotSelectAllChanged()
// Date: 19.11.2026
// Drive every row from the checkbox. Checked also clears the empty-selection error.
//-----
void MetroSimRegressionSelectDialog::slotSelectAllChanged(bool checked)
{
    if (_TestCaseList == nullptr)
    {
        return;
    }

    for (int row = 0; row < _TestCaseList->count(); ++row)
    {
        SetRowChecked(_TestCaseList->item(row), checked);
    }
    if (checked)
    {
        SetErrorMessage(QString());
    }
}

//-----
// Function: MetroSimRegressionSelectDialog::OnAffirmative()
// Date: 19.11.2026
// Refuse OK until one bench is current and at least one test case will be returned.
//-----
void MetroSimRegressionSelectDialog::OnAffirmative()
{
    if (SelectedTestBenchName().isEmpty())
    {
        SetErrorMessage(QStringLiteral("Please select a test bench."));
        return;
    }

    bool const selectAll = _SelectAll != nullptr && _SelectAll->isChecked();
    QStringList const names = selectAll ? AllTestCaseNames() : VisibleCheckedNames();
    if (names.isEmpty())
    {
        SetErrorMessage(QStringLiteral("Please select at least one test case."));
        return;
    }

    SetErrorMessage(QString());
    Finish(true);
}

//-----
// Function: MetroSimRegressionSelectDialog::OnCancel()
// Date: 19.11.2026
// Cancel and Esc drop the selection.
//-----
void MetroSimRegressionSelectDialog::OnCancel()
{
    Finish(false);
}

//-----
// Function: MetroSimRegressionSelectDialog::Finish()
// Date: 19.11.2026
// Snapshot the bench and case names, then close the MetroWidgetDialog host.
//-----
void MetroSimRegressionSelectDialog::Finish(bool accepted)
{
    _Accepted = accepted;
    if (accepted)
    {
        bool const selectAll = _SelectAll != nullptr && _SelectAll->isChecked();
        _SelectedTestBench = SelectedTestBenchName();
        _SelectedTestCases = selectAll ? AllTestCaseNames() : VisibleCheckedNames();
    }
    else
    {
        _SelectedTestBench.clear();
        _SelectedTestCases.clear();
    }
    emit signalFinished();
}

}
