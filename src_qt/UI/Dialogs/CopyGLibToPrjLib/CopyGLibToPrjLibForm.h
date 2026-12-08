#pragma once

#include <UI/BuildOptionsH.h>

class MetroLineEdit;
class QCheckBox;
class QLabel;
class QWidget;
class QVBoxLayout;

namespace AL_UI2
{

    /*!
     * Shared two-column Global / Project VLNV fields for copy-confirm dialogs.
     * Added: 01.09.2026
     *
     * Not a QObject. Component and Bus dialogs own the same layout via this struct.
     */
    struct CopyGLibToPrjLibForm
    {
        //! Global Vendor (read-only). Added: 01.09.2026
        MetroLineEdit* _SrcVendor;
        //! Global Library (read-only). Added: 01.09.2026
        MetroLineEdit* _SrcLibrary;
        //! Global Name (read-only). Added: 01.09.2026
        MetroLineEdit* _SrcName;
        //! Global Version (read-only). Added: 01.09.2026
        MetroLineEdit* _SrcVersion;
        //! Project Vendor (editable). Added: 01.09.2026
        MetroLineEdit* _DestVendor;
        //! Project Library (editable). Added: 01.09.2026
        MetroLineEdit* _DestLibrary;
        //! Project Name (editable). Added: 01.09.2026
        MetroLineEdit* _DestName;
        //! Project Version (editable). Added: 01.09.2026
        MetroLineEdit* _DestVersion;
        // Changed: 14.09.2026 — Checkbox copies used buses plus Bus extends parents.
        //! Also copy buses used by this Component (Component dialog only). Added: 11.09.2026
        QCheckBox* _CopyInternalBusesCheck;
        //! Inline validation error. Added: 01.09.2026
        QLabel* _ErrorLabel;

        CopyGLibToPrjLibForm();

        /*!
         * Build column headers, VLNV fields, and the error label into rootLayout.
         * Added: 01.09.2026
         * Changed: 11.09.2026 — Optional checkbox above the inline error (Component only).
         *
         * @param [in] rootLayout Dialog content layout.
         * @param [in] host Content host widget.
         * @param [in] srcVlnv Global source VLNV (fills both columns).
         * @param [in] destType COMPONENT or BUSDEFINITION for dest autocomplete.
         * @param [in] showCopyInternalBuses Show "Also copy buses..." checkbox (Component).
         */
        void AddColumnsTo(QVBoxLayout* rootLayout,
            QWidget* host,
            VLNV const& srcVlnv,
            VLNV::IPXactType destType,
            bool showCopyInternalBuses = false);

        /*!
         * Keep the title on one line, widen editors, and add card padding.
         * Added: 01.09.2026
         * Changed: 01.09.2026 — Pad title/content so the Accent frame is not flush.
         *
         * @param [in] titleLabel Metro dialog title (PART_Title).
         * @param [in] contentHost Metro dialog content host.
         */
        static void ApplyWideDialogLayout(QLabel* titleLabel, QWidget* contentHost);

        /*!
         * Dest VLNV from Project Library fields (trimmed).
         * Added: 01.09.2026
         */
        VLNV ReadDestVlnv(VLNV::IPXactType type) const;

        /*!
         * True when dest is listed in ProjectLibraryHandler getAllVLNVs().
         * Added: 01.09.2026
         */
        bool DestExistsInProjectLibrary(VLNV const& destVlnv) const;

        static QString TrimString(QString const& text);
    };

} // namespace AL_UI2

