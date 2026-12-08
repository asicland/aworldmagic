#include <UI/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <AL_Comm/Validation/Design/Create.h>

#include "MetroNewDesignDialog.h"

namespace AL_UI2
{

namespace
{
	using AL_Comm::Validation::Design::Create;
	using AL_Comm::Validation::Design::CreateError;
	using AL_Comm::Validation::Design::CreateInput;

	MetroLineEdit* CreateMetroField(QWidget* parent, QString const& watermark, bool floatingWatermark = true)
	{
		auto* field = new MetroLineEdit(parent);
		field->SetWatermark(watermark);
		field->SetFloatingWatermark(floatingWatermark);
		field->setMinimumHeight(32);
		return field;
	}
}

//-----
// Function: MetroNewDesignDialog::MetroNewDesignDialog()
// Date: 17.09.2026
// Metro card with Vendor/Library/Name/Version for Project Design New Design.
//-----
MetroNewDesignDialog::MetroNewDesignDialog(QWidget* parent,
	MetroDialogSettings const& settings,
	VLNV const& seedVlnv)
	: MetroBaseDialog(parent, settings)
	, _SeedVlnv(seedVlnv)
	, _VendorField(nullptr)
	, _LibraryField(nullptr)
	, _NameField(nullptr)
	, _VersionField(nullptr)
	, _VlnvPreviewLabel(nullptr)
	, _ErrorLabel(nullptr)
	, _CreateButton(nullptr)
	, _CancelButton(nullptr)
{
	SetTitle(tr("New Design"));
	SetupForm();
	setMinimumWidth(640);
}

//-----
// Function: MetroNewDesignDialog::Exec()
// Date: 17.09.2026
// MetroWidgetDialog QDialog, no DIM (same as MetroNewIPDialog).
//-----
void MetroNewDesignDialog::Exec(QWidget* owner, VLNV const& seedVlnv)
{
	MetroDialogSettings settings;
	settings.AffirmativeButtonText = QStringLiteral("Create");
	settings.NegativeButtonText = QStringLiteral("Cancel");
	settings.ColorScheme = EMetroDialogColorScheme::Theme;
	settings.AnimateShow = false;
	settings.AnimateHide = false;

	auto* dialog = new MetroNewDesignDialog(nullptr, settings, seedVlnv);
	MetroWidgetDialog::ExecCard(owner, dialog);
}

void MetroNewDesignDialog::showEvent(QShowEvent* event)
{
	MetroBaseDialog::showEvent(event);
	// Changed: 17.09.2026 — Focus first empty field after tree-level seed.
	if (!_VendorField || !_LibraryField || !_NameField || !_VersionField)
	{
		return;
	}
	if (TrimString(_VendorField->LineEdit()->text()).isEmpty())
	{
		_VendorField->LineEdit()->setFocus();
		return;
	}
	if (TrimString(_LibraryField->LineEdit()->text()).isEmpty())
	{
		_LibraryField->LineEdit()->setFocus();
		return;
	}
	if (TrimString(_NameField->LineEdit()->text()).isEmpty())
	{
		_NameField->LineEdit()->setFocus();
		return;
	}
	_VersionField->LineEdit()->setFocus();
	_VersionField->LineEdit()->selectAll();
}

void MetroNewDesignDialog::SetupForm()
{
	QWidget* host = ContentHost();
	auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
	if (!rootLayout)
	{
		rootLayout = new QVBoxLayout(host);
		rootLayout->setContentsMargins(0, 0, 0, 0);
		rootLayout->setSpacing(10);
	}

	auto* subtitle = new QLabel(
		tr("Create a new Design (Component + Design + DesignCfg) under Project Design."),
		host);
	subtitle->setWordWrap(true);
	rootLayout->addWidget(subtitle);

	SetupMetroFields();
	ApplySeedVlnv();

	rootLayout->addWidget(_VendorField);
	rootLayout->addWidget(_LibraryField);
	rootLayout->addWidget(_NameField);
	rootLayout->addWidget(_VersionField);

	_VlnvPreviewLabel = new QLabel(host);
	_VlnvPreviewLabel->setWordWrap(true);
	rootLayout->addWidget(_VlnvPreviewLabel);

	_ErrorLabel = new QLabel(host);
	_ErrorLabel->setStyleSheet(QStringLiteral("color: #E81123;"));
	_ErrorLabel->setWordWrap(true);
	_ErrorLabel->setMinimumHeight(36);
	_ErrorLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
	_ErrorLabel->clear();
	rootLayout->addWidget(_ErrorLabel);

	auto* buttonRow = new QHBoxLayout;
	buttonRow->setContentsMargins(0, 12, 0, 16);
	buttonRow->setSpacing(8);
	buttonRow->addStretch(1);
	_CreateButton = CreateDialogButton(
		_Settings.AffirmativeButtonText.isEmpty() ? tr("Create") : _Settings.AffirmativeButtonText,
		false);
	_CancelButton = CreateDialogButton(
		_Settings.NegativeButtonText.isEmpty() ? tr("Cancel") : _Settings.NegativeButtonText,
		false);
	buttonRow->addWidget(_CreateButton);
	buttonRow->addWidget(_CancelButton);
	rootLayout->addLayout(buttonRow);

	connect(_VendorField->LineEdit(), &QLineEdit::textChanged, this, &MetroNewDesignDialog::slotUpdateVlnvPreview);
	connect(_LibraryField->LineEdit(), &QLineEdit::textChanged, this, &MetroNewDesignDialog::slotUpdateVlnvPreview);
	connect(_NameField->LineEdit(), &QLineEdit::textChanged, this, &MetroNewDesignDialog::slotUpdateVlnvPreview);
	connect(_VersionField->LineEdit(), &QLineEdit::textChanged, this, &MetroNewDesignDialog::slotUpdateVlnvPreview);
	connect(_CreateButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });
	connect(_CancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

	ApplyTabOrder();
	slotUpdateVlnvPreview();
}

void MetroNewDesignDialog::SetupMetroFields()
{
	QWidget* host = ContentHost();
	_VendorField = CreateMetroField(host, tr("Vendor"));
	_LibraryField = CreateMetroField(host, tr("Library"));
	_NameField = CreateMetroField(host, tr("Name"));
	_VersionField = CreateMetroField(host, tr("Version"));
	// Changed: 17.09.2026 — Do not default Version here; ApplySeedVlnv sets it only
	// for name-level seed or blank dialog (vendor/library clicks leave Version empty).

	// Changed: 22.10.2026 — Autocomplete also offers subplat0 and subplat1.
	QStringList libraryCandidates;
	libraryCandidates << QStringLiteral("system")
		<< QStringLiteral("chip")
		<< QStringLiteral("platform")
		<< QStringLiteral("subplat0")
		<< QStringLiteral("subplat1");

	QStringList vendorCandidates;
	QStringList nameCandidates;
	// Changed: 17.09.2026 — Collect Vendor/Name from all Project Design VLNVs (not
	// COMPONENT-only) so autocomplete matches tree vendors like asicland.
	AL_KactusAPI::ProjectDesignHandler* handler = AL_KactusAPI::ProjectDesignHandler::getInstance();
	if (handler != nullptr)
	{
		for (VLNV const& vlnv : handler->getAllVLNVs())
		{
			if (!vlnv.getVendor().trimmed().isEmpty())
			{
				vendorCandidates.append(vlnv.getVendor().trimmed());
			}
			if (vlnv.getType() == VLNV::COMPONENT && !vlnv.getName().trimmed().isEmpty())
			{
				nameCandidates.append(vlnv.getName().trimmed());
			}
		}
	}

	// Changed: 17.09.2026 — Always merge seed Vendor/Name into suggestion DB (name-level
	// tree click has empty version so seed may not appear in getAllVLNVs leaf list alone).
	if (!_SeedVlnv.getVendor().trimmed().isEmpty())
	{
		vendorCandidates.append(_SeedVlnv.getVendor().trimmed());
	}
	if (!_SeedVlnv.getName().trimmed().isEmpty())
	{
		nameCandidates.append(_SeedVlnv.getName().trimmed());
	}

	vendorCandidates.removeDuplicates();
	nameCandidates.removeDuplicates();
	vendorCandidates.sort(Qt::CaseInsensitive);
	nameCandidates.sort(Qt::CaseInsensitive);

	_VendorField->EnableAutocomplete(true);
	_LibraryField->EnableAutocomplete(true);
	_NameField->EnableAutocomplete(true);
	_VendorField->SetSuggestionDatabase(vendorCandidates);
	_LibraryField->SetSuggestionDatabase(libraryCandidates);
	_NameField->SetSuggestionDatabase(nameCandidates);
}

//-----
// Function: MetroNewDesignDialog::ApplySeedVlnv()
// Date: 17.09.2026
// Changed: 17.09.2026 — Do not require VLNV::isValid() (name-level tree nodes have
// empty version). Prefill any non-empty Vendor/Library/Name from the seed.
// Changed: 17.09.2026 — Prefill only by tree depth: vendor → Vendor only;
// library → Vendor+Library; name → +Name and Version default 1.0; version leaf → all.
// Changed: 17.09.2026 — Blank seed (main menu / design create): leave all fields empty.
//-----
void MetroNewDesignDialog::ApplySeedVlnv()
{
	QString const vendor = TrimString(_SeedVlnv.getVendor());
	QString const libraryName = TrimString(_SeedVlnv.getLibrary()).toLower();
	QString const name = TrimString(_SeedVlnv.getName());
	QString const seedVersion = TrimString(_SeedVlnv.getVersion());

	if (vendor.isEmpty() && libraryName.isEmpty() && name.isEmpty() && seedVersion.isEmpty())
	{
		// Changed: 17.09.2026 — Main menu / blank seed: leave all VLNV fields empty
		// (no default Version 1.0).
		_VendorField->LineEdit()->clear();
		_LibraryField->LineEdit()->clear();
		_NameField->LineEdit()->clear();
		_VersionField->LineEdit()->clear();
		return;
	}

	if (!vendor.isEmpty())
	{
		_VendorField->LineEdit()->setText(vendor);
	}

	// Vendor-level tree click: leave Library / Name / Version empty.
	if (libraryName.isEmpty())
	{
		_LibraryField->LineEdit()->clear();
		_NameField->LineEdit()->clear();
		_VersionField->LineEdit()->clear();
		return;
	}

	if (Create::IsAllowedLibrary(libraryName))
	{
		_LibraryField->LineEdit()->setText(libraryName);
	}

	// Library-level tree click: leave Name / Version empty.
	if (name.isEmpty())
	{
		_NameField->LineEdit()->clear();
		_VersionField->LineEdit()->clear();
		return;
	}

	_NameField->LineEdit()->setText(name);

	if (!seedVersion.isEmpty())
	{
		_VersionField->LineEdit()->setText(seedVersion);
	}
	else
	{
		// Name-level click: suggest a new version; user can edit.
		_VersionField->LineEdit()->setText(QStringLiteral("1.0"));
	}
}

void MetroNewDesignDialog::ApplyTabOrder()
{
	QWidget::setTabOrder(_VendorField->LineEdit(), _LibraryField->LineEdit());
	QWidget::setTabOrder(_LibraryField->LineEdit(), _NameField->LineEdit());
	QWidget::setTabOrder(_NameField->LineEdit(), _VersionField->LineEdit());
	QWidget::setTabOrder(_VersionField->LineEdit(), _CreateButton);
	QWidget::setTabOrder(_CreateButton, _CancelButton);
}

QString MetroNewDesignDialog::TrimString(QString const& text)
{
	return text.trimmed();
}

QString MetroNewDesignDialog::PartOrDash(QString const& text)
{
	QString const trimmed = text.trimmed();
	return trimmed.isEmpty() ? QStringLiteral("—") : trimmed;
}

void MetroNewDesignDialog::SetErrorMessage(QString const& message)
{
	_ErrorLabel->setText(message);
}

void MetroNewDesignDialog::ClearErrorMessage()
{
	SetErrorMessage(QString());
}

//-----
// Function: MetroNewDesignDialog::FocusForCreateError()
// Date: 17.09.2026
// Focus Vendor/Library/Name/Version for the matching CreateError.
//-----
void MetroNewDesignDialog::FocusForCreateError(CreateError error)
{
	switch (error)
	{
	case CreateError::VendorEmpty:
	case CreateError::VendorIllegalChars:
		_VendorField->LineEdit()->setFocus();
		break;
	case CreateError::LibraryEmpty:
	case CreateError::LibraryNotAllowed:
		_LibraryField->LineEdit()->setFocus();
		break;
	case CreateError::NameEmpty:
	case CreateError::NameIllegalChars:
		_NameField->LineEdit()->setFocus();
		break;
	case CreateError::VersionEmpty:
	case CreateError::VersionIllegalChars:
	case CreateError::ComponentOccupied:
		_VersionField->LineEdit()->setFocus();
		_VersionField->LineEdit()->selectAll();
		break;
	case CreateError::ProjectNotOpen:
	case CreateError::None:
	default:
		break;
	}
}

//-----
// Function: MetroNewDesignDialog::slotUpdateVlnvPreview()
// Date: 17.09.2026
// Show vendor:library:name:version preview under the form.
//-----
void MetroNewDesignDialog::slotUpdateVlnvPreview()
{
	_VlnvPreviewLabel->setText(
		tr("VLNV: %1:%2:%3:%4")
			.arg(PartOrDash(_VendorField->LineEdit()->text()),
				PartOrDash(_LibraryField->LineEdit()->text()),
				PartOrDash(_NameField->LineEdit()->text()),
				PartOrDash(_VersionField->LineEdit()->text())));
}

//-----
// Function: MetroNewDesignDialog::OnAffirmative()
// Date: 17.09.2026
// Changed: 17.09.2026 — Field checks via AL_Comm::Validation::Design::Create.
// Validate VLNV, emit signalProjectNewDesignRun, then close.
//-----
void MetroNewDesignDialog::OnAffirmative()
{
	if (_VendorField)
	{
		_VendorField->CloseSuggestionPopup();
	}
	if (_LibraryField)
	{
		_LibraryField->CloseSuggestionPopup();
	}
	if (_NameField)
	{
		_NameField->CloseSuggestionPopup();
	}
	if (_VersionField)
	{
		_VersionField->CloseSuggestionPopup();
	}

	ClearErrorMessage();

	CreateInput input;
	input.Vendor = TrimString(_VendorField->LineEdit()->text());
	input.Library = TrimString(_LibraryField->LineEdit()->text());
	input.Name = TrimString(_NameField->LineEdit()->text());
	input.Version = TrimString(_VersionField->LineEdit()->text());
	input.CheckOccupied = true;
	input.CheckProjectOpen = true;

	CreateError const error = Create::Validate(input);
	if (error != CreateError::None)
	{
		SetErrorMessage(Create::Message(error));
		FocusForCreateError(error);
		return;
	}

	VLNV const vlnv = Create::BuildComponentVlnv(input);
	emit AwmSignal2::GetInst()->signalProjectNewDesignRun(vlnv);
	emit signalFinished();
}

//-----
// Function: MetroNewDesignDialog::OnCancel()
// Date: 17.09.2026
// Close the QDialog without creating a design.
//-----
void MetroNewDesignDialog::OnCancel()
{
	if (_VendorField)
	{
		_VendorField->CloseSuggestionPopup();
	}
	if (_LibraryField)
	{
		_LibraryField->CloseSuggestionPopup();
	}
	if (_NameField)
	{
		_NameField->CloseSuggestionPopup();
	}
	if (_VersionField)
	{
		_VersionField->CloseSuggestionPopup();
	}
	emit signalFinished();
}

} // namespace AL_UI2
