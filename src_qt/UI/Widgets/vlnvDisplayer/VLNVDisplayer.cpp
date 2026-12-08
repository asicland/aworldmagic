#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: VLNVDisplayer.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 11.03.2011
//
// Description:
// VLNVDisplayer is a widget to display a vlnv tag in a GUI item.
//-----------------------------------------------------------------------------

#include "VLNVDisplayer.h"





namespace AL_UI
{

    // Changed: 18.10.2026 — Create the joined VLNV row; it stays hidden until requested.
    // Changed: 16.10.2026 — Create _CompactText for the selectable compact VLNV line.
    //-----------------------------------------------------------------------------
    // Function: vlnvdisplayer::VLNVDisplayer()
    //-----------------------------------------------------------------------------
    VLNVDisplayer::VLNVDisplayer(QWidget* parent, VLNV const& vlnv, bool compact):
    QGroupBox(parent),
        vendorLabel_(tr("Vendor:"), this),
        libraryLabel_(tr("Library:"), this),
        nameLabel_(tr("Name:"), this),
        versionLabel_(tr("Version:"), this),
        vendor_(this), library_(this),
        name_(this),
        version_(this),
        layout_(new QFormLayout()),
        compactLayout_(new QHBoxLayout()),
        _CompactText(new QLabel(this)),
        pathLabel_(new QLabel(this)),
        compact_(compact),
        _JoinedVlnvLabel(tr("VLNV:"), this),
        _JoinedVlnv(this),
        _ShowJoinedVlnv(false)
    {
        setupLayout();
        setVLNV(vlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: vlnvdisplayer::~VLNVDisplayer()
    //-----------------------------------------------------------------------------
    VLNVDisplayer::~VLNVDisplayer()
    {

    }

    // Changed: 18.10.2026 — Value labels are mouse-selectable for clipboard copy.
    // The joined VLNV row sits under Version and stays hidden until requested.
    //-----------------------------------------------------------------------------
    // Function: vlnvdisplayer::setupLayout()
    //-----------------------------------------------------------------------------
    void VLNVDisplayer::setupLayout()
    {
        pathLabel_->hide();

        // Changed: 18.10.2026 — Only the values accept drag selection and Ctrl+C.
        // Title labels stay non-selectable.
        vendor_.setTextFormat(Qt::PlainText);
        vendor_.setTextInteractionFlags(Qt::TextSelectableByMouse);
        library_.setTextFormat(Qt::PlainText);
        library_.setTextInteractionFlags(Qt::TextSelectableByMouse);
        name_.setTextFormat(Qt::PlainText);
        name_.setTextInteractionFlags(Qt::TextSelectableByMouse);
        version_.setTextFormat(Qt::PlainText);
        version_.setTextInteractionFlags(Qt::TextSelectableByMouse);
        pathLabel_->setTextFormat(Qt::PlainText);
        pathLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);

        _JoinedVlnv.setTextFormat(Qt::PlainText);
        _JoinedVlnv.setTextInteractionFlags(Qt::TextSelectableByMouse);
        _JoinedVlnv.setWordWrap(false);

        layout_->addRow(&vendorLabel_, &vendor_);
        layout_->addRow(&libraryLabel_, &library_);
        layout_->addRow(&nameLabel_, &name_);
        layout_->addRow(&versionLabel_, &version_);
        layout_->addRow(&_JoinedVlnvLabel, &_JoinedVlnv);
        layout_->setRowVisible(&_JoinedVlnv, false);

        setupCompactLayout();
    }

    // Changed: 16.10.2026 — One selectable vendor|library|name|version label so the
    // whole VLNV can be dragged and copied. Vertical frames are no longer used.
    //-----------------------------------------------------------------------------
    // Function: vlnvdisplayer::setupCompactLayout()
    //-----------------------------------------------------------------------------
    void VLNVDisplayer::setupCompactLayout()
    {
        _CompactText->setTextFormat(Qt::PlainText);
        _CompactText->setTextInteractionFlags(Qt::TextSelectableByMouse);
        _CompactText->setWordWrap(false);

        compactLayout_->setSpacing(1);
        compactLayout_->addWidget(_CompactText);
        compactLayout_->addStretch(1);
    }

    // Changed: 18.10.2026 — Refresh the joined VLNV text and keep that row opt-in.
    // Changed: 16.10.2026 — Compact mode joins the four fields with '|' into one
    // mouse-selectable label and hides the per-field labels.
    //-----------------------------------------------------------------------------
    // Function: vlnvdisplayer::setVLNV()
    //-----------------------------------------------------------------------------
    void VLNVDisplayer::setVLNV(const VLNV& vlnv)
    {
        vendor_.setText(vlnv.getVendor());
        library_.setText(vlnv.getLibrary());
        name_.setText(vlnv.getName());
        version_.setText(vlnv.getVersion());

        if (!vlnv.isValid())
        {
            if (vlnv.getVendor().isEmpty())
            {
                vendor_.setText("unassigned");
            }
            if (vlnv.getLibrary().isEmpty())
            {
                library_.setText("unassigned");
            }
            if (vlnv.getName().isEmpty())
            {
                name_.setText("unassigned");
            }
            if (vlnv.getVersion().isEmpty())
            {
                version_.setText("unassigned");
            }
        }

        // Joined vendor|library|name|version from the strings shown in each field. Added: 18.10.2026
        const QString joinedVlnv = vendor_.text()
            + QLatin1Char('|') + library_.text()
            + QLatin1Char('|') + name_.text()
            + QLatin1Char('|') + version_.text();
        _JoinedVlnv.setText(joinedVlnv);
        _JoinedVlnv.setMinimumWidth(_JoinedVlnv.sizeHint().width());

        // Show the labels for non-compact layout.
        vendorLabel_.setVisible(!compact_);
        libraryLabel_.setVisible(!compact_);
        nameLabel_.setVisible(!compact_);
        versionLabel_.setVisible(!compact_);

        // Changed: 16.10.2026 — Compact mode is one selectable vendor|library|name|version
        // line. Hide per-field labels so they do not draw at (0, 0) outside the form layout.
        vendor_.setVisible(!compact_);
        library_.setVisible(!compact_);
        name_.setVisible(!compact_);
        version_.setVisible(!compact_);
        _CompactText->setVisible(compact_);

        if (compact_)
        {
            // Joined compact VLNV shown and copied as one string. Added: 16.10.2026
            _CompactText->setText(joinedVlnv);
            _CompactText->setMinimumWidth(_CompactText->sizeHint().width());

            // Changed: 18.10.2026 — Keep the form-only joined row off the compact layout
            // so it does not paint at (0, 0).
            _JoinedVlnvLabel.hide();
            _JoinedVlnv.hide();

            // Set the compact layout.
            setLayout(compactLayout_);
        }
        else
        {
            vendor_.setMinimumWidth(vendor_.sizeHint().width());
            library_.setMinimumWidth(library_.sizeHint().width());

            // Changed: 18.10.2026 — Keep the joined row hidden unless the caller asked for it.
            layout_->setRowVisible(&_JoinedVlnv, _ShowJoinedVlnv);

            // Set the non-compact layout.
            setLayout(layout_);
        }
    }

    //-----
    // Function: VLNVDisplayer::setJoinedVlnvVisible()
    // Date: 18.10.2026
    // Shows the joined vendor|library|name|version row under Version for non-compact display.
    //-----
    void VLNVDisplayer::setJoinedVlnvVisible(bool visible)
    {
        _ShowJoinedVlnv = visible;

        if (compact_)
        {
            _JoinedVlnvLabel.hide();
            _JoinedVlnv.hide();
        }
        else
        {
            layout_->setRowVisible(&_JoinedVlnv, visible);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: vlnvdisplayer::setPath()
    //-----------------------------------------------------------------------------
    void VLNVDisplayer::setPath(QString const& path)
    {
        pathLabel_->setText(path);
        pathLabel_->setToolTip(path);

        if (path.isEmpty() && pathLabel_->isVisible())
        {
            pathLabel_->hide();
        }
        if (!pathLabel_->isVisible())
        {
            pathLabel_->setWordWrap(true);
            pathLabel_->setMinimumWidth(20);

            pathLabel_->show();
            layout_->addRow(QString("Path:"), pathLabel_);
        }
    }

}; // end of 'namespace AL_UI'
