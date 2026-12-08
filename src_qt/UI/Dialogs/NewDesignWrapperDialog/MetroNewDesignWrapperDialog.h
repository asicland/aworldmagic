#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class MetroComboBox;
class MetroLineEdit;
class QLabel;
class QPushButton;

namespace AL_UI2
{

	/*!
	 * Metro Design Wrapper form.
	 * Added: 27.10.2026
	 *
	 * Left column is an existing Project Library Component VLNV.
	 * Right column is the new Project Design VLNV. Library is subplat0 or subplat1.
	 * Create emits signalProjectNewDesignWrapperRun.
	 */
	class AL_UI2_EXPORT MetroNewDesignWrapperDialog : public MetroBaseDialog
	{
		Q_OBJECT

	public:
		explicit MetroNewDesignWrapperDialog(QWidget* parent, MetroDialogSettings const& settings);

		/*!
		 * Show a modal Metro QDialog and wait until Create or Cancel.
		 * Added: 27.10.2026
		 * Changed: 27.10.2026 — A valid sourceComponentVlnv prefills and locks the
		 * Project Library column. An empty VLNV leaves that column editable.
		 *
		 * @param [in] owner Parent window (typically MainWindow).
		 * @param [in] sourceComponentVlnv Project Library Component VLNV, or empty.
		 */
		static void Exec(QWidget* owner, VLNV const& sourceComponentVlnv);

	protected:
		void showEvent(QShowEvent* event) override;
		void OnAffirmative() override;
		void OnCancel() override;
		/*!
		 * Wrap Cancel Tab to the first editable VLNV field.
		 * Added: 27.10.2026
		 * Changed: 27.10.2026 — When the Project Library column is locked, Tab wraps
		 * to the Project Design Vendor field.
		 */
		bool eventFilter(QObject* watched, QEvent* event) override;

	private:
		void SetupForm();
		void ApplyTabOrder();
		void ApplyWideDialogLayout();
		static QString TrimString(QString const& text);
		void SetErrorMessage(QString const& message);
		void ClearErrorMessage();
		void CloseSuggestionPopups();
		/*!
		 * Prefill and lock the Project Library column when the VLNV is valid.
		 * Added: 27.10.2026
		 *
		 * Uses MetroLineEdit::SetReadOnly, the same lock as Copy Component to
		 * Project Library. An invalid VLNV leaves the column editable.
		 *
		 * @param [in] sourceComponentVlnv Project Library Component VLNV, or empty.
		 */
		void ApplySourceComponentVlnv(VLNV const& sourceComponentVlnv);

		//! Project Library Vendor. Added: 27.10.2026
		MetroLineEdit* _SourceVendor;
		//! Project Library Library. Added: 27.10.2026
		MetroLineEdit* _SourceLibrary;
		//! Project Library Name. Added: 27.10.2026
		MetroLineEdit* _SourceName;
		//! Project Library Version. Added: 27.10.2026
		MetroLineEdit* _SourceVersion;
		//! Project Design Vendor. Added: 27.10.2026
		MetroLineEdit* _DestVendor;
		//! Project Design Library (subplat0 or subplat1). Added: 27.10.2026
		MetroComboBox* _DestLibrary;
		//! Project Design Name. Added: 27.10.2026
		MetroLineEdit* _DestName;
		//! Project Design Version. Added: 27.10.2026
		MetroLineEdit* _DestVersion;
		//! Inline validation error. Added: 27.10.2026
		QLabel* _ErrorLabel;
		//! Create button. Added: 27.10.2026
		QPushButton* _CreateButton;
		//! Cancel button. Added: 27.10.2026
		QPushButton* _CancelButton;
		//! True when the Project Library column was locked from a valid VLNV. Added: 27.10.2026
		bool _SourceLocked;

	private slots:
		void slotClearError();
	};

} // namespace AL_UI2
