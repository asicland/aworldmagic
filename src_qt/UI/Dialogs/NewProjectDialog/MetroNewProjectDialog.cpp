#include <UI/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Validation/Project/Create.h>
#include <AL_Signal2/AwmSignal2.h>
#include <KactusAPI/GlobalLibraryHandler.h>
#include <KactusAPI/LibraryItem.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>
#include <AL_Theme/Widgets/MetroComboBox.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>

#include "MetroNewProjectDialog.h"
#include <UI/Common/AwmFileDialog.h>

namespace AL_UI2
{

    namespace
    {
        using AL_Comm::Validation::Project::Create;
        using AL_Comm::Validation::Project::CreateError;
        using AL_Comm::Validation::Project::CreateInput;

        MetroLineEdit* CreateMetroField(QWidget* parent, QString const& watermark, bool floatingWatermark = true)
        {
            auto* field = new MetroLineEdit(parent);
            field->SetWatermark(watermark);
            field->SetFloatingWatermark(floatingWatermark);
            field->setMinimumHeight(32);
            return field;
        }

        // Sample Selection ComboBox type 4: floating watermark + clear. Added: 31.08.2026
        MetroComboBox* CreateMetroCombo(QWidget* parent, QString const& watermark)
        {
            auto* combo = new MetroComboBox(parent);
            combo->SetWatermark(watermark);
            combo->SetFloatingWatermark(true);
            combo->SetClearButton(true);
            return combo;
        }

        // Combo items: 0=CM0, 1=CM3, 2=RISC-V, 3=Custom.
        // Changed: 22.09.2026 — Drop CA53 from New Project CPU Type combo.
        // Added: 31.08.2026
        ECpuType CpuTypeFromComboIndex(int index)
        {
            switch (index)
            {
                case 0: return ECpuType::CM0;
                case 1: return ECpuType::CM3;
                case 2: return ECpuType::RISC_V;
                case 3: return ECpuType::Custom;
                default: return ECpuType::Unknown;
            }
        }

        // Inverse of CpuTypeFromComboIndex; Unknown → CM3 (legacy default). Added: 09.09.2026
        // Changed: 22.09.2026 — Drop CA53 mapping.
        int ComboIndexFromCpuType(ECpuType cpuType)
        {
            switch (cpuType)
            {
                case ECpuType::CM0: return 0;
                case ECpuType::CM3: return 1;
                case ECpuType::RISC_V: return 2;
                case ECpuType::Custom: return 3;
                default: return 1;
            }
        }

        // QSettings key for last New Project CPU Type (AwmConst string). Added: 09.09.2026
        QString const& IniKeyLastCpuType()
        {
            static QString const key = QStringLiteral("Dialog/NewProject/lastCpuType");
            return key;
        }

        // Restore combo index from last Create; default CM3 (1). Added: 09.09.2026
        int LoadLastCpuTypeComboIndex()
        {
            QString const saved = QSettings().value(IniKeyLastCpuType()).toString();
            if (saved.isEmpty())
            {
                return 1;
            }
            ECpuType const cpuType = AwmConst::Inst()->GetECpuTypeFromString(saved);
            return ComboIndexFromCpuType(cpuType);
        }

        // Persist CPU Type after successful Create. Added: 09.09.2026
        void SaveLastCpuType(ECpuType cpuType)
        {
            if (cpuType == ECpuType::Unknown)
            {
                return;
            }
            QSettings().setValue(
                IniKeyLastCpuType(),
                AwmConst::Inst()->GetECpuTypeToString(cpuType));
        }

        // Ask MainWindow (ancestor/top-level) to close all open documents. Added: 09.09.2026
        // Changed: 15.09.2026 — Skip widgets without the method to avoid QMetaObject warnings
        // (MetroWidgetDialog is an ancestor of window() but has no TryCloseAllOpenDocuments).
        bool TryCloseAllOpenDocuments(QWidget* start)
        {
            auto tryInvoke = [](QWidget* w, bool* closedOut) -> bool
            {
                if (w == nullptr || w->metaObject() == nullptr)
                {
                    return false;
                }

                if (w->metaObject()->indexOfMethod("TryCloseAllOpenDocuments()") < 0)
                {
                    return false;
                }

                return QMetaObject::invokeMethod(
                    w,
                    "TryCloseAllOpenDocuments",
                    Qt::DirectConnection,
                    Q_RETURN_ARG(bool, *closedOut));
            };

            for (QWidget* w = start; w != nullptr; w = w->parentWidget())
            {
                bool closed = false;
                if (tryInvoke(w, &closed))
                {
                    return closed;
                }
            }

            for (QWidget* tl : QApplication::topLevelWidgets())
            {
                bool closed = false;
                if (tryInvoke(tl, &closed))
                {
                    return closed;
                }
            }

            return true;
        }

        // Restrict LineEdit input to folder-safe characters. Added: 11.09.2026
        // Changed: 17.09.2026 — Pattern from AL_Comm::Validation::Project::Create.
        void AttachDirectoryNameValidator(MetroLineEdit* field)
        {
            if (!field || !field->LineEdit())
            {
                return;
            }
            auto* validator = new QRegularExpressionValidator(
                QRegularExpression(Create::DirectoryNameAllowlistPattern()),
                field->LineEdit());
            field->LineEdit()->setValidator(validator);
        }
    }

    //-----
    // Function: MetroNewProjectDialog::MetroNewProjectDialog()
    // Date: 31.08.2026
    // Metro card with the same Name/SOC/Vendor/Version/CPU/Ver fields as NewProjectDialog.
    //-----
    MetroNewProjectDialog::MetroNewProjectDialog(QWidget* parent, MetroDialogSettings const& settings)
        : MetroBaseDialog(parent, settings)
        , _ProjectDirectoryField(nullptr)
        , _BrowseDirectoryButton(nullptr)
        , _NameField(nullptr)
        , _SocNameField(nullptr)
        , _VendorField(nullptr)
        , _VersionField(nullptr)
        , _CpuTypeCombo(nullptr)
        , _ProjectVersionCombo(nullptr)
        , _ErrorLabel(nullptr)
        , _CreateButton(nullptr)
        , _CancelButton(nullptr)
    {
        SetTitle(tr("New Project"));
        SetupForm();
        ApplyProjectVersionForCpuType();
    }

    //-----
    // Function: MetroNewProjectDialog::Exec()
    // Date: 31.08.2026
    // Changed: 31.08.2026 — Sample Dialogs path: MetroWidgetDialog QDialog, Accented card, no DIM.
    // Changed: 31.08.2026 — Default Theme fill; Accent is the MetroWidgetDialog frame only.
    // Changed: 04.09.2026 — Compact L/R content margins (match top ~10px).
    //-----
    void MetroNewProjectDialog::Exec(QWidget* owner)
    {
        MetroDialogSettings settings;
        settings.AffirmativeButtonText = QStringLiteral("Create");
        settings.NegativeButtonText = QStringLiteral("Cancel");
        settings.ColorScheme = EMetroDialogColorScheme::Theme;
        settings.AnimateShow = false;
        settings.AnimateHide = false;
        // Same inset as MetroBaseDialog top margin. Added: 04.09.2026
        settings.ContentSideMarginPx = 10*4;

        auto* dialog = new MetroNewProjectDialog(nullptr, settings);
        MetroWidgetDialog::ExecCard(owner, dialog);
    }

    void MetroNewProjectDialog::showEvent(QShowEvent* event)
    {
        MetroBaseDialog::showEvent(event);
        RefreshVendorDatabase();
        if (_NameField && _NameField->LineEdit())
        {
            _NameField->LineEdit()->setFocus();
        }
    }

    //-----
    // Function: MetroNewProjectDialog::SetupForm()
    // Changed: 04.09.2026 — Bottom margin under Create/Cancel; reserve inline error slot
    // between Project Version and the button row (label always keeps min height).
    // Changed: 04.09.2026 — Project Directory + browse; 3-column x 4-row field grid.
    // Changed: 04.09.2026 — Equal col0/col1 min width (= prior single EditBox); square browse
    // button EditHeight x EditHeight (override global QPushButton min-width: 100px).
    // Changed: 04.09.2026 — Error + Create/Cancel span grid columns 0–1 so buttons end at
    // Column2 (SOC/Design/Project Version), not under the browse Column3.
    //-----
    void MetroNewProjectDialog::SetupForm()
    {
        QWidget* host = ContentHost();
        auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
        if (!rootLayout)
        {
            rootLayout = new QVBoxLayout(host);
            rootLayout->setSpacing(10);
        }
        // Changed: 04.09.2026 — Bottom inset comes from the button-row margins below (avoid double pad).
        rootLayout->setContentsMargins(0, 0, 0, 0);
        rootLayout->setSpacing(10);

        SetupMetroFields();

        // Prior single-column EditBox width under ExecCard (~640) with mid stretch 1|2|1
        // (center ~50%). Two equal columns need ~2x that in the center band.
        // Added: 04.09.2026
        constexpr int kFieldColumnMinWidth = 280;
        constexpr int kEditFieldHeight = 32;
        constexpr int kFieldGridHSpacing = 10;

        auto* fieldGrid = new QGridLayout;
        fieldGrid->setContentsMargins(0, 0, 0, 0);
        fieldGrid->setHorizontalSpacing(kFieldGridHSpacing);
        fieldGrid->setVerticalSpacing(10);
        fieldGrid->setColumnStretch(0, 1);
        fieldGrid->setColumnStretch(1, 1);
        fieldGrid->setColumnStretch(2, 0);
        fieldGrid->setColumnMinimumWidth(0, kFieldColumnMinWidth);
        fieldGrid->setColumnMinimumWidth(1, kFieldColumnMinWidth);

        // Row 0: Project Directory (span 2) + square browse button.
        fieldGrid->addWidget(_ProjectDirectoryField, 0, 0, 1, 2);
        _BrowseDirectoryButton = new QPushButton(QStringLiteral("..."), host);
        _BrowseDirectoryButton->setProperty(QByteArrayLiteral("awmRole"), QStringLiteral("square"));
        // Changed: 04.09.2026 — Global QSS min-width:100px otherwise forces a wide rectangle.
        _BrowseDirectoryButton->setStyleSheet(QStringLiteral(
            "QPushButton {"
            "  min-width: %1px;"
            "  max-width: %1px;"
            "  min-height: %1px;"
            "  max-height: %1px;"
            "  padding: 0px;"
            "}")
            .arg(kEditFieldHeight));
        _BrowseDirectoryButton->setFixedSize(kEditFieldHeight, kEditFieldHeight);
        _BrowseDirectoryButton->setToolTip(tr("Browse project directory"));
        // Align with the edit box (below floating watermark), not the top of MetroLineEdit.
        fieldGrid->addWidget(_BrowseDirectoryButton, 0, 2, Qt::AlignBottom);

        // Row 1: Project Name | SOC Name
        fieldGrid->addWidget(_NameField, 1, 0);
        fieldGrid->addWidget(_SocNameField, 1, 1);

        // Row 2: Vendor | Design Version
        fieldGrid->addWidget(_VendorField, 2, 0);
        fieldGrid->addWidget(_VersionField, 2, 1);

        // Row 3: CPU Type | Project Version
        // Changed: 31.08.2026 — Replace QLabel+QComboBox with MetroComboBox type 4.
        _CpuTypeCombo = CreateMetroCombo(host, tr("CPU Type"));
        // Changed: 22.09.2026 — Drop CA53; combo is CM0, CM3, RISC-V, Custom.
        _CpuTypeCombo->ComboBox()->addItems({ QStringLiteral("CM0"), QStringLiteral("CM3"),
            QStringLiteral("RISC-V"), QStringLiteral("Custom") });
        // Changed: 09.09.2026 — Restore last Create CPU Type (default CM3 when unset).
        _CpuTypeCombo->ComboBox()->setCurrentIndex(LoadLastCpuTypeComboIndex());
        fieldGrid->addWidget(_CpuTypeCombo, 3, 0);

        _ProjectVersionCombo = CreateMetroCombo(host, tr("Project Version"));
        _ProjectVersionCombo->ComboBox()->addItems({ QStringLiteral("Ver0"), QStringLiteral("Ver1") });
        _ProjectVersionCombo->ComboBox()->setCurrentIndex(1);
        fieldGrid->addWidget(_ProjectVersionCombo, 3, 1);

        // Changed: 04.09.2026 — Always reserve space for validation text (do not hide when empty).
        // Span columns 0–1 so the message aligns with the field pair (not under the browse column).
        _ErrorLabel = new QLabel(host);
        _ErrorLabel->setStyleSheet(QStringLiteral("color: #E81123;"));
        _ErrorLabel->setWordWrap(true);
        _ErrorLabel->setMinimumHeight(36);
        _ErrorLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        _ErrorLabel->clear();
        fieldGrid->addWidget(_ErrorLabel, 4, 0, 1, 2);

        // Changed: 04.09.2026 — Match MetroMessageDialog button-row vertical padding.
        // Changed: 04.09.2026 — Place Create/Cancel under columns 0–1 (Column2 right edge),
        // not the full content width (which includes the browse Column3).
        auto* buttonRow = new QWidget(host);
        auto* buttonLayout = new QHBoxLayout(buttonRow);
        buttonLayout->setContentsMargins(0, 12, 0, 16);
        buttonLayout->setSpacing(8);
        buttonLayout->addStretch(1);
        _CreateButton = CreateDialogButton(
            _Settings.AffirmativeButtonText.isEmpty() ? tr("Create") : _Settings.AffirmativeButtonText,
            false);
        _CancelButton = CreateDialogButton(
            _Settings.NegativeButtonText.isEmpty() ? tr("Cancel") : _Settings.NegativeButtonText,
            false);
        // Changed: 10.09.2026 — No setDefault; Enter must not activate Create.
        // Changed: 11.09.2026 — Create uses normal dialog role (same as Cancel).
        buttonLayout->addWidget(_CreateButton);
        buttonLayout->addWidget(_CancelButton);
        fieldGrid->addWidget(buttonRow, 5, 0, 1, 2);

        rootLayout->addLayout(fieldGrid);

        // Card uses ContentSideMarginPx (fixed L/R); min width is content only. Added: 04.09.2026
        // Changed: 04.09.2026 — Drop *2 (that was for legacy 25%|50%|25% stretch and bloated the card).
        int const centerMinWidth =
            kFieldColumnMinWidth * 2 + kFieldGridHSpacing + kEditFieldHeight;
        int const sideMargin = qMax(0, _Settings.ContentSideMarginPx);
        setMinimumWidth(centerMinWidth + sideMargin * 2);

        connect(_BrowseDirectoryButton, &QPushButton::clicked,
            this, &MetroNewProjectDialog::slotBrowseProjectDirectory);
        connect(_CpuTypeCombo->ComboBox(), QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MetroNewProjectDialog::slotCpuTypeChanged);
        connect(_ProjectVersionCombo->ComboBox(), QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MetroNewProjectDialog::slotProjectVersionChanged);
        connect(_CreateButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });
        connect(_CancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

        // Changed: 11.09.2026 — Tab on Version LineEdit must reach CPU (see eventFilter).
        _VersionField->LineEdit()->installEventFilter(this);
        _CpuTypeCombo->ComboBox()->installEventFilter(this);

        ApplyTabOrder();
    }

    void MetroNewProjectDialog::SetupMetroFields()
    {
        QWidget* host = ContentHost();
        // Added: 04.09.2026 — Read-only parent folder; default AMagic/project.
        // Changed: 17.09.2026 — Default parent from Validation::Project::Create.
        _ProjectDirectoryField = CreateMetroField(host, tr("Project Directory"));
        _ProjectDirectoryField->SetReadOnly(true);
        _ProjectDirectoryField->LineEdit()->setText(Create::DefaultParentDirectory());

        _NameField = CreateMetroField(host, tr("Project Name"));
        _SocNameField = CreateMetroField(host, tr("SOC Name"));
        _VendorField = CreateMetroField(host, tr("Vendor"));
        _VersionField = CreateMetroField(host, tr("Design Version"));

        // Changed: 11.09.2026 — Block folder-illegal characters while typing (Create still validates).
        AttachDirectoryNameValidator(_NameField);
        AttachDirectoryNameValidator(_SocNameField);
        AttachDirectoryNameValidator(_VendorField);
        AttachDirectoryNameValidator(_VersionField);

        _VendorField->EnableAutocomplete(true);
    }

    void MetroNewProjectDialog::RefreshVendorDatabase()
    {
        QStringList vendors;
        if (AL_KactusAPI::GlobalLibraryHandler* handler = AL_KactusAPI::GlobalLibraryHandler::getInstance())
        {
            if (AL_KactusAPI::LibraryItem const* root = handler->getTreeRoot())
            {
                for (AL_KactusAPI::LibraryItem* vendorItem : root->getVendors())
                {
                    if (vendorItem)
                    {
                        vendors.append(vendorItem->name());
                    }
                }
            }
        }

        vendors.sort(Qt::CaseInsensitive);
        _VendorField->SetSuggestionDatabase(vendors);
    }

    QString MetroNewProjectDialog::TrimString(QString const& text)
    {
        return text.trimmed();
    }

    //-----
    // Function: MetroNewProjectDialog::CurrentCpuType()
    // Date: 17.09.2026
    // Map CPU combo index to ECpuType (Unknown when cleared).
    //-----
    ECpuType MetroNewProjectDialog::CurrentCpuType() const
    {
        return CpuTypeFromComboIndex(_CpuTypeCombo->ComboBox()->currentIndex());
    }

    // Changed: 17.09.2026 — Uses Validation::Project::Create::RequiresVer0 (not combo index).
    bool MetroNewProjectDialog::IsCpuTypeRequiringVer0() const
    {
        return Create::RequiresVer0(CurrentCpuType());
    }

    // Changed: 17.09.2026 — Uses Validation::Project::Create::RequiresVer1 (not combo index).
    bool MetroNewProjectDialog::IsCpuTypeRequiringVer1() const
    {
        return Create::RequiresVer1(CurrentCpuType());
    }

    // Changed: 17.09.2026 — Resolve via Validation::Project::Create.
    bool MetroNewProjectDialog::IsProjectVersionVer1() const
    {
        return Create::IsProjectVersionVer1(
            CurrentCpuType(),
            _ProjectVersionCombo->ComboBox()->currentIndex());
    }

    // Changed: 17.09.2026 — Resolve via Validation::Project::Create.
    int MetroNewProjectDialog::ResolvedProjectVersionIndex() const
    {
        return Create::ResolveProjectVersion(
            CurrentCpuType(),
            _ProjectVersionCombo->ComboBox()->currentIndex());
    }

    void MetroNewProjectDialog::ApplyProjectVersionForCpuType()
    {
        if (IsCpuTypeRequiringVer0())
        {
            _ProjectVersionCombo->setEnabled(true);
            _ProjectVersionCombo->ComboBox()->setCurrentIndex(0);
            _ProjectVersionCombo->setEnabled(false);
        }
        else if (IsCpuTypeRequiringVer1())
        {
            _ProjectVersionCombo->setEnabled(true);
            _ProjectVersionCombo->ComboBox()->setCurrentIndex(1);
            _ProjectVersionCombo->setEnabled(false);
        }
        else
        {
            _ProjectVersionCombo->setEnabled(true);
        }
        ApplySocNameEnabled();
        // Changed: 11.09.2026 — Refresh Tab chain after Project Version enable/disable.
        ApplyTabOrder();
    }

    void MetroNewProjectDialog::ApplySocNameEnabled()
    {
        // Changed: 17.09.2026 — SOC applicability from Create::RequiresSocName.
        bool const ver1 = Create::RequiresSocName(ResolvedProjectVersionIndex());
        // Changed: 01.09.2026 — SetReadOnly so Ver0 SOC uses MUTED_FG read-only chrome.
        // Changed: 31.08.2026 — Keep SOC as a Tab stop (read-only on Ver0).
        // setEnabled(false) removed it from the focus chain so Tab jumped
        // Project Name → Vendor.
        _SocNameField->setEnabled(true);
        _SocNameField->LineEdit()->setEnabled(true);
        _SocNameField->SetReadOnly(!ver1);
        if (!ver1)
        {
            _SocNameField->LineEdit()->clear();
        }
    }

    //-----
    // Function: MetroNewProjectDialog::ApplyTabOrder()
    // Date: 31.08.2026
    // Changed: 04.09.2026 — Include Project Directory and browse before Name.
    // Changed: 11.09.2026 — Use Metro wrappers (focusProxy); skip disabled Project Version.
    //-----
    void MetroNewProjectDialog::ApplyTabOrder()
    {
        // Changed: 11.09.2026 — Order composites via focusProxy (LineEdit/ComboBox), not
        // nested children alone — QGridLayout column-major Tab skipped CPU Type.
        QWidget::setTabOrder(_ProjectDirectoryField, _BrowseDirectoryButton);
        QWidget::setTabOrder(_BrowseDirectoryButton, _NameField);
        QWidget::setTabOrder(_NameField, _SocNameField);
        QWidget::setTabOrder(_SocNameField, _VendorField);
        QWidget::setTabOrder(_VendorField, _VersionField);
        QWidget::setTabOrder(_VersionField, _CpuTypeCombo);
        if (_ProjectVersionCombo->isEnabled())
        {
            QWidget::setTabOrder(_CpuTypeCombo, _ProjectVersionCombo);
            QWidget::setTabOrder(_ProjectVersionCombo, _CreateButton);
        }
        else
        {
            QWidget::setTabOrder(_CpuTypeCombo, _CreateButton);
        }
        QWidget::setTabOrder(_CreateButton, _CancelButton);
    }

    //-----
    // Function: MetroNewProjectDialog::eventFilter()
    // Date: 11.09.2026
    // Tab is delivered to the focused LineEdit/ComboBox, not the dialog — intercept here.
    // Grid otherwise goes Version (col1) → disabled Project Version (col1) → Create.
    //-----
    bool MetroNewProjectDialog::eventFilter(QObject* watched, QEvent* event)
    {
        if (event->type() == QEvent::KeyPress
            && _VersionField != nullptr
            && _CpuTypeCombo != nullptr)
        {
            auto* const keyEvent = static_cast<QKeyEvent*>(event);
            QWidget* const versionEdit = _VersionField->LineEdit();
            QWidget* const cpuCombo = _CpuTypeCombo->ComboBox();
            bool const shiftTab = (keyEvent->modifiers() & Qt::ShiftModifier) != 0
                || keyEvent->key() == Qt::Key_Backtab;

            if (watched == versionEdit
                && keyEvent->key() == Qt::Key_Tab
                && !shiftTab)
            {
                cpuCombo->setFocus(Qt::TabFocusReason);
                return true;
            }
            if (watched == cpuCombo && shiftTab)
            {
                versionEdit->setFocus(Qt::BacktabFocusReason);
                return true;
            }
        }

        return MetroBaseDialog::eventFilter(watched, event);
    }

    //-----
    // Function: MetroNewProjectDialog::SetErrorMessage()
    // Changed: 04.09.2026 — Keep label visible so the reserved error slot does not collapse.
    //-----
    void MetroNewProjectDialog::SetErrorMessage(QString const& message)
    {
        _ErrorLabel->setText(message);
    }

    void MetroNewProjectDialog::ClearErrorMessage()
    {
        SetErrorMessage(QString());
    }

    //-----
    // Function: MetroNewProjectDialog::FocusForCreateError()
    // Date: 17.09.2026
    // Move focus to the field associated with a Validation CreateError.
    //-----
    void MetroNewProjectDialog::FocusForCreateError(CreateError error)
    {
        switch (error)
        {
        case CreateError::ParentDirEmpty:
        case CreateError::ParentDirMissing:
            _BrowseDirectoryButton->setFocus();
            break;
        case CreateError::ProjectNameEmpty:
        case CreateError::ProjectNameIllegalChars:
        case CreateError::ProjectNameOccupied:
            _NameField->LineEdit()->setFocus();
            break;
        case CreateError::CpuTypeEmpty:
        case CreateError::CpuTypeVersionMismatch:
            _CpuTypeCombo->ComboBox()->setFocus();
            break;
        case CreateError::ProjectVersionEmpty:
            _ProjectVersionCombo->ComboBox()->setFocus();
            break;
        case CreateError::SocNameEmptyForVer1:
        case CreateError::SocNameIllegalChars:
            _SocNameField->LineEdit()->setFocus();
            break;
        case CreateError::VendorEmpty:
        case CreateError::VendorIllegalChars:
            _VendorField->LineEdit()->setFocus();
            break;
        case CreateError::DesignVersionEmpty:
        case CreateError::DesignVersionIllegalChars:
            _VersionField->LineEdit()->setFocus();
            break;
        case CreateError::TemplateMissing:
        case CreateError::None:
        default:
            break;
        }
    }

    void MetroNewProjectDialog::slotCpuTypeChanged()
    {
        ApplyProjectVersionForCpuType();
    }

    void MetroNewProjectDialog::slotProjectVersionChanged()
    {
        ApplySocNameEnabled();
    }

    //-----
    // Function: MetroNewProjectDialog::slotBrowseProjectDirectory()
    // Date: 04.09.2026
    // Changed: 09.09.2026 — Apply Edit only when selected folder exists; otherwise keep
    // prior text and show the same inline error as OnAffirmative (deleted path from picker).
    // Changed: 13.09.2026 — Linux Qt file dialog via PlatformOptions; Windows native.
    // Changed: 17.09.2026 — Missing-dir message from Validation::Project::Create.
    // Let the user pick the parent folder for the new project (does not write INI).
    //-----
    void MetroNewProjectDialog::slotBrowseProjectDirectory()
    {
        QString startDir = TrimString(_ProjectDirectoryField->LineEdit()->text());
        if (startDir.isEmpty())
        {
            startDir = Create::DefaultParentDirectory();
        }

        QString const selected = QFileDialog::getExistingDirectory(
            this,
            tr("Select project directory"),
            startDir,
            AL_UI::AwmFileDialog::PlatformOptions(
                QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks));
        if (selected.isEmpty())
        {
            return;
        }

        // Changed: 09.09.2026 — Reject stale picker paths (e.g. folder deleted in the dialog).
        QString const cleaned = QDir::cleanPath(selected);
        if (!QDir(cleaned).exists())
        {
            SetErrorMessage(Create::Message(CreateError::ParentDirMissing, cleaned));
            _BrowseDirectoryButton->setFocus();
            return;
        }

        ClearErrorMessage();
        _ProjectDirectoryField->LineEdit()->setText(cleaned);
    }

    //-----
    // Function: MetroNewProjectDialog::OnAffirmative()
    // Changed: 11.09.2026 — Reject Project/SOC/Vendor/Version names that cannot be folder segments.
    // Date: 31.08.2026
    // Changed: 31.08.2026 — Map CPU from combo index; abort if template folder is missing
    // instead of Q_ASSERT in Base::ServiceRun.
    // Changed: 31.08.2026 — Reject empty MetroComboBox (clear button sets index -1).
    // Changed: 04.09.2026 — Create under selected Project Directory parent folder.
    // Validate fields; emit signalProjectCreateRun then signalFinished only on success.
    // Changed: 09.09.2026 — Show Busy before create; Hide via ManualReloadDone or create fail.
    // Changed: 17.09.2026 — Field checks via AL_Comm::Validation::Project::Create.
    //-----
    void MetroNewProjectDialog::OnAffirmative()
    {
        ClearErrorMessage();

        QString const parentDir = TrimString(_ProjectDirectoryField->LineEdit()->text());
        QString const projectName = TrimString(_NameField->LineEdit()->text());
        QString const socNameRaw = TrimString(_SocNameField->LineEdit()->text());
        QString const vendor = TrimString(_VendorField->LineEdit()->text());
        QString const version = TrimString(_VersionField->LineEdit()->text());

        ECpuType const cpuType = CurrentCpuType();
        int const projectVersion = ResolvedProjectVersionIndex();

        CreateInput input;
        input.ParentDir = parentDir;
        input.ProjectName = projectName;
        input.SocName = socNameRaw;
        input.Vendor = vendor;
        input.DesignVersion = version;
        input.CpuType = cpuType;
        input.ProjectVersionIndex = projectVersion;
#ifdef AL_TEST_PROJECT_CREATE
        input.CheckOccupied = false;
#else
        input.CheckOccupied = true;
#endif

        CreateError const error = Create::Validate(input);
        if (error != CreateError::None)
        {
            QString pathArg;
            if (error == CreateError::ParentDirMissing)
            {
                pathArg = parentDir;
            }
            else if (error == CreateError::TemplateMissing)
            {
                pathArg = Create::ResolveTemplatePath(
                    cpuType,
                    Create::ToEProjectVersionType(projectVersion));
            }
            SetErrorMessage(Create::Message(error, pathArg));
            FocusForCreateError(error);
            return;
        }

        QString const socName = Create::NormalizeSocName(projectVersion, socNameRaw);
        EProjectVersionType const eProjectVersionType =
            Create::ToEProjectVersionType(projectVersion);

        // Changed: 09.09.2026 — Close open documents before create/load; Cancel aborts Create.
        if (!TryCloseAllOpenDocuments(window()))
        {
            return;
        }

        // Changed: 09.09.2026 — Busy until create + project ManualReloadDone (Hide in Window).
        emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
            QStringLiteral("New Project"),
            QStringLiteral("Creating project..."));

        emit AwmSignal2::GetInst()->signalProjectCreateRun(
            projectName,
            vendor,
            version,
            cpuType,
            eProjectVersionType,
            socName,
            QDir::cleanPath(parentDir));

        // Changed: 09.09.2026 — Remember CPU Type for the next New Project dialog open.
        SaveLastCpuType(cpuType);

        emit signalFinished();
    }

    //-----
    // Function: MetroNewProjectDialog::OnCancel()
    // Date: 31.08.2026
    // Close the QDialog without creating a project.
    //-----
    void MetroNewProjectDialog::OnCancel()
    {
        emit signalFinished();
    }

} // namespace AL_UI
