#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class MetroListBox;
class QCheckBox;
class QLabel;

namespace AL_UI2
{

    /*!
     * Metro card: pick one Project Design component and one of its views.
     * Added: 12.10.2026
     *
     * The library name is supplied by a child (chip, platform, or system).
     * Callers use SelectDesignViewChip / Platform / System instead of this class.
     */
    class SelectDesignViewDialog : public MetroBaseDialog
    {
        Q_OBJECT

    public:
        /*!
         * True when Select closed the card.
         * Added: 12.10.2026
         */
        bool Accepted() const { return _Accepted; }

        /*!
         * Component VLNV captured on Select.
         * Added: 12.10.2026
         */
        VLNV SelectedVlnv() const { return _SelectedVlnv; }

        /*!
         * View name captured on Select.
         * Added: 12.10.2026
         */
        QString SelectedView() const { return _SelectedView; }

        // Changed: 08.12.2026 — Generate Verilog checkbox. Checked by default. False after Cancel.
        /*!
         * Generate Verilog checkbox captured on Select. False after Cancel.
         * Added: 12.10.2026
         */
        bool IsGenerateVerilog() const { return _GenerateVerilog; }

    protected:
        /*!
         * Build the two lists for one VLNV library name.
         * Added: 12.10.2026
         *
         * @param [in] parent Owner widget. The Metro host passes nullptr.
         * @param [in] settings Button captions and chrome.
         * @param [in] libraryName Project Design library filter (chip, platform, or system).
         */
        SelectDesignViewDialog(QWidget* parent,
            MetroDialogSettings const& settings,
            QString const& libraryName);

        /*!
         * Select stores the current component and view, or keeps the card open.
         * Added: 12.10.2026
         */
        void OnAffirmative() override;

        /*!
         * Cancel and Esc drop the selection.
         * Added: 12.10.2026
         */
        void OnCancel() override;

    private:
        /*!
         * Fill the component list with COMPONENT VLNVs of _LibraryName.
         * Added: 12.10.2026
         */
        void LoadComponents();

        /*!
         * Show or clear the reserved inline error line above the buttons.
         * Added: 12.10.2026
         *
         * @param [in] message Error text. Empty clears the line but keeps its height.
         */
        void SetErrorMessage(QString const& message);

        /*!
         * Store the result and emit signalFinished so the host closes.
         * Added: 12.10.2026
         *
         * @param [in] accepted True for Select.
         */
        void Finish(bool accepted);

        //! VLNV library filter from the child class. Added: 12.10.2026
        QString _LibraryName;
        //! Project Design components of _LibraryName. Added: 12.10.2026
        MetroListBox* _ComponentList;
        //! Views of the current component. Added: 12.10.2026
        MetroListBox* _ViewList;
        // Changed: 08.12.2026 — Generate Verilog checkbox. Default is checked.
        //! Legacy generate checkbox above the inline error. Added: 12.10.2026
        QCheckBox* _GenerateVerilogCheck;
        //! Reserved red error line above the buttons. Added: 12.10.2026
        QLabel* _ErrorLabel;
        //! Component VLNVs in the same order as _ComponentList. Added: 12.10.2026
        QList<VLNV> _Components;
        //! VLNV captured on Select. Added: 12.10.2026
        VLNV _SelectedVlnv;
        //! View name captured on Select. Added: 12.10.2026
        QString _SelectedView;
        // Changed: 08.12.2026 — True when Generate Verilog was checked on Select.
        //! Legacy checkbox captured on Select. Added: 12.10.2026
        bool _GenerateVerilog;
        //! True after Select. Added: 12.10.2026
        bool _Accepted;

    private slots:
        /*!
         * Refill the view list from the component row and clear any error.
         * Added: 12.10.2026
         *
         * @param [in] row Current component row, or -1.
         */
        void slotComponentCurrentRowChanged(int row);

        /*!
         * Clear the inline error when a view row is chosen.
         * Added: 12.10.2026
         *
         * @param [in] row Current view row, or -1.
         */
        void slotViewCurrentRowChanged(int row);
    };

    /*!
     * Select Design View for library "chip".
     * Added: 12.10.2026
     */
    class SelectDesignViewDialogChip : public SelectDesignViewDialog
    {
    public:
        /*!
         * Pass the chip library name to the base dialog.
         * Added: 12.10.2026
         *
         * @param [in] parent Owner widget.
         * @param [in] settings Button captions and chrome.
         */
        SelectDesignViewDialogChip(QWidget* parent, MetroDialogSettings const& settings);
    };

    /*!
     * Select Design View for library "platform".
     * Added: 12.10.2026
     */
    class SelectDesignViewDialogPlatform : public SelectDesignViewDialog
    {
    public:
        /*!
         * Pass the platform library name to the base dialog.
         * Added: 12.10.2026
         *
         * @param [in] parent Owner widget.
         * @param [in] settings Button captions and chrome.
         */
        SelectDesignViewDialogPlatform(QWidget* parent, MetroDialogSettings const& settings);
    };

    /*!
     * Select Design View for library "system".
     * Added: 12.10.2026
     */
    class SelectDesignViewDialogSystem : public SelectDesignViewDialog
    {
    public:
        /*!
         * Pass the system library name to the base dialog.
         * Added: 12.10.2026
         *
         * @param [in] parent Owner widget.
         * @param [in] settings Button captions and chrome.
         */
        SelectDesignViewDialogSystem(QWidget* parent, MetroDialogSettings const& settings);
    };

}
