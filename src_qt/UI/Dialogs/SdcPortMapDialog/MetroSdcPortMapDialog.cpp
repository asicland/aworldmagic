#include <UI/BuildOptions.h>
#include <AL_Sim/Header.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <IPXACTmodels/Design/ComponentInstance.h>

#include "MetroSdcPortMapDialog.h"

namespace AL_UI2
{
namespace
{
namespace Local
{
QComboBox* ObjectTypeCombo(QWidget* parent)
{
    auto* combo = new QComboBox(parent);
    combo->addItem(QStringLiteral("get_pins"));
    combo->addItem(QStringLiteral("get_ports"));
    return combo;
}

QLineEdit* ReadOnlyLine(QString const& text, QWidget* parent)
{
    auto* edit = new QLineEdit(text, parent);
    edit->setReadOnly(true);
    return edit;
}

//-----
// Function: Local::MegaHertz()
// Date: 10.12.2026
// Parses Freq(MHz). A blank or non-numeric field is 0.
//-----
float MegaHertz(QString const& text)
{
    bool ok = false;
    float const value = text.toFloat(&ok);
    if (!ok)
    {
        return 0.0f;
    }
    return value;
}

//-----
// Function: Local::WholeNumber()
// Date: 10.12.2026
// Parses Source_Idx and Divide. A blank or non-numeric field is 0.
//-----
int WholeNumber(QString const& text)
{
    bool ok = false;
    int const value = text.toInt(&ok);
    if (!ok)
    {
        return 0;
    }
    return value;
}

//-----
// Function: Local::SameFloat()
// Date: 10.12.2026
// Compares Freq(MHz). Both zeros match, including a blank field parsed as 0.
//-----
bool SameFloat(float left, float right)
{
    if (qFuzzyIsNull(left) && qFuzzyIsNull(right))
    {
        return true;
    }

    return qFuzzyCompare(left, right);
}

//-----
// Function: Local::SelectObjectType()
// Date: 10.12.2026
// Selects get_pins or get_ports. An unknown value leaves the combo unchanged.
//-----
void SelectObjectType(QComboBox* combo, QString const& text)
{
    int const index = combo->findText(text);
    if (index < 0)
    {
        return;
    }

    combo->setCurrentIndex(index);
}

//-----
// Function: Local::SameClkIn()
// Date: 10.12.2026
// Compares Enable and the CLK_IN_INFO fields the card edits.
//-----
bool SameClkIn(
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::ClkInInfo> const& current,
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::ClkInInfo> const& built)
{
    if (current.isNull() || built.isNull())
    {
        return current.isNull() && built.isNull();
    }

    return current->GetObjectType() == built->GetObjectType()
        && SameFloat(current->GetFreqMHz(), built->GetFreqMHz());
}

//-----
// Function: Local::SameCmuDiv()
// Date: 10.12.2026
// Compares Enable and the CMU_DIV_INFO fields the card edits.
//-----
bool SameCmuDiv(
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuDivInfo> const& current,
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuDivInfo> const& built)
{
    if (current.isNull() || built.isNull())
    {
        return current.isNull() && built.isNull();
    }

    return current->GetSourceIdx() == built->GetSourceIdx()
        && current->GetDivide() == built->GetDivide();
}

//-----
// Function: Local::SameCmuDivSrc()
// Date: 10.12.2026
// Compares Enable and the CMU_DIV_SRC_INFO fields the card edits.
//-----
bool SameCmuDivSrc(
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuDivSrcInfo> const& current,
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuDivSrcInfo> const& built)
{
    if (current.isNull() || built.isNull())
    {
        return current.isNull() && built.isNull();
    }

    return current->GetObjectType() == built->GetObjectType();
}

//-----
// Function: Local::SameCmuOut()
// Date: 10.12.2026
// Compares Enable and the CMU_OUT_INFO fields the card edits.
//-----
bool SameCmuOut(
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuOutInfo> const& current,
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuOutInfo> const& built)
{
    if (current.isNull() || built.isNull())
    {
        return current.isNull() && built.isNull();
    }

    return current->GetSourceIdx() == built->GetSourceIdx();
}

//-----
// Function: Local::SameCmuOutSrc()
// Date: 10.12.2026
// Compares Enable and the CMU_OUT_SRC_INFO fields the card edits.
//-----
bool SameCmuOutSrc(
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuOutSrcInfo> const& current,
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuOutSrcInfo> const& built)
{
    if (current.isNull() || built.isNull())
    {
        return current.isNull() && built.isNull();
    }

    return current->GetObjectType() == built->GetObjectType();
}

//-----
// Function: Local::SameRstSync()
// Date: 12.12.2026
// Compares Enable. A marked pin matches another marked pin.
//-----
bool SameRstSync(
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::RstSyncFfObj> const& current,
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::RstSyncFfObj> const& built)
{
    return current.isNull() == built.isNull();
}

//-----
// Function: Local::SameIdealNet()
// Date: 12.12.2026
// Compares Enable and the IDEAL_NET_OBJ object type.
//-----
bool SameIdealNet(
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::IdealNetObj> const& current,
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::IdealNetObj> const& built)
{
    if (current.isNull() || built.isNull())
    {
        return current.isNull() && built.isNull();
    }

    return current->GetObjectType() == built->GetObjectType();
}

//-----
// Function: Local::ClockNameOf()
// Date: 11.12.2026
// Clock tab text. A null facade or pin is empty.
//-----
QString ClockNameOf(QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> const& facade)
{
    if (facade.isNull() || facade->GetClockPin().isNull())
    {
        return QString();
    }

    return facade->GetClockPin()->GetClockName();
}
}
}

//-----
// Function: MetroSdcPortMapDialog::MetroSdcPortMapDialog()
// Changed: 10.12.2026 — Keep the stored facade and show its rows after the tabs exist.
// Date: 10.12.2026
// Stores the port-map identity and builds the five SDC tabs.
//-----
MetroSdcPortMapDialog::MetroSdcPortMapDialog(
    QWidget* parent,
    MetroDialogSettings const& settings,
    AL_IPXACTModels::ComponentInstance* componentInstance,
    QString const& logicalPort,
    QString const& physicalPort,
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> const& current)
    : MetroBaseDialog(parent, settings)
    , _Current(current)
    , _InstanceName(componentInstance != nullptr ? componentInstance->getInstanceName() : QString())
    , _LogicalPort(logicalPort)
    , _PhysicalPort(physicalPort)
    , _ClockName(nullptr)
    , _ClkInEnable(nullptr)
    , _ClkInObjectType(nullptr)
    , _ClkInFreq(nullptr)
    , _CmuDivEnable(nullptr)
    , _CmuDivSourceIdx(nullptr)
    , _CmuDivDivide(nullptr)
    , _CmuDivSrcEnable(nullptr)
    , _CmuDivSrcObjectType(nullptr)
    , _CmuOutEnable(nullptr)
    , _CmuOutSourceIdx(nullptr)
    , _CmuOutSrcEnable(nullptr)
    , _CmuOutSrcObjectType(nullptr)
    , _RstSyncEnable(nullptr)
    , _IdealNetEnable(nullptr)
    , _IdealNetObjectType(nullptr)
    , _Accepted(false)
{
    SetTitle(QStringLiteral("SDC"));
    SetupForm();
    ApplyCurrent();
}

//-----
// Function: MetroSdcPortMapDialog::~MetroSdcPortMapDialog()
// Date: 10.12.2026
// Defined here so the stored Facade is destroyed where its type is complete.
//-----
MetroSdcPortMapDialog::~MetroSdcPortMapDialog() = default;

//-----
// Function: MetroSdcPortMapDialog::ApplyCurrent()
// Changed: 11.12.2026 — Show the shared clock name on the Clock tab. Table tabs no longer have a clock name.
// Date: 10.12.2026
// Fills each tab from a stored row. A null row stays disabled.
//-----
void MetroSdcPortMapDialog::ApplyCurrent()
{
    if (_Current.isNull())
    {
        return;
    }

    _ClockName->setText(Local::ClockNameOf(_Current));
    QString const objectType = _Current->GetClockPin().isNull()
        ? QString()
        : _Current->GetClockPin()->GetObjectType();
    Local::SelectObjectType(_ClkInObjectType, objectType);
    Local::SelectObjectType(_CmuDivSrcObjectType, objectType);
    Local::SelectObjectType(_CmuOutSrcObjectType, objectType);

    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::ClkInInfo> const clkIn = _Current->GetClkInInfo();
    if (!clkIn.isNull())
    {
        _ClkInFreq->setText(QString::number(static_cast<double>(clkIn->GetFreqMHz()), 'f', 1));
        _ClkInEnable->setChecked(true);
    }

    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuDivInfo> const cmuDiv = _Current->GetCmuDivInfo();
    if (!cmuDiv.isNull())
    {
        _CmuDivSourceIdx->setText(QString::number(cmuDiv->GetSourceIdx()));
        _CmuDivDivide->setText(QString::number(cmuDiv->GetDivide()));
        _CmuDivEnable->setChecked(true);
    }

    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuDivSrcInfo> const cmuDivSrc = _Current->GetCmuDivSrcInfo();
    if (!cmuDivSrc.isNull())
    {
        _CmuDivSrcEnable->setChecked(true);
    }

    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuOutInfo> const cmuOut = _Current->GetCmuOutInfo();
    if (!cmuOut.isNull())
    {
        _CmuOutSourceIdx->setText(QString::number(cmuOut->GetSourceIdx()));
        _CmuOutEnable->setChecked(true);
    }

    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuOutSrcInfo> const cmuOutSrc = _Current->GetCmuOutSrcInfo();
    if (!cmuOutSrc.isNull())
    {
        _CmuOutSrcEnable->setChecked(true);
    }

    // Changed: 12.12.2026 — Show the stored reset-sync and ideal-network marks.
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::RstSyncFfObj> const rstSync = _Current->GetRstSyncFfObj();
    if (!rstSync.isNull())
    {
        _RstSyncEnable->setChecked(true);
    }

    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::IdealNetObj> const idealNet = _Current->GetIdealNetObj();
    if (!idealNet.isNull())
    {
        Local::SelectObjectType(_IdealNetObjectType, idealNet->GetObjectType());
        _IdealNetEnable->setChecked(true);
    }
}

//-----
// Function: MetroSdcPortMapDialog::SameEditedFields()
// Changed: 11.12.2026 — Also compare the Clock tab name. Table rows no longer carry their own clock name.
// Date: 10.12.2026
// True when Enable and the edited fields still match the stored facade.
//-----
bool MetroSdcPortMapDialog::SameEditedFields(
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> const& built) const
{
    if (_Current.isNull() || built.isNull())
    {
        return false;
    }

    if (Local::ClockNameOf(_Current) != Local::ClockNameOf(built))
    {
        return false;
    }

    return Local::SameClkIn(_Current->GetClkInInfo(), built->GetClkInInfo())
        && Local::SameCmuDiv(_Current->GetCmuDivInfo(), built->GetCmuDivInfo())
        && Local::SameCmuDivSrc(_Current->GetCmuDivSrcInfo(), built->GetCmuDivSrcInfo())
        && Local::SameCmuOut(_Current->GetCmuOutInfo(), built->GetCmuOutInfo())
        && Local::SameCmuOutSrc(_Current->GetCmuOutSrcInfo(), built->GetCmuOutSrcInfo())
        && Local::SameRstSync(_Current->GetRstSyncFfObj(), built->GetRstSyncFfObj())
        && Local::SameIdealNet(_Current->GetIdealNetObj(), built->GetIdealNetObj());
}

//-----
// Function: MetroSdcPortMapDialog::Exec()
// Changed: 10.12.2026 — Return the stored facade when the edited fields are unchanged.
// Changed: 10.12.2026 — Return the property Facade built from enabled tabs.
// Date: 10.12.2026
// Modal Metro host. OK has already logged the enabled fields before this returns.
//-----
QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> MetroSdcPortMapDialog::Exec(
    QWidget* owner,
    AL_IPXACTModels::ComponentInstance* componentInstance,
    QString const& logicalPort,
    QString const& physicalPort,
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> const& current)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("OK");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;
    settings.ContentSideMarginPx = 16;

    auto* dialog = new MetroSdcPortMapDialog(
        nullptr, settings, componentInstance, logicalPort, physicalPort, current);
    auto* window = new MetroWidgetDialog(owner);
    window->SetShrinkToHintOnCenter(false);
    window->SetDialog(dialog);
    window->CenterOnOwner();
    QObject::connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    window->exec();

    // Changed: 10.12.2026 — Unchanged fields return the stored facade. Cancel stays null.
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> property;
    if (dialog->Accepted())
    {
        QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> const built = dialog->BuildFacade();
        if (dialog->SameEditedFields(built))
        {
            property = dialog->_Current;
        }
        else
        {
            property = built;
        }
    }
    window->deleteLater();
    return property;
}

//-----
// Function: MetroSdcPortMapDialog::BuildFacade()
// Changed: 11.12.2026 — One ClockPin from the Clock tab is passed to every enabled row.
// Date: 10.12.2026
// Creates one row per enabled tab. Disabled tabs stay null shared pointers.
//-----
QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> MetroSdcPortMapDialog::BuildFacade() const
{
    QString objectType;
    if (!_Current.isNull() && !_Current->GetClockPin().isNull())
    {
        objectType = _Current->GetClockPin()->GetObjectType();
    }

    if (_ClkInEnable->isChecked())
    {
        objectType = _ClkInObjectType->currentText();
    }
    else if (_CmuDivSrcEnable->isChecked())
    {
        objectType = _CmuDivSrcObjectType->currentText();
    }
    else if (_CmuOutSrcEnable->isChecked())
    {
        objectType = _CmuOutSrcObjectType->currentText();
    }

    QString pinId;
    if (!_Current.isNull() && !_Current->GetClockPin().isNull())
    {
        pinId = _Current->GetClockPin()->GetId();
    }

    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::ClockPin> const clockPin =
        AL_Sim::Factory::CreateSdcPropertyClockPin(pinId, _ClockName->text().trimmed(), objectType, QString());

    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::ClkInInfo> clkInInfo;
    if (_ClkInEnable->isChecked())
    {
        clkInInfo = AL_Sim::Factory::CreateSdcPropertyClkInInfo(
            clockPin,
            Local::MegaHertz(_ClkInFreq->text()),
            _InstanceName,
            QString(),
            _LogicalPort,
            _PhysicalPort);
    }

    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuDivInfo> cmuDivInfo;
    if (_CmuDivEnable->isChecked())
    {
        cmuDivInfo = AL_Sim::Factory::CreateSdcPropertyCmuDivInfo(
            clockPin,
            Local::WholeNumber(_CmuDivSourceIdx->text()),
            Local::WholeNumber(_CmuDivDivide->text()),
            _InstanceName,
            QString(),
            _LogicalPort,
            _PhysicalPort);
    }

    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuDivSrcInfo> cmuDivSrcInfo;
    if (_CmuDivSrcEnable->isChecked())
    {
        cmuDivSrcInfo = AL_Sim::Factory::CreateSdcPropertyCmuDivSrcInfo(
            clockPin,
            _InstanceName,
            QString(),
            _LogicalPort,
            _PhysicalPort);
    }

    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuOutInfo> cmuOutInfo;
    if (_CmuOutEnable->isChecked())
    {
        cmuOutInfo = AL_Sim::Factory::CreateSdcPropertyCmuOutInfo(
            clockPin,
            Local::WholeNumber(_CmuOutSourceIdx->text()),
            _InstanceName,
            QString(),
            _LogicalPort,
            _PhysicalPort);
    }

    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::CmuOutSrcInfo> cmuOutSrcInfo;
    if (_CmuOutSrcEnable->isChecked())
    {
        cmuOutSrcInfo = AL_Sim::Factory::CreateSdcPropertyCmuOutSrcInfo(
            clockPin,
            _InstanceName,
            QString(),
            _LogicalPort,
            _PhysicalPort);
    }

    // Changed: 12.12.2026 — Enabled reset tabs become marked pins. The path is filled when the design stores them.
    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::RstSyncFfObj> rstSyncFfObj;
    if (_RstSyncEnable->isChecked())
    {
        rstSyncFfObj = AL_Sim::Factory::CreateSdcPropertyRstSyncFfObj(
            QString(),
            _InstanceName,
            QString(),
            _LogicalPort,
            _PhysicalPort);
    }

    QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::IdealNetObj> idealNetObj;
    if (_IdealNetEnable->isChecked())
    {
        idealNetObj = AL_Sim::Factory::CreateSdcPropertyIdealNetObj(
            _IdealNetObjectType->currentText(),
            QString(),
            _InstanceName,
            QString(),
            _LogicalPort,
            _PhysicalPort);
    }

    return AL_Sim::Factory::CreateSdcPropertyFacade(
        clockPin,
        clkInInfo,
        cmuDivInfo,
        cmuDivSrcInfo,
        cmuOutInfo,
        cmuOutSrcInfo,
        rstSyncFfObj,
        idealNetObj);
}

//-----
// Function: MetroSdcPortMapDialog::AddEnabledTab()
// Date: 10.12.2026
// The field host starts disabled. Checking Enable enables that host only.
//-----
QFormLayout* MetroSdcPortMapDialog::AddEnabledTab(QTabWidget* tabs, QString const& title, QCheckBox*& enableBox)
{
    auto* page = new QWidget(tabs);
    auto* pageLayout = new QVBoxLayout(page);
    pageLayout->setContentsMargins(0, 8, 0, 0);

    enableBox = new QCheckBox(QStringLiteral("Enable"), page);
    enableBox->setChecked(false);

    auto* fields = new QWidget(page);
    auto* form = new QFormLayout(fields);
    fields->setEnabled(false);
    connect(enableBox, &QCheckBox::toggled, fields, &QWidget::setEnabled);

    pageLayout->addWidget(enableBox);
    pageLayout->addWidget(fields);
    pageLayout->addStretch(1);
    tabs->addTab(page, title);
    return form;
}

//-----
// Function: MetroSdcPortMapDialog::SetupForm()
// Changed: 11.12.2026 — Clock tab has Clock_name and no Enable. The five table tabs drop Clock_name.
// Date: 10.12.2026
// Identity is read-only. Object_instance_hier is not a field on any tab.
//-----
void MetroSdcPortMapDialog::SetupForm()
{
    QWidget* host = ContentHost();
    auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
    if (!rootLayout)
    {
        rootLayout = new QVBoxLayout(host);
    }
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(10);

    auto* identity = new QFormLayout();
    identity->addRow(QStringLiteral("Instance:"), Local::ReadOnlyLine(_InstanceName, host));
    identity->addRow(QStringLiteral("Logical port:"), Local::ReadOnlyLine(_LogicalPort, host));
    identity->addRow(QStringLiteral("Physical port:"), Local::ReadOnlyLine(_PhysicalPort, host));
    rootLayout->addLayout(identity);

    auto* tabs = new QTabWidget(host);
    tabs->setMinimumWidth(420);

    auto* clockPage = new QWidget(tabs);
    auto* clockForm = new QFormLayout(clockPage);
    _ClockName = new QLineEdit(clockPage);
    clockForm->addRow(QStringLiteral("Clock_name:"), _ClockName);
    tabs->addTab(clockPage, QStringLiteral("Clock"));

    QFormLayout* clkInForm = AddEnabledTab(tabs, QStringLiteral("CLK_IN_INFO"), _ClkInEnable);
    _ClkInObjectType = Local::ObjectTypeCombo(host);
    _ClkInFreq = new QLineEdit(host);
    clkInForm->addRow(QStringLiteral("Object_Type:"), _ClkInObjectType);
    clkInForm->addRow(QStringLiteral("Freq(MHz):"), _ClkInFreq);

    QFormLayout* cmuDivForm = AddEnabledTab(tabs, QStringLiteral("CMU_DIV_INFO"), _CmuDivEnable);
    _CmuDivSourceIdx = new QLineEdit(host);
    _CmuDivDivide = new QLineEdit(host);
    cmuDivForm->addRow(QStringLiteral("Source_Idx:"), _CmuDivSourceIdx);
    cmuDivForm->addRow(QStringLiteral("Divide:"), _CmuDivDivide);

    QFormLayout* cmuDivSrcForm = AddEnabledTab(tabs, QStringLiteral("CMU_DIV_SRC_INFO"), _CmuDivSrcEnable);
    _CmuDivSrcObjectType = Local::ObjectTypeCombo(host);
    cmuDivSrcForm->addRow(QStringLiteral("Object_Type:"), _CmuDivSrcObjectType);

    QFormLayout* cmuOutForm = AddEnabledTab(tabs, QStringLiteral("CMU_OUT_INFO"), _CmuOutEnable);
    _CmuOutSourceIdx = new QLineEdit(host);
    cmuOutForm->addRow(QStringLiteral("Source_Idx:"), _CmuOutSourceIdx);

    QFormLayout* cmuOutSrcForm = AddEnabledTab(tabs, QStringLiteral("CMU_OUT_SRC_INFO"), _CmuOutSrcEnable);
    _CmuOutSrcObjectType = Local::ObjectTypeCombo(host);
    cmuOutSrcForm->addRow(QStringLiteral("Object_Type:"), _CmuOutSrcObjectType);

    // Changed: 12.12.2026 — Reset-sync has Enable only. Ideal-network also chooses the object type.
    AddEnabledTab(tabs, QStringLiteral("RST_SYNC_FF_OBJ"), _RstSyncEnable);

    QFormLayout* idealNetForm = AddEnabledTab(tabs, QStringLiteral("IDEAL_NET_OBJ"), _IdealNetEnable);
    _IdealNetObjectType = Local::ObjectTypeCombo(host);
    idealNetForm->addRow(QStringLiteral("Object_Type:"), _IdealNetObjectType);

    rootLayout->addWidget(tabs);

    auto* buttonRow = new QWidget(host);
    auto* buttonLayout = new QHBoxLayout(buttonRow);
    buttonLayout->setContentsMargins(0, 16, 0, 16);
    buttonLayout->setSpacing(8);
    buttonLayout->addStretch(1);

    auto* okButton = CreateDialogButton(_Settings.AffirmativeButtonText, false);
    buttonLayout->addWidget(okButton);
    connect(okButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });

    auto* cancelButton = CreateDialogButton(_Settings.NegativeButtonText, false);
    buttonLayout->addWidget(cancelButton);
    connect(cancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

    rootLayout->addWidget(buttonRow);
}

//-----
// Function: MetroSdcPortMapDialog::OnAffirmative()
// Changed: 11.12.2026 — Log the Clock tab name once. Enabled table lines no longer repeat the clock name.
// Date: 10.12.2026
// Logs the port identity, then one line for each tab whose Enable is checked.
//-----
void MetroSdcPortMapDialog::OnAffirmative()
{
    ALOGD(QStringLiteral("instance=%1 logical=%2 physical=%3 clockName=%4")
        .arg(_InstanceName, _LogicalPort, _PhysicalPort, _ClockName->text()));

    if (_ClkInEnable->isChecked())
    {
        ALOGD(QStringLiteral("CLK_IN_INFO objectType=%1 freqMHz=%2")
            .arg(_ClkInObjectType->currentText(), _ClkInFreq->text()));
    }
    if (_CmuDivEnable->isChecked())
    {
        ALOGD(QStringLiteral("CMU_DIV_INFO sourceIdx=%1 divide=%2")
            .arg(_CmuDivSourceIdx->text(), _CmuDivDivide->text()));
    }
    if (_CmuDivSrcEnable->isChecked())
    {
        ALOGD(QStringLiteral("CMU_DIV_SRC_INFO objectType=%1")
            .arg(_CmuDivSrcObjectType->currentText()));
    }
    if (_CmuOutEnable->isChecked())
    {
        ALOGD(QStringLiteral("CMU_OUT_INFO sourceIdx=%1")
            .arg(_CmuOutSourceIdx->text()));
    }
    if (_CmuOutSrcEnable->isChecked())
    {
        ALOGD(QStringLiteral("CMU_OUT_SRC_INFO objectType=%1")
            .arg(_CmuOutSrcObjectType->currentText()));
    }
    if (_RstSyncEnable->isChecked())
    {
        ALOGD(QStringLiteral("RST_SYNC_FF_OBJ enabled"));
    }
    if (_IdealNetEnable->isChecked())
    {
        ALOGD(QStringLiteral("IDEAL_NET_OBJ objectType=%1")
            .arg(_IdealNetObjectType->currentText()));
    }

    _Accepted = true;
    emit signalFinished();
}

//-----
// Function: MetroSdcPortMapDialog::OnCancel()
// Date: 10.12.2026
// Closes the card without logging the tab fields.
//-----
void MetroSdcPortMapDialog::OnCancel()
{
    _Accepted = false;
    emit signalFinished();
}

}
