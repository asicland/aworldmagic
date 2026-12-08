//-----------------------------------------------------------------------------
// File: VLNVDisplayer.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 11.03.2011
//
// Description:
// VLNVDisplayer is a widget to display a vlnv tag in a GUI item.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! VLNVDisplayer is a widget to display a vlnv tag in a GUI item.
    //-----------------------------------------------------------------------------
    class VLNVDisplayer : public QGroupBox
    {
        Q_OBJECT

    public:

        /*!
         *  The constructor.
         *
         *      @param [in] parent      Pointer to the owner of this widget.
         *      @param [in] vlnv        Reference to the vlnv to be displayed
         *      @param [in] compact     A compact VLNV display takes less space.
         */
        VLNVDisplayer(QWidget *parent, VLNV const& vlnv, bool compact = false);

        /*!
         *  The destructor.
         */
        virtual ~VLNVDisplayer();

        // Changed: 16.10.2026 — Compact mode shows one mouse-selectable vendor|library|name|version line.
        /*!
         *  Set the vlnv to be displayed in the widget.
         *
         *      @param [in] vlnv    Reference to the VLNV to be displayed
         */
        void setVLNV(const VLNV& vlnv);

        /*!
         *  Also display path along with the vlnv in the widget.
         *
         *      @param [in] path    The path to display
         */
        void setPath(const QString& path);

        /*!
         * Show or hide the joined vendor|library|name|version row under Version.
         * Added: 18.10.2026
         *
         * Component Summary turns this on so the whole VLNV can be copied as one
         * string. Other non-compact editors leave the row hidden.
         *
         * @param [in] visible  True shows the row when the displayer is not compact.
         */
        void setJoinedVlnvVisible(bool visible);

    private:

        //! No copying.
        VLNVDisplayer(const VLNVDisplayer& other);

        //! No assignment.
        VLNVDisplayer& operator=(const VLNVDisplayer& other);

        /*!
         *  Setup the VLNV layout.
         */
        void setupLayout();

        // Changed: 16.10.2026 — Compact layout is one selectable line instead of four labels and frames.
        /*!
         *  Setup a compact VLNV layout.
         */
        void setupCompactLayout();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Title labels for each field.
        QLabel vendorLabel_;
        QLabel libraryLabel_;
        QLabel nameLabel_;
        QLabel versionLabel_;

        //! The label to display the vendor.
        QLabel vendor_;

        //! The label to display the library.
        QLabel library_;

        //! The label to display the name.
        QLabel name_;

        //! The label to display the version.
        QLabel version_;
        
        //! The layout of the widget (non-compact).
        QFormLayout* layout_;

        //! Compact layout.
        QHBoxLayout* compactLayout_;

        //! One-line vendor|library|name|version text for compact mode. Mouse-selectable for clipboard copy. Added: 16.10.2026
        QLabel* _CompactText;

        //! Label containing the folder path of the displayed VLNV item.
        QLabel* pathLabel_;

        //! Compact VLNV display takes less screen space.
        bool compact_;

        //! Title for the joined vendor|library|name|version row. Added: 18.10.2026
        QLabel _JoinedVlnvLabel;

        //! Mouse-selectable joined VLNV. Hidden unless setJoinedVlnvVisible(true). Added: 18.10.2026
        QLabel _JoinedVlnv;

        //! When true, the non-compact layout shows the joined VLNV row. Added: 18.10.2026
        bool _ShowJoinedVlnv;
    };

}; // end of 'namespace AL_UI'
