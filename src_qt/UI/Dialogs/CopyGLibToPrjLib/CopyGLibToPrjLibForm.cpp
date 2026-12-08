#include <UI/BuildOptions.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>

#include "CopyGLibToPrjLibForm.h"

namespace AL_UI2
{

namespace
{
    MetroLineEdit* CreateMetroField(QWidget* parent, QString const& watermark)
    {
        auto* field = new MetroLineEdit(parent);
        field->SetWatermark(watermark);
        field->SetFloatingWatermark(true);
        field->setMinimumHeight(40);
        field->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        // Wide enough that Vendor/Library/Name stay readable in two columns. Added: 01.09.2026
        field->setMinimumWidth(360);
        return field;
    }

    void FillProjectLibrarySuggestions(MetroLineEdit* vendorField,
        MetroLineEdit* libraryField,
        MetroLineEdit* nameField,
        VLNV::IPXactType destType)
    {
        QStringList vendorCandidates;
        QStringList libraryCandidates;
        QStringList nameCandidates;
        AL_KactusAPI::LibraryInterface* handler = AL_AwmApi::ProjectLibraryHandler::getInstance();
        if (handler != nullptr)
        {
            for (VLNV const& vlnv : handler->getAllVLNVs())
            {
                if (vlnv.getType() != destType)
                {
                    continue;
                }
                vendorCandidates.append(vlnv.getVendor());
                libraryCandidates.append(vlnv.getLibrary());
                nameCandidates.append(vlnv.getName());
            }
            vendorCandidates.removeDuplicates();
            libraryCandidates.removeDuplicates();
            nameCandidates.removeDuplicates();
            vendorCandidates.sort(Qt::CaseInsensitive);
            libraryCandidates.sort(Qt::CaseInsensitive);
            nameCandidates.sort(Qt::CaseInsensitive);
        }

        vendorField->EnableAutocomplete(true);
        libraryField->EnableAutocomplete(true);
        nameField->EnableAutocomplete(true);
        vendorField->SetSuggestionDatabase(vendorCandidates);
        libraryField->SetSuggestionDatabase(libraryCandidates);
        nameField->SetSuggestionDatabase(nameCandidates);
    }

    QLabel* CreateColumnHeader(QWidget* parent, QString const& text)
    {
        auto* header = new QLabel(text, parent);
        QFont font = header->font();
        font.setBold(true);
        header->setFont(font);
        return header;
    }
}

//-----
// Function: CopyGLibToPrjLibForm::CopyGLibToPrjLibForm()
// Date: 01.09.2026
// Null field pointers until AddColumnsTo().
//-----
CopyGLibToPrjLibForm::CopyGLibToPrjLibForm()
    : _SrcVendor(nullptr)
    , _SrcLibrary(nullptr)
    , _SrcName(nullptr)
    , _SrcVersion(nullptr)
    , _DestVendor(nullptr)
    , _DestLibrary(nullptr)
    , _DestName(nullptr)
    , _DestVersion(nullptr)
    , _CopyInternalBusesCheck(nullptr)
    , _ErrorLabel(nullptr)
{
}

//-----
// Function: CopyGLibToPrjLibForm::AddColumnsTo()
// Date: 01.09.2026
// Two-column Global (read-only) / Project (editable) MetroLineEdit form.
// Changed: 01.09.2026 — Reserve inline-error height; pin editor height so Copy
// does not clip field text.
// Changed: 11.09.2026 — Optional "Also copy buses..." checkbox above error label.
//-----
void CopyGLibToPrjLibForm::AddColumnsTo(QVBoxLayout* rootLayout,
    QWidget* host,
    VLNV const& srcVlnv,
    VLNV::IPXactType destType,
    bool showCopyInternalBuses)
{
    _SrcVendor = CreateMetroField(host, QObject::tr("Vendor"));
    _SrcLibrary = CreateMetroField(host, QObject::tr("Library"));
    _SrcName = CreateMetroField(host, QObject::tr("Name"));
    _SrcVersion = CreateMetroField(host, QObject::tr("Version"));
    _DestVendor = CreateMetroField(host, QObject::tr("Vendor"));
    _DestLibrary = CreateMetroField(host, QObject::tr("Library"));
    _DestName = CreateMetroField(host, QObject::tr("Name"));
    _DestVersion = CreateMetroField(host, QObject::tr("Version"));

    // Changed: 01.09.2026 — Use MetroLineEdit::SetReadOnly so QSS :read-only
    // (MUTED_FG on TAB_BG) and clear/autocomplete hide apply together.
    _SrcVendor->SetReadOnly(true);
    _SrcLibrary->SetReadOnly(true);
    _SrcName->SetReadOnly(true);
    _SrcVersion->SetReadOnly(true);
    // Changed: 11.09.2026 — Global column: mouse ok, Tab chain only Project Library fields.
    _SrcVendor->setFocusPolicy(Qt::ClickFocus);
    _SrcLibrary->setFocusPolicy(Qt::ClickFocus);
    _SrcName->setFocusPolicy(Qt::ClickFocus);
    _SrcVersion->setFocusPolicy(Qt::ClickFocus);
    _SrcVendor->LineEdit()->setFocusPolicy(Qt::ClickFocus);
    _SrcLibrary->LineEdit()->setFocusPolicy(Qt::ClickFocus);
    _SrcName->LineEdit()->setFocusPolicy(Qt::ClickFocus);
    _SrcVersion->LineEdit()->setFocusPolicy(Qt::ClickFocus);

    FillProjectLibrarySuggestions(_DestVendor, _DestLibrary, _DestName, destType);

    _SrcVendor->LineEdit()->setText(srcVlnv.getVendor());
    _SrcLibrary->LineEdit()->setText(srcVlnv.getLibrary());
    _SrcName->LineEdit()->setText(srcVlnv.getName());
    _SrcVersion->LineEdit()->setText(srcVlnv.getVersion());
    _DestVendor->LineEdit()->setText(srcVlnv.getVendor());
    _DestLibrary->LineEdit()->setText(srcVlnv.getLibrary());
    _DestName->LineEdit()->setText(srcVlnv.getName());
    _DestVersion->LineEdit()->setText(srcVlnv.getVersion());

    auto* columns = new QHBoxLayout;
    columns->setSpacing(32);

    auto* srcColumn = new QVBoxLayout;
    srcColumn->setSpacing(14);
    srcColumn->addWidget(CreateColumnHeader(host, QObject::tr("Global Library")));
    srcColumn->addWidget(_SrcVendor);
    srcColumn->addWidget(_SrcLibrary);
    srcColumn->addWidget(_SrcName);
    srcColumn->addWidget(_SrcVersion);

    auto* destColumn = new QVBoxLayout;
    destColumn->setSpacing(14);
    destColumn->addWidget(CreateColumnHeader(host, QObject::tr("Project Library")));
    destColumn->addWidget(_DestVendor);
    destColumn->addWidget(_DestLibrary);
    destColumn->addWidget(_DestName);
    destColumn->addWidget(_DestVersion);

    columns->addLayout(srcColumn, 1);
    columns->addLayout(destColumn, 1);
    rootLayout->addLayout(columns);

    // Changed: 11.09.2026 — Component: visible, default checked; Bus: hidden, out of Tab.
    // Changed: 14.09.2026 — Checkbox text notes extended parent buses are included.
    _CopyInternalBusesCheck = new QCheckBox(
        QObject::tr("Also copy buses used by this component (including extended parents)"), host);
    _CopyInternalBusesCheck->setChecked(true);
    _CopyInternalBusesCheck->setVisible(showCopyInternalBuses);
    if (!showCopyInternalBuses)
    {
        _CopyInternalBusesCheck->setFocusPolicy(Qt::NoFocus);
    }
    rootLayout->addWidget(_CopyInternalBusesCheck);

    _ErrorLabel = new QLabel(host);
    _ErrorLabel->setStyleSheet(QStringLiteral("color: #E81123;"));
    _ErrorLabel->setWordWrap(true);
    _ErrorLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    // Keep one-line error height reserved so showing text does not shrink editors. Added: 01.09.2026
    _ErrorLabel->setMinimumHeight(24);
    _ErrorLabel->setText(QString());
    rootLayout->addWidget(_ErrorLabel);
}

//-----
// Function: CopyGLibToPrjLibForm::ApplyWideDialogLayout()
// Date: 01.09.2026
// Changed: 01.09.2026 — Pad the title+content column; side stretches collapse
// when the card is sized to the two-column minimum.
// Single-line title and a wide rectangle so two-column editors are not cramped.
//-----
void CopyGLibToPrjLibForm::ApplyWideDialogLayout(QLabel* titleLabel, QWidget* contentHost)
{
    if (titleLabel != nullptr)
    {
        titleLabel->setWordWrap(false);
    }
    if (contentHost == nullptr)
    {
        return;
    }

    // Two 360px editors + column gap. Added: 01.09.2026
    contentHost->setMinimumWidth(800);

    auto* hostLayout = qobject_cast<QVBoxLayout*>(contentHost->layout());
    if (hostLayout != nullptr)
    {
        hostLayout->setContentsMargins(0, 8, 0, 8);
        hostLayout->setSpacing(16);
    }

    // MetroBaseDialog 25%/50%/25% stretches collapse at this width; pad the
    // center column so title, fields, and buttons are not flush to the frame.
    if (QWidget* center = contentHost->parentWidget())
    {
        if (auto* centerLayout = qobject_cast<QVBoxLayout*>(center->layout()))
        {
            centerLayout->setContentsMargins(28, 12, 28, 20);
            centerLayout->setSpacing(16);
        }
    }
}

//-----
// Function: CopyGLibToPrjLibForm::ReadDestVlnv()
// Date: 01.09.2026
// Build dest VLNV from trimmed Project Library fields.
//-----
VLNV CopyGLibToPrjLibForm::ReadDestVlnv(VLNV::IPXactType type) const
{
    return VLNV(type,
        TrimString(_DestVendor->LineEdit()->text()),
        TrimString(_DestLibrary->LineEdit()->text()),
        TrimString(_DestName->LineEdit()->text()),
        TrimString(_DestVersion->LineEdit()->text()));
}

//-----
// Function: CopyGLibToPrjLibForm::DestExistsInProjectLibrary()
// Date: 01.09.2026
// Dest uniqueness via ProjectLibraryHandler getAllVLNVs().
//-----
bool CopyGLibToPrjLibForm::DestExistsInProjectLibrary(VLNV const& destVlnv) const
{
    AL_KactusAPI::LibraryInterface* handler = AL_AwmApi::ProjectLibraryHandler::getInstance();
    if (handler == nullptr)
    {
        return false;
    }
    return handler->getAllVLNVs().contains(destVlnv);
}

QString CopyGLibToPrjLibForm::TrimString(QString const& text)
{
    return text.trimmed();
}

} // namespace AL_UI2
