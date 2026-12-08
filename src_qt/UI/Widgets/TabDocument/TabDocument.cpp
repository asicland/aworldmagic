//-----------------------------------------------------------------------------
// File: TabDocument.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 4.5.2011
//
// Description:
// Tab document base class.
//-----------------------------------------------------------------------------
#include <UI/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>

#include "TabDocument.h"
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: TabDocument::TabDocument()
    // Changed: 05.10.2026 — Zero-initialize the window kind; each opener sets the source location.
    //-----------------------------------------------------------------------------
    TabDocument::TabDocument(QWidget* parent, unsigned int flags, int minZoomLevel, int maxZoomLevel) : 
    QWidget(parent),
        supportedWindows_(OUTPUTWINDOW | CONSOLEWINDOW | REPORTWINDOW | LIBRARYWINDOW | CONTEXT_HELP_WINDOW | TEXTEDITORWINDOW | WELCOMEWINDOW ),
        whatWindowIsThis_(0),
        flags_(flags),
        modified_(false),
        locked_(false),
        zoomLevel_(100),
        maxZoomLevel_(maxZoomLevel),
        minZoomLevel_(minZoomLevel),
        title_(""),
        docName_(""),
        previouslyUnlocked_(false),
        relatedVLNVs_(),
        refreshRequested_(false)
    {
        // Changed: 14.10.2026 — Pointer-to-member connect. The zero-argument slot
        // marks the document modified when signalContentChanged is emitted.
        connect(this, &TabDocument::signalContentChanged, this,
            static_cast<void (TabDocument::*)()>(&TabDocument::slotSetModified),
            Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::~TabDocument()
    //-----------------------------------------------------------------------------
    TabDocument::~TabDocument()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::applySettings()
    //-----------------------------------------------------------------------------
    void TabDocument::applySettings(QSettings& /*settings*/)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::setDocumentName()
    //-----------------------------------------------------------------------------
    void TabDocument::setDocumentName(QString const& name)
    {
        docName_ = name;
        updateTabTitle();
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::setDocumentType()
    //-----------------------------------------------------------------------------
    void TabDocument::setDocumentType(QString const& type)
    {
        if (type.isEmpty())
        {
            docType_ = "";
        }
        else
        {
            docType_ = " [" + type + "]";
        }

        updateTabTitle();
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::fitInView()
    //-----------------------------------------------------------------------------
    void TabDocument::fitInView()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::setZoomLevel()
    //-----------------------------------------------------------------------------
    void TabDocument::setZoomLevel(int level)
    {
        level = qMin(qMax(level, minZoomLevel_), maxZoomLevel_);

        if (flags_ & DOC_ZOOM_SUPPORT)
        {
            zoomLevel_ = level;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::setMode()
    //-----------------------------------------------------------------------------
    void TabDocument::setMode(EDrawMode)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::setProtection()
    //-----------------------------------------------------------------------------
    void TabDocument::setProtection(bool locked)
    {
        locked_ = locked;

        if (!locked_)
        {
            previouslyUnlocked_ = true;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::slotSetModified()
    // Date: 14.10.2026
    // Marks the document modified. The content-changed signal has no arguments.
    //-----------------------------------------------------------------------------
    void TabDocument::slotSetModified()
    {
        slotSetModified(true);
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::slotSetModified()
    // Changed: 14.10.2026 — Renamed from setModified. The bool argument is unchanged.
    //-----------------------------------------------------------------------------
    void TabDocument::slotSetModified(bool modified)
    {
        if (modified == modified_)
        {
            return;
        }

        if (modified)
        {
            setTabTitle(docName_ + docType_ + "*");
        }
        else
        {
            setTabTitle(docName_ + docType_);
        }

        modified_ = modified;
        // Changed: 14.10.2026 — Emit the renamed signal. The bool value is unchanged.
        emit signalModifiedChanged(modified_);
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::getDocumentName()
    //-----------------------------------------------------------------------------
    QString TabDocument::getDocumentName() const
    {
        return docName_;
    //    if (docName_.isNull())
    //        return docName_;
    //    else
    //        return "";
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::getZoomLevel()
    //-----------------------------------------------------------------------------
    int TabDocument::getZoomLevel() const
    {
        return zoomLevel_;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::isSupportedDrawModes()
    //-----------------------------------------------------------------------------
    bool TabDocument::isSupportedDrawModes(EDrawMode mode)
    {
        //return EDrawMode::MODE_NONE;
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::isProtected()
    //-----------------------------------------------------------------------------
    bool TabDocument::isProtected() const
    {
        return locked_;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::getFlags()
    //-----------------------------------------------------------------------------
    unsigned int TabDocument::getFlags() const
    {
        return flags_;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::isModified()
    //-----------------------------------------------------------------------------
    bool TabDocument::isModified() const
    {
        return modified_;
    }


    //-----------------------------------------------------------------------------
    // Function: TabDocument::validate()
    //-----------------------------------------------------------------------------
    bool TabDocument::validate(QVector<QString>&)
    {
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::save()
    //-----------------------------------------------------------------------------
    bool TabDocument::save()
    {
        // Changed: 14.10.2026 — Call the renamed slot. Saving clears the modified flag.
        slotSetModified(false);
        // Changed: 15.10.2026 — Notify every DrawingBoard through AwmSignal2.
        // Changed: 14.10.2026 — Emit the renamed save signal.
        emit AwmSignal2::GetInst()->signalWindowsTabDocumentSaved(this);
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::saveAs()
    //-----------------------------------------------------------------------------
    bool TabDocument::saveAs()
    {
        // Changed: 14.10.2026 — Call the renamed slot. Save As clears the modified flag.
        slotSetModified(false);
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::print()
    //-----------------------------------------------------------------------------
    void TabDocument::print()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::exportImage()
    //-----------------------------------------------------------------------------
    bool TabDocument::exportImage()
    {
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::getMaxZoomLevel()
    //-----------------------------------------------------------------------------
    int TabDocument::getMaxZoomLevel() const
    {
        return maxZoomLevel_;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::getMinZoomLevel()
    //-----------------------------------------------------------------------------
    int TabDocument::getMinZoomLevel() const
    {
        return minZoomLevel_;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::askSaveFile()
    // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox::question.
    //-----------------------------------------------------------------------------
    bool TabDocument::askSaveFile() const {

        QWidget* const owner = parentWidget() != nullptr ? parentWidget() : const_cast<TabDocument*>(this);
        // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox::question.
        return MetroMessageDialog::ShowYesNo(
            owner,
            tr("Save changes to file?"),
            tr("Would you like to save the changes you have made to the file?"))
            == EMessageDialogResult::Affirmative;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::updateTabTitle()
    //-----------------------------------------------------------------------------
    void TabDocument::updateTabTitle()
    {
        // Update also the title.
        if (isModified())
        {
            setTabTitle(docName_ + docType_ + "*");
        }
        else
        {
            setTabTitle(docName_ + docType_);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::setTabTitle()
    //-----------------------------------------------------------------------------
    void TabDocument::setTabTitle(QString const& title)
    {
        // Changed: 14.10.2026 — Emit the renamed title signal. Arguments are unchanged.
        emit signalTitleChanged(this, title);
        title_ = title;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::getDocumentVLNV()
    //-----------------------------------------------------------------------------
    VLNV TabDocument::getDocumentVLNV() const 
    {
        return VLNV();
    }

    //-----
    // Function: TabDocument::DocumentXmlPath()
    // Date: 19.10.2026
    // Base documents have no IP-XACT file. Editors override this.
    //-----
    QString TabDocument::DocumentXmlPath() const
    {
        return QString();
    }

    //-----
    // Function: TabDocument::OpenXmlUsesProjectLibrary()
    // Date: 30.10.2026
    // Base documents stay on the design or identifying-library signal.
    //-----
    bool TabDocument::OpenXmlUsesProjectLibrary() const
    {
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::getEditProvider()
    //-----------------------------------------------------------------------------
    QSharedPointer<IEditProvider> TabDocument::getEditProvider() const
    {
        return QSharedPointer<IEditProvider>();
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::refresh()
    //-----------------------------------------------------------------------------
    void TabDocument::refresh()
    {
        emit refreshed();
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::getSupportedWindows()
    //-----------------------------------------------------------------------------
    unsigned int TabDocument::getSupportedWindows() const 
    {
        return supportedWindows_;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::getSupportedWindows()
    //-----------------------------------------------------------------------------
    unsigned int TabDocument::getWhatWindowIsThis() const
    {
        return whatWindowIsThis_;
    }

    //-----
    // Function: TabDocument::SetWhatWindowIsThis()
    // Date: 05.10.2026
    // Stores the source location of the opened document (see header).
    //-----
    void TabDocument::SetWhatWindowIsThis(WhatWindowIsThis kind)
    {
        whatWindowIsThis_ = kind;
    }

    //-----
    // Function: TabDocument::IsTextEditor()
    // Date: 05.10.2026
    // True for a project-library, project-design, or global-library text editor.
    //-----
    bool TabDocument::IsTextEditor() const
    {
        return whatWindowIsThis_ == PROJECT_LIBRARY_TEXTEDITOR
            || whatWindowIsThis_ == PROJECT_DESIGN_TEXTEDITOR
            || whatWindowIsThis_ == GLOBAL_LIBRARY_TEXTEDITOR;
    }

    void TabDocument::gotoLineTextDocument(int lineNum)
    {
        return;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::setPreviouslyUnlocked()
    //-----------------------------------------------------------------------------
    void TabDocument::setPreviouslyUnlocked()
    {
        previouslyUnlocked_ = true;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::isPreviouslyUnlocked()
    //-----------------------------------------------------------------------------
    bool TabDocument::isPreviouslyUnlocked() const
    {
        return previouslyUnlocked_;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::setVisibilityControlState()
    //-----------------------------------------------------------------------------
    void TabDocument::setVisibilityControlState(QString const& name, bool state)
    {
        if (visibilityControls_.contains(name))
        {
            visibilityControls_.insert(name, state);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::addVisibilityControl()
    //-----------------------------------------------------------------------------
    void TabDocument::addVisibilityControl(QString const& name, bool state)
    {
        visibilityControls_.insert(name, state);
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::getVisibilityControls()
    //-----------------------------------------------------------------------------
    QMap<QString, bool> const& TabDocument::getVisibilityControls() const
    {
        return visibilityControls_;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::addRelatedVLNV()
    //-----------------------------------------------------------------------------
    void TabDocument::addRelatedVLNV(VLNV const& vlnv)
    {
        unsigned int count = relatedVLNVs_.value(vlnv, 0);
        relatedVLNVs_.insert(vlnv, count + 1);
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::removeRelatedVLNV()
    //-----------------------------------------------------------------------------
    void TabDocument::removeRelatedVLNV(VLNV const& vlnv)
    {
        unsigned int count = relatedVLNVs_.value(vlnv, 0);

        if (count == 1)
        {
            relatedVLNVs_.remove(vlnv);
        }
        else if (count > 0)
        {
            relatedVLNVs_.insert(vlnv, count - 1);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::getRelatedVLNVs()
    //-----------------------------------------------------------------------------
    QList<VLNV> TabDocument::getRelatedVLNVs() const
    {
        return relatedVLNVs_.keys();
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::getTitle()
    //-----------------------------------------------------------------------------
    QString TabDocument::getTitle() const
    {
        return title_;
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::requestRefresh()
    // Changed: 15.10.2026 — A visible document refreshes immediately. A hidden
    // tab still waits for showEvent, so a covered HW Design refreshes when selected.
    //-----------------------------------------------------------------------------
    void TabDocument::requestRefresh()
    {
        // Changed: 15.10.2026 — Tear-off leaves the related HW Design visible, so
        // showEvent will not run. Schedule the same handler showEvent uses.
        if (isVisible())
        {
            QTimer::singleShot(20, this, &TabDocument::handleRefreshRequest);
        }
        else
        {
            refreshRequested_ = true;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::showEvent()
    //-----------------------------------------------------------------------------
    void TabDocument::showEvent(QShowEvent* event)
    {
        QWidget::showEvent(event);

        if (refreshRequested_)
        {
            refreshRequested_ = false;
            QTimer::singleShot(20, this, SLOT(handleRefreshRequest()));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::clearRelatedVLNVs()
    //-----------------------------------------------------------------------------
    void TabDocument::clearRelatedVLNVs()
    {
        relatedVLNVs_.clear();
    }

    //-----------------------------------------------------------------------------
    // Function: TabDocument::handleRefreshRequest()
    // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
    //-----------------------------------------------------------------------------
    void TabDocument::handleRefreshRequest()
    {
        if (isModified())
        {
            QWidget* const owner = window() != nullptr ? window() : this;
            // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
            if (MetroMessageDialog::ShowYesNo(
                owner,
                tr("Related documents contain modifications that affect this document."
                   "Save changes and refresh?"),
                QString()) == EMessageDialogResult::Affirmative)
            {
                save();
                refresh();
            }
        }
        else
        {
            refresh();
        }
    }

}; // end of 'namespace AL_UI'
