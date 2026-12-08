#include <UI/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Validation/Design/Create.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <AL_Theme/Widgets/MetroComboBox.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>
#include <AWorldMagicAPI/ProjectLibraryHandler.h>

#include "MetroNewDesignWrapperDialog.h"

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
		field->setMinimumWidth(360);
		return field;
	}

	void FillProjectLibraryComponentSuggestions(MetroLineEdit* vendorField,
		MetroLineEdit* libraryField,
		MetroLineEdit* nameField)
	{
		QStringList vendorCandidates;
		QStringList libraryCandidates;
		QStringList nameCandidates;
		AL_KactusAPI::LibraryInterface* handler = AL_AwmApi::ProjectLibraryHandler::getInstance();
		if (handler != nullptr)
		{
			for (VLNV const& vlnv : handler->getAllVLNVs())
			{
				if (vlnv.getType() != VLNV::COMPONENT)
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
// Function: MetroNewDesignWrapperDialog::MetroNewDesignWrapperDialog()
// Date: 27.10.2026
// Two-column card: Project Library Component and new Project Design VLNV.
//-----
MetroNewDesignWrapperDialog::MetroNewDesignWrapperDialog(QWidget* parent, MetroDialogSettings const& settings)
	: MetroBaseDialog(parent, settings)
	, _SourceVendor(nullptr)
	, _SourceLibrary(nullptr)
	, _SourceName(nullptr)
	, _SourceVersion(nullptr)
	, _DestVendor(nullptr)
	, _DestLibrary(nullptr)
	, _DestName(nullptr)
	, _DestVersion(nullptr)
	, _ErrorLabel(nullptr)
	, _CreateButton(nullptr)
	, _CancelButton(nullptr)
	, _SourceLocked(false)
{
	SetTitle(tr("Design Wrapper"));
	SetupForm();
}

//-----
// Function: MetroNewDesignWrapperDialog::Exec()
// Changed: 27.10.2026 — Apply sourceComponentVlnv before the card is shown.
// Date: 27.10.2026
// MetroWidgetDialog QDialog until Create or Cancel.
//-----
void MetroNewDesignWrapperDialog::Exec(QWidget* owner, VLNV const& sourceComponentVlnv)
{
	MetroDialogSettings settings;
	settings.AffirmativeButtonText = QStringLiteral("Create");
	settings.NegativeButtonText = QStringLiteral("Cancel");
	settings.ColorScheme = EMetroDialogColorScheme::Theme;
	settings.AnimateShow = false;
	settings.AnimateHide = false;

	auto* dialog = new MetroNewDesignWrapperDialog(nullptr, settings);
	dialog->ApplySourceComponentVlnv(sourceComponentVlnv);
	MetroWidgetDialog::ExecCard(owner, dialog);
}

//-----
// Function: MetroNewDesignWrapperDialog::showEvent()
// Changed: 27.10.2026 — Focus Project Design Vendor when the left column is locked.
// Date: 27.10.2026
// Focus the Project Library Vendor field when the card opens.
//-----
void MetroNewDesignWrapperDialog::showEvent(QShowEvent* event)
{
	MetroBaseDialog::showEvent(event);
	MetroLineEdit* focusField = _SourceLocked ? _DestVendor : _SourceVendor;
	if (focusField && focusField->LineEdit())
	{
		focusField->LineEdit()->setFocus();
	}
}

//-----
// Function: MetroNewDesignWrapperDialog::SetupForm()
// Date: 27.10.2026
// Project Library line edits, Project Design line edits, Library combo, error, buttons.
//-----
void MetroNewDesignWrapperDialog::SetupForm()
{
	QWidget* host = ContentHost();
	auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
	if (!rootLayout)
	{
		rootLayout = new QVBoxLayout(host);
		rootLayout->setContentsMargins(0, 0, 0, 0);
		rootLayout->setSpacing(16);
	}

	_SourceVendor = CreateMetroField(host, tr("Vendor"));
	_SourceLibrary = CreateMetroField(host, tr("Library"));
	_SourceName = CreateMetroField(host, tr("Name"));
	_SourceVersion = CreateMetroField(host, tr("Version"));
	_DestVendor = CreateMetroField(host, tr("Vendor"));
	_DestName = CreateMetroField(host, tr("Name"));
	_DestVersion = CreateMetroField(host, tr("Version"));

	_DestLibrary = new MetroComboBox(host);
	_DestLibrary->SetWatermark(tr("Library"));
	_DestLibrary->SetFloatingWatermark(true);
	_DestLibrary->SetClearButton(false);
	_DestLibrary->setMinimumHeight(40);
	_DestLibrary->setMinimumWidth(360);
	_DestLibrary->ComboBox()->addItem(QStringLiteral("subplat0"));
	_DestLibrary->ComboBox()->addItem(QStringLiteral("subplat1"));
	_DestLibrary->ComboBox()->setCurrentIndex(0);

	FillProjectLibraryComponentSuggestions(_SourceVendor, _SourceLibrary, _SourceName);

	auto* columns = new QHBoxLayout;
	columns->setSpacing(32);

	auto* sourceColumn = new QVBoxLayout;
	sourceColumn->setSpacing(14);
	sourceColumn->addWidget(CreateColumnHeader(host, tr("Project Library")));
	sourceColumn->addWidget(_SourceVendor);
	sourceColumn->addWidget(_SourceLibrary);
	sourceColumn->addWidget(_SourceName);
	sourceColumn->addWidget(_SourceVersion);

	auto* destColumn = new QVBoxLayout;
	destColumn->setSpacing(14);
	destColumn->addWidget(CreateColumnHeader(host, tr("Project Design")));
	destColumn->addWidget(_DestVendor);
	destColumn->addWidget(_DestLibrary);
	destColumn->addWidget(_DestName);
	destColumn->addWidget(_DestVersion);

	columns->addLayout(sourceColumn, 1);
	columns->addLayout(destColumn, 1);
	rootLayout->addLayout(columns);

	_ErrorLabel = new QLabel(host);
	_ErrorLabel->setStyleSheet(QStringLiteral("color: #E81123;"));
	_ErrorLabel->setWordWrap(true);
	_ErrorLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
	_ErrorLabel->setMinimumHeight(24);
	_ErrorLabel->setText(QString());
	rootLayout->addWidget(_ErrorLabel);

	ApplyWideDialogLayout();

	auto* buttonRow = new QHBoxLayout;
	buttonRow->setContentsMargins(0, 8, 0, 0);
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

	connect(_SourceVendor->LineEdit(), &QLineEdit::textChanged, this, &MetroNewDesignWrapperDialog::slotClearError);
	connect(_SourceLibrary->LineEdit(), &QLineEdit::textChanged, this, &MetroNewDesignWrapperDialog::slotClearError);
	connect(_SourceName->LineEdit(), &QLineEdit::textChanged, this, &MetroNewDesignWrapperDialog::slotClearError);
	connect(_SourceVersion->LineEdit(), &QLineEdit::textChanged, this, &MetroNewDesignWrapperDialog::slotClearError);
	connect(_DestVendor->LineEdit(), &QLineEdit::textChanged, this, &MetroNewDesignWrapperDialog::slotClearError);
	connect(_DestName->LineEdit(), &QLineEdit::textChanged, this, &MetroNewDesignWrapperDialog::slotClearError);
	connect(_DestVersion->LineEdit(), &QLineEdit::textChanged, this, &MetroNewDesignWrapperDialog::slotClearError);
	connect(_DestLibrary->ComboBox(), QOverload<int>::of(&QComboBox::currentIndexChanged),
		this, &MetroNewDesignWrapperDialog::slotClearError);
	connect(_CreateButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });
	connect(_CancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

	_CancelButton->installEventFilter(this);
	_SourceVendor->LineEdit()->installEventFilter(this);
	_DestVendor->LineEdit()->installEventFilter(this);
	ApplyTabOrder();
}

//-----
// Function: MetroNewDesignWrapperDialog::ApplyTabOrder()
// Date: 27.10.2026
// Project Library fields, then Project Design fields, then Create and Cancel.
//-----
void MetroNewDesignWrapperDialog::ApplyTabOrder()
{
	QWidget::setTabOrder(_SourceVendor, _SourceLibrary);
	QWidget::setTabOrder(_SourceLibrary, _SourceName);
	QWidget::setTabOrder(_SourceName, _SourceVersion);
	QWidget::setTabOrder(_SourceVersion, _DestVendor);
	QWidget::setTabOrder(_DestVendor, _DestLibrary);
	QWidget::setTabOrder(_DestLibrary, _DestName);
	QWidget::setTabOrder(_DestName, _DestVersion);
	QWidget::setTabOrder(_DestVersion, _CreateButton);
	QWidget::setTabOrder(_CreateButton, _CancelButton);
}

//-----
// Function: MetroNewDesignWrapperDialog::ApplyWideDialogLayout()
// Date: 27.10.2026
// Match the Copy to Project Library card width and padding.
//-----
void MetroNewDesignWrapperDialog::ApplyWideDialogLayout()
{
	if (TitleLabel() != nullptr)
	{
		TitleLabel()->setWordWrap(false);
	}
	QWidget* contentHost = ContentHost();
	if (contentHost == nullptr)
	{
		return;
	}

	contentHost->setMinimumWidth(800);
	auto* hostLayout = qobject_cast<QVBoxLayout*>(contentHost->layout());
	if (hostLayout != nullptr)
	{
		hostLayout->setContentsMargins(0, 8, 0, 8);
		hostLayout->setSpacing(16);
	}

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
// Function: MetroNewDesignWrapperDialog::TrimString()
// Date: 27.10.2026
// Trim one VLNV field before validation.
//-----
QString MetroNewDesignWrapperDialog::TrimString(QString const& text)
{
	return text.trimmed();
}

//-----
// Function: MetroNewDesignWrapperDialog::SetErrorMessage()
// Date: 27.10.2026
// Show the inline error. The label stays in the layout when the text is empty.
//-----
void MetroNewDesignWrapperDialog::SetErrorMessage(QString const& message)
{
	_ErrorLabel->setText(message);
}

//-----
// Function: MetroNewDesignWrapperDialog::ClearErrorMessage()
// Date: 27.10.2026
// Clear the inline error without hiding the reserved line.
//-----
void MetroNewDesignWrapperDialog::ClearErrorMessage()
{
	SetErrorMessage(QString());
}

//-----
// Function: MetroNewDesignWrapperDialog::slotClearError()
// Date: 27.10.2026
// Clear the inline error while the user edits a field.
//-----
void MetroNewDesignWrapperDialog::slotClearError()
{
	ClearErrorMessage();
}

//-----
// Function: MetroNewDesignWrapperDialog::CloseSuggestionPopups()
// Date: 27.10.2026
// Close Vendor/Library/Name autocomplete popups before Create or Cancel.
//-----
void MetroNewDesignWrapperDialog::CloseSuggestionPopups()
{
	if (_SourceVendor)
	{
		_SourceVendor->CloseSuggestionPopup();
	}
	if (_SourceLibrary)
	{
		_SourceLibrary->CloseSuggestionPopup();
	}
	if (_SourceName)
	{
		_SourceName->CloseSuggestionPopup();
	}
	if (_DestVendor)
	{
		_DestVendor->CloseSuggestionPopup();
	}
	if (_DestName)
	{
		_DestName->CloseSuggestionPopup();
	}
}

//-----
// Function: MetroNewDesignWrapperDialog::ApplySourceComponentVlnv()
// Date: 27.10.2026
// Fill and lock the Project Library column for a valid seeded VLNV.
//-----
void MetroNewDesignWrapperDialog::ApplySourceComponentVlnv(VLNV const& sourceComponentVlnv)
{
	if (!sourceComponentVlnv.isValid())
	{
		return;
	}

	_SourceVendor->SetReadOnly(true);
	_SourceLibrary->SetReadOnly(true);
	_SourceName->SetReadOnly(true);
	_SourceVersion->SetReadOnly(true);
	_SourceVendor->setFocusPolicy(Qt::ClickFocus);
	_SourceLibrary->setFocusPolicy(Qt::ClickFocus);
	_SourceName->setFocusPolicy(Qt::ClickFocus);
	_SourceVersion->setFocusPolicy(Qt::ClickFocus);
	_SourceVendor->LineEdit()->setFocusPolicy(Qt::ClickFocus);
	_SourceLibrary->LineEdit()->setFocusPolicy(Qt::ClickFocus);
	_SourceName->LineEdit()->setFocusPolicy(Qt::ClickFocus);
	_SourceVersion->LineEdit()->setFocusPolicy(Qt::ClickFocus);

	_SourceVendor->LineEdit()->setText(sourceComponentVlnv.getVendor());
	_SourceLibrary->LineEdit()->setText(sourceComponentVlnv.getLibrary());
	_SourceName->LineEdit()->setText(sourceComponentVlnv.getName());
	_SourceVersion->LineEdit()->setText(sourceComponentVlnv.getVersion());
	_SourceLocked = true;
}

//-----
// Function: MetroNewDesignWrapperDialog::eventFilter()
// Changed: 27.10.2026 — Locked Project Library column wraps Tab to Project Design Vendor.
// Date: 27.10.2026
// Cancel Tab returns to Project Library Vendor; Shift+Tab from Vendor goes to Cancel.
//-----
bool MetroNewDesignWrapperDialog::eventFilter(QObject* watched, QEvent* event)
{
	if (event->type() != QEvent::KeyPress || _CancelButton == nullptr)
	{
		return MetroBaseDialog::eventFilter(watched, event);
	}

	auto* const keyEvent = static_cast<QKeyEvent*>(event);
	bool const shiftTab = (keyEvent->modifiers() & Qt::ShiftModifier) != 0
		|| keyEvent->key() == Qt::Key_Backtab;
	MetroLineEdit* const wrapField = _SourceLocked ? _DestVendor : _SourceVendor;
	if (wrapField == nullptr || wrapField->LineEdit() == nullptr)
	{
		return MetroBaseDialog::eventFilter(watched, event);
	}

	QWidget* const wrapEdit = wrapField->LineEdit();
	if (watched == _CancelButton
		&& keyEvent->key() == Qt::Key_Tab
		&& !shiftTab)
	{
		wrapEdit->setFocus(Qt::TabFocusReason);
		return true;
	}
	if (watched == wrapEdit && shiftTab)
	{
		_CancelButton->setFocus(Qt::BacktabFocusReason);
		return true;
	}

	return MetroBaseDialog::eventFilter(watched, event);
}

//-----
// Function: MetroNewDesignWrapperDialog::OnAffirmative()
// Date: 27.10.2026
// Require an existing Project Library Component and a new subplat0/subplat1 Design VLNV.
//-----
void MetroNewDesignWrapperDialog::OnAffirmative()
{
	CloseSuggestionPopups();
	ClearErrorMessage();

	using AL_Comm::Validation::Design::Create;
	using AL_Comm::Validation::Design::CreateError;
	using AL_Comm::Validation::Design::CreateInput;

	auto project = AwmProperties::Inst()->Project_Default();
	if (!project || project->Dir().trimmed().isEmpty())
	{
		SetErrorMessage(Create::Message(CreateError::ProjectNotOpen));
		return;
	}

	QString const sourceVendor = TrimString(_SourceVendor->LineEdit()->text());
	QString const sourceLibrary = TrimString(_SourceLibrary->LineEdit()->text());
	QString const sourceName = TrimString(_SourceName->LineEdit()->text());
	QString const sourceVersion = TrimString(_SourceVersion->LineEdit()->text());

	if (sourceVendor.isEmpty())
	{
		SetErrorMessage(Create::Message(CreateError::VendorEmpty));
		_SourceVendor->LineEdit()->setFocus();
		return;
	}
	if (sourceLibrary.isEmpty())
	{
		SetErrorMessage(Create::Message(CreateError::LibraryEmpty));
		_SourceLibrary->LineEdit()->setFocus();
		return;
	}
	if (sourceName.isEmpty())
	{
		SetErrorMessage(Create::Message(CreateError::NameEmpty));
		_SourceName->LineEdit()->setFocus();
		return;
	}
	if (sourceVersion.isEmpty())
	{
		SetErrorMessage(Create::Message(CreateError::VersionEmpty));
		_SourceVersion->LineEdit()->setFocus();
		return;
	}

	VLNV const sourceVlnv(VLNV::COMPONENT, sourceVendor, sourceLibrary, sourceName, sourceVersion);
	AL_KactusAPI::LibraryInterface* libraryHandler = AL_AwmApi::ProjectLibraryHandler::getInstance();
	if (libraryHandler == nullptr || !libraryHandler->getAllVLNVs().contains(sourceVlnv))
	{
		SetErrorMessage(QStringLiteral("The Project Library does not contain this Component VLNV."));
		_SourceVendor->LineEdit()->setFocus();
		return;
	}

	CreateInput input;
	input.Vendor = TrimString(_DestVendor->LineEdit()->text());
	input.Library = TrimString(_DestLibrary->ComboBox()->currentText());
	input.Name = TrimString(_DestName->LineEdit()->text());
	input.Version = TrimString(_DestVersion->LineEdit()->text());
	input.CheckOccupied = true;
	input.CheckProjectOpen = true;

	if (!input.Library.isEmpty() && !Create::IsWrapperLibrary(input.Library))
	{
		SetErrorMessage(Create::WrapperLibraryNotAllowedMessage());
		_DestLibrary->setFocus();
		return;
	}

	CreateError const error = Create::Validate(input);
	if (error != CreateError::None)
	{
		SetErrorMessage(Create::Message(error));
		if (error == CreateError::VendorEmpty || error == CreateError::VendorIllegalChars)
		{
			_DestVendor->LineEdit()->setFocus();
		}
		else if (error == CreateError::LibraryEmpty || error == CreateError::LibraryNotAllowed)
		{
			_DestLibrary->setFocus();
		}
		else if (error == CreateError::NameEmpty || error == CreateError::NameIllegalChars)
		{
			_DestName->LineEdit()->setFocus();
		}
		else if (error == CreateError::VersionEmpty || error == CreateError::VersionIllegalChars)
		{
			_DestVersion->LineEdit()->setFocus();
		}
		else
		{
			_DestVendor->LineEdit()->setFocus();
		}
		return;
	}

	VLNV const designVlnv = Create::BuildComponentVlnv(input);
	emit AwmSignal2::GetInst()->signalProjectNewDesignWrapperRun(designVlnv, sourceVlnv);
	emit signalFinished();
}

//-----
// Function: MetroNewDesignWrapperDialog::OnCancel()
// Date: 27.10.2026
// Close without creating a design.
//-----
void MetroNewDesignWrapperDialog::OnCancel()
{
	CloseSuggestionPopups();
	emit signalFinished();
}

} // namespace AL_UI2
