#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>
#include <AL_Comm/Validation/Design/Create.h>

class MetroLineEdit;
class QLabel;
class QPushButton;

namespace AL_UI2
{

	/*!
	 * Changed: 22.10.2026 — Library may be system, chip, platform, subplat0, or subplat1.
	 * Metro New Design form (Project Design Component + Design + DesignCfg).
	 * Added: 17.09.2026
	 * Changed: 17.09.2026 — Field rules via AL_Comm::Validation::Design::Create.
	 *
	 * Same card style as MetroNewIPDialog. Library must be system|chip|platform|subplat0|subplat1.
	 * Emits signalProjectNewDesignRun on Create.
	 */
	class AL_UI2_EXPORT MetroNewDesignDialog : public MetroBaseDialog
	{
		Q_OBJECT

	public:
		explicit MetroNewDesignDialog(QWidget* parent,
			MetroDialogSettings const& settings,
			VLNV const& seedVlnv);

		/*!
		 * Show a modal Metro QDialog and wait until Create or Cancel.
		 * Added: 17.09.2026
		 *
		 * @param [in] owner Parent window (typically MainWindow).
		 * @param [in] seedVlnv Prefill Vendor/Library/Name from tree selection.
		 */
		static void Exec(QWidget* owner, VLNV const& seedVlnv);

	protected:
		void showEvent(QShowEvent* event) override;
		void OnAffirmative() override;
		void OnCancel() override;

	private:
		void SetupForm();
		void SetupMetroFields();
		/*!
		 * Prefill fields from tree seed by depth (vendor / library / name / version).
		 * Added: 17.09.2026
		 * Changed: 17.09.2026 — Apply non-empty parts without VLNV::isValid().
		 * Changed: 17.09.2026 — Vendor click: Vendor only; Library click: +Library only;
		 * Name click: +Name and Version 1.0; Version leaf: all four.
		 */
		void ApplySeedVlnv();
		void ApplyTabOrder();
		static QString TrimString(QString const& text);
		static QString PartOrDash(QString const& text);

		void SetErrorMessage(QString const& message);
		void ClearErrorMessage();
		/*!
		 * Focus the field matching CreateError (inline validation).
		 * Added: 17.09.2026
		 */
		void FocusForCreateError(AL_Comm::Validation::Design::CreateError error);

		//! Prefill VLNV from Prj-Design tree selection. Added: 17.09.2026
		VLNV _SeedVlnv;
		//! Vendor MetroLineEdit. Added: 17.09.2026
		MetroLineEdit* _VendorField;
		// Changed: 22.10.2026 — Suggestions also include subplat0 and subplat1.
		//! Library MetroLineEdit (system|chip|platform|subplat0|subplat1). Added: 17.09.2026
		MetroLineEdit* _LibraryField;
		//! Component name MetroLineEdit. Added: 17.09.2026
		MetroLineEdit* _NameField;
		//! Version MetroLineEdit (default 1.0). Added: 17.09.2026
		MetroLineEdit* _VersionField;
		//! Live VLNV preview. Added: 17.09.2026
		QLabel* _VlnvPreviewLabel;
		//! Inline validation error. Added: 17.09.2026
		QLabel* _ErrorLabel;
		//! Create button. Added: 17.09.2026
		QPushButton* _CreateButton;
		//! Cancel button. Added: 17.09.2026
		QPushButton* _CancelButton;

	private slots:
		void slotUpdateVlnvPreview();
	};

} // namespace AL_UI2
