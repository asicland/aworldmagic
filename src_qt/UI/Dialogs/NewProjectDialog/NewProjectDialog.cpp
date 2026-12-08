#include <UI/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Signal2/AwmSignal2.h>
#include <KactusAPI/GlobalLibraryHandler.h>
#include <KactusAPI/LibraryItem.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>
#include <AL_Theme/Widgets/MetroComboBox.h>

#include "NewProjectDialog.h"

namespace AL_UI2
{

namespace
{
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
}

//-----
// Function: NewProjectDialog::NewProjectDialog()
// Date: 28.08.2026
// Changed: 28.08.2026 — Drop redundant body title; clear inherited window icon; tighter layout.
// Metro widget dialog matching QML NewProjectDlg fields and validation.
//-----
NewProjectDialog::NewProjectDialog(QWidget* parent)
    : QDialog(parent)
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
    setWindowTitle(tr("New Project"));
    // Changed: 28.08.2026 — Do not inherit MainWindow icon on this modal form dialog.
    setWindowIcon(QIcon());
    setModal(true);
    resize(480, 380);
    SetupLayout();
    ApplyProjectVersionForCpuType();
}

NewProjectDialog::~NewProjectDialog() = default;

void NewProjectDialog::showEvent(QShowEvent* event)
{
    QDialog::showEvent(event);
    RefreshVendorDatabase();
    if (_NameField && _NameField->LineEdit())
    {
        _NameField->LineEdit()->setFocus();
    }
}

void NewProjectDialog::SetupLayout()
{
    auto* rootLayout = new QVBoxLayout(this);
    // Changed: 28.08.2026 — Tighter top margin; body starts at Metro fields (title bar only).
    rootLayout->setContentsMargins(20, 16, 20, 16);
    rootLayout->setSpacing(10);

    SetupMetroFields();

    rootLayout->addWidget(_NameField);
    rootLayout->addWidget(_SocNameField);
    rootLayout->addWidget(_VendorField);
    rootLayout->addWidget(_VersionField);

    // Changed: 31.08.2026 — MetroComboBox type 4 (same as MetroNewProjectDialog).
    _CpuTypeCombo = CreateMetroCombo(this, tr("CPU Type"));
    // Changed: 22.09.2026 — Drop CA53; combo is CM0, CM3, RISC-V, Custom.
    // Changed: 02.12.2026 — Combo lists Custom only. Index 0 is Custom, not a Ver0 lock.
    _CpuTypeCombo->ComboBox()->addItems({ QStringLiteral("Custom") });
    _CpuTypeCombo->ComboBox()->setCurrentIndex(0);
    rootLayout->addWidget(_CpuTypeCombo);

    _ProjectVersionCombo = CreateMetroCombo(this, tr("Project Version"));
    _ProjectVersionCombo->ComboBox()->addItems({ QStringLiteral("Ver0"), QStringLiteral("Ver1") });
    _ProjectVersionCombo->ComboBox()->setCurrentIndex(1);
    rootLayout->addWidget(_ProjectVersionCombo);

    _ErrorLabel = new QLabel(this);
    _ErrorLabel->setStyleSheet(QStringLiteral("color: #E81123;"));
    _ErrorLabel->setWordWrap(true);
    _ErrorLabel->hide();
    rootLayout->addWidget(_ErrorLabel);

    rootLayout->addStretch(1);

    auto* buttonRow = new QHBoxLayout;
    buttonRow->addStretch(1);
    _CreateButton = new QPushButton(tr("Create"), this);
    _CancelButton = new QPushButton(tr("Cancel"), this);
    // Changed: 28.08.2026 — Metro accent primary + flat secondary (awm-metro-base.qss).
    _CreateButton->setProperty("awmRole", "squareAccent");
    _CancelButton->setProperty("awmRole", "flat");
    _CreateButton->setDefault(true);
    buttonRow->addWidget(_CreateButton);
    buttonRow->addWidget(_CancelButton);
    rootLayout->addLayout(buttonRow);

    connect(_CpuTypeCombo->ComboBox(), QOverload<int>::of(&QComboBox::currentIndexChanged),
        this, &NewProjectDialog::slotCpuTypeChanged);
    connect(_ProjectVersionCombo->ComboBox(), QOverload<int>::of(&QComboBox::currentIndexChanged),
        this, &NewProjectDialog::slotProjectVersionChanged);
    connect(_CreateButton, &QPushButton::clicked, this, &NewProjectDialog::slotCreateClicked);
    connect(_CancelButton, &QPushButton::clicked, this, &QDialog::reject);

    ApplyTabOrder();
}

void NewProjectDialog::SetupMetroFields()
{
    _NameField = CreateMetroField(this, tr("Project Name"));
    _SocNameField = CreateMetroField(this, tr("SOC Name"));
    _VendorField = CreateMetroField(this, tr("Vendor"));
    _VersionField = CreateMetroField(this, tr("Design Version"));

    _VendorField->EnableAutocomplete(true);

    _NameField->LineEdit()->setFocus();
}

void NewProjectDialog::RefreshVendorDatabase()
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

QString NewProjectDialog::TrimString(QString const& text)
{
    return text.trimmed();
}

bool NewProjectDialog::IsCpuTypeRequiringVer0() const
{
    // Changed: 22.09.2026 — After CA53 removal: 0=CM0, 2=RISC-V.
    // Changed: 02.12.2026 — Custom does not lock Project Version. Index 0 is Custom.
    return false;
}

bool NewProjectDialog::IsCpuTypeRequiringVer1() const
{
    // Changed: 22.09.2026 — No CPU type locks Ver1 (CA53 removed).
    return false;
}

bool NewProjectDialog::IsProjectVersionVer1() const
{
    if (IsCpuTypeRequiringVer1())
    {
        return true;
    }
    if (IsCpuTypeRequiringVer0())
    {
        return false;
    }
    return _ProjectVersionCombo->ComboBox()->currentIndex() == 1;
}

int NewProjectDialog::ResolvedProjectVersionIndex() const
{
    if (IsCpuTypeRequiringVer0())
    {
        return 0;
    }
    if (IsCpuTypeRequiringVer1())
    {
        return 1;
    }
    return _ProjectVersionCombo->ComboBox()->currentIndex();
}

void NewProjectDialog::ApplyProjectVersionForCpuType()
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
}

void NewProjectDialog::ApplySocNameEnabled()
{
    bool const ver1 = IsProjectVersionVer1();
    // Changed: 01.09.2026 — SetReadOnly so Ver0 SOC uses MUTED_FG read-only chrome.
    // Changed: 31.08.2026 — Keep SOC as a Tab stop (read-only on Ver0).
    _SocNameField->setEnabled(true);
    _SocNameField->LineEdit()->setEnabled(true);
    _SocNameField->SetReadOnly(!ver1);
    if (!ver1)
    {
        _SocNameField->LineEdit()->clear();
    }
}

//-----
// Function: NewProjectDialog::ApplyTabOrder()
// Date: 31.08.2026
// Project Name → SOC Name → Vendor → Version → CPU → Project Version → buttons.
//-----
void NewProjectDialog::ApplyTabOrder()
{
    QWidget::setTabOrder(_NameField->LineEdit(), _SocNameField->LineEdit());
    QWidget::setTabOrder(_SocNameField->LineEdit(), _VendorField->LineEdit());
    QWidget::setTabOrder(_VendorField->LineEdit(), _VersionField->LineEdit());
    QWidget::setTabOrder(_VersionField->LineEdit(), _CpuTypeCombo->ComboBox());
    QWidget::setTabOrder(_CpuTypeCombo->ComboBox(), _ProjectVersionCombo->ComboBox());
    QWidget::setTabOrder(_ProjectVersionCombo->ComboBox(), _CreateButton);
    QWidget::setTabOrder(_CreateButton, _CancelButton);
}

void NewProjectDialog::SetErrorMessage(QString const& message)
{
    _ErrorLabel->setText(message);
    _ErrorLabel->setVisible(!message.isEmpty());
}

void NewProjectDialog::ClearErrorMessage()
{
    SetErrorMessage(QString());
}

void NewProjectDialog::slotCpuTypeChanged()
{
    ApplyProjectVersionForCpuType();
}

void NewProjectDialog::slotProjectVersionChanged()
{
    ApplySocNameEnabled();
}

// Changed: 31.08.2026 — Reject empty MetroComboBox (clear button sets index -1).
void NewProjectDialog::slotCreateClicked()
{
    ClearErrorMessage();

    QString const projectName = TrimString(_NameField->LineEdit()->text());
    QString const socName = TrimString(_SocNameField->LineEdit()->text());
    QString const vendor = TrimString(_VendorField->LineEdit()->text());
    QString const version = TrimString(_VersionField->LineEdit()->text());

    if (projectName.isEmpty())
    {
        SetErrorMessage(tr("Project name field must be filled"));
        _NameField->LineEdit()->setFocus();
        return;
    }

    if (_CpuTypeCombo->ComboBox()->currentIndex() < 0)
    {
        SetErrorMessage(tr("CPU type field must be filled"));
        _CpuTypeCombo->ComboBox()->setFocus();
        return;
    }

    int const projectVersion = ResolvedProjectVersionIndex();
    if (projectVersion < 0)
    {
        SetErrorMessage(tr("Project version field must be filled"));
        _ProjectVersionCombo->ComboBox()->setFocus();
        return;
    }
    if (projectVersion == 1 && socName.isEmpty())
    {
        SetErrorMessage(tr("SOC name field must be filled for Project Version Ver1"));
        _SocNameField->LineEdit()->setFocus();
        return;
    }

    if (vendor.isEmpty())
    {
        SetErrorMessage(tr("Design vendor field must be filled"));
        _VendorField->LineEdit()->setFocus();
        return;
    }

    if (version.isEmpty())
    {
        SetErrorMessage(tr("Design version field must be filled"));
        _VersionField->LineEdit()->setFocus();
        return;
    }

    QString projectPath = AwmProperties::Inst()->getDir_AMagic_project(projectName);
    if (!QFileInfo(projectPath).isAbsolute())
    {
        projectPath = QFileInfo(projectPath).absoluteFilePath();
    }

    if (QDir(projectPath).exists())
    {
#ifndef AL_TEST_PROJECT_CREATE
        SetErrorMessage(tr("Project name aleady occupied"));
        _NameField->LineEdit()->setFocus();
        return;
#endif
    }

    EProjectVersionType const eProjectVersionType = projectVersion == 1
        ? EProjectVersionType::Ver_1
        : EProjectVersionType::Ver_0;

    emit AwmSignal2::GetInst()->signalProjectCreateRun(
        projectName,
        vendor,
        version,
        AwmConst::Inst()->GetECpuTypeFromString(_CpuTypeCombo->ComboBox()->currentText()),
        eProjectVersionType,
        socName,
        QString());

    accept();
}

} // namespace AL_UI
