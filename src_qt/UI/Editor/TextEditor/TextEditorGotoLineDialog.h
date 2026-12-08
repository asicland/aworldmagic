#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class MetroLineEdit;
class QLabel;
class QPushButton;

namespace AL_UI
{

    /*!
     * Metro card that asks for a 1-based text-editor line number.
     * Added: 06.11.2026
     *
     * Hosted in MetroWidgetDialog. OK and Enter accept a line inside 1..maxLine.
     * Cancel and Escape leave the editor cursor unchanged.
     */
    class TextEditorGotoLineDialog : public MetroBaseDialog
    {
        Q_OBJECT

    public:
        TextEditorGotoLineDialog(
            QWidget* parent,
            MetroDialogSettings const& settings,
            int currentLine,
            int maxLine);

        /*!
         * True after OK with a line inside 1..maxLine.
         * Added: 06.11.2026
         */
        bool Accepted() const { return _Accepted; }

        /*!
         * Line captured on OK.
         * Added: 06.11.2026
         */
        int LineNumber() const { return _LineNumber; }

        /*!
         * Modal Go to Line card. Cancel returns false.
         * Added: 06.11.2026
         *
         * @param [in] owner Parent window (typically the text editor window).
         * @param [in] currentLine 1-based line shown and selected in the field.
         * @param [in] maxLine Document block count. Values below 1 are treated as 1.
         * @param [out] outLine Set on OK.
         * @return True when OK succeeded; false on Cancel.
         */
        static bool Exec(QWidget* owner, int currentLine, int maxLine, int* outLine);

    protected:
        /*!
         * Focus the line field and select its text when the card is shown.
         * Added: 06.11.2026
         */
        void showEvent(QShowEvent* event) override;

        /*!
         * OK / Enter. Keeps the card open when the text is not a line in range.
         * Added: 06.11.2026
         */
        void OnAffirmative() override;

        /*!
         * Escape / Cancel. Closes without a line number.
         * Added: 06.11.2026
         */
        void OnCancel() override;

    private:
        /*!
         * Line field, reserved error line, and OK/Cancel.
         * Added: 06.11.2026
         */
        void SetupForm();

        /*!
         * Show an inline error. The label keeps its reserved height.
         * Added: 06.11.2026
         *
         * @param [in] message Error text. Empty clears the label.
         */
        void SetErrorMessage(QString const& message);

        /*!
         * Focus the line field and select its text.
         * Added: 06.11.2026
         */
        void FocusLineField();

        //! Line field. Added: 06.11.2026
        MetroLineEdit* _LineField;
        //! Reserved inline error line. Added: 06.11.2026
        QLabel* _ErrorLabel;
        //! OK button. Added: 06.11.2026
        QPushButton* _OkButton;
        //! Cancel button. Added: 06.11.2026
        QPushButton* _CancelButton;
        //! True after a valid OK. Added: 06.11.2026
        bool _Accepted;
        //! Line captured on OK. Added: 06.11.2026
        int _LineNumber;
        //! Inclusive upper bound (document block count, at least 1). Added: 06.11.2026
        int _MaxLine;
    };

}
