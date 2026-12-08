#include <UI/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>

//-----------------------------------------------------------------------------
// File: DrawingBoard.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 28.3.2012
//
// Description:
// The drawing board for holding various IP-XACT documents.
//-----------------------------------------------------------------------------
#include "DrawingBoard.h"

#include <UI/Common/DesignDiagram.h>
#include <UI/Common/DesignWidget.h>
#include <UI/Widgets/TabDocument/TabDocument.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
#include <AL_Comm/Utils/OpenContainingFolder.h>
#include <AL_Comm/Utils/CopyPathToClipboard.h>
#include <AL_Comm/Props/AwmProperties.h>

namespace AL_UI
{
    namespace
    {
        //-----
        // Function: IsIpxactClipboardTab()
        // Date: 19.10.2026
        // Component, Bus, AbsDef, and HW Design tabs copy VLNV fields.
        //-----
        bool IsIpxactClipboardTab(unsigned int kind)
        {
            return kind == TabDocument::PROJECT_LIBRARY_BUS
                || kind == TabDocument::PROJECT_LIBRARY_ABSDEF
                || kind == TabDocument::GLOBAL_LIBRARY_BUS
                || kind == TabDocument::GLOBAL_LIBRARY_ABSDEF
                || kind == TabDocument::PROJECT_LIBRARY_COMPONENT
                || kind == TabDocument::GLOBAL_LIBRARY_COMPONENT
                || kind == TabDocument::PROJECT_DESIGN_COMPONENT
                || kind == TabDocument::PROJECT_DESIGN_SCHEMATIC;
        }

        // Which existing Open XML signal this tab should emit. Added: 30.10.2026
        enum class OpenXmlRoute
        {
            GlobalLibrary,
            ProjectLibrary,
            ProjectDesign
        };

        //-----
        // Function: IsHwDesignTab()
        // Date: 30.10.2026
        // HW Design tabs set the document type to "HW Design". SW Design,
        // System Design, and Diagram use the same schematic kind.
        //-----
        bool IsHwDesignTab(TabDocument const* document)
        {
            return document->getTitle().contains(QStringLiteral("[HW Design]"));
        }

        //-----
        // Function: OpenXmlRouteFor()
        // Date: 30.10.2026
        // Picks the library or design signal the tree menus already emit.
        //-----
        OpenXmlRoute OpenXmlRouteFor(TabDocument* document, bool hwDesign)
        {
            unsigned int const kind = document->getWhatWindowIsThis();
            bool const globalLibrary = kind == TabDocument::GLOBAL_LIBRARY_COMPONENT
                || kind == TabDocument::GLOBAL_LIBRARY_BUS
                || kind == TabDocument::GLOBAL_LIBRARY_ABSDEF;
            if (globalLibrary)
            {
                return OpenXmlRoute::GlobalLibrary;
            }

            // Library-backed design-tree components must not use the design slot. Added: 30.10.2026
            bool const projectDesign = hwDesign || kind == TabDocument::PROJECT_DESIGN_COMPONENT;
            if (projectDesign && !document->OpenXmlUsesProjectLibrary())
            {
                return OpenXmlRoute::ProjectDesign;
            }

            return OpenXmlRoute::ProjectLibrary;
        }

        //-----
        // Function: RequestOpenXml()
        // Date: 30.10.2026
        // Forwards xmlKind and the internal/external choice. Path lookup stays
        // in the library and design slots.
        //-----
        void RequestOpenXml(OpenXmlRoute route, VLNV const& vlnv, int xmlKind, bool openExternally)
        {
            if (route == OpenXmlRoute::GlobalLibrary)
            {
                AwmSignal2::GetInst()->signalGlobalLibraryRequestOpenXml(vlnv, xmlKind, openExternally);
            }
            else if (route == OpenXmlRoute::ProjectDesign)
            {
                AwmSignal2::GetInst()->signalProjectDesignRequestOpenXml(vlnv, xmlKind, openExternally);
            }
            else
            {
                AwmSignal2::GetInst()->signalProjectLibraryRequestOpenXml(vlnv, xmlKind, openExternally);
            }
        }
    }


    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::DrawingBoard()
    //-----------------------------------------------------------------------------
    DrawingBoard::DrawingBoard(QWidget* parent) : QTabWidget(parent)
    {
        connect(this, SIGNAL(tabCloseRequested(int)), this, SLOT(closeAndRemoveDocument(int)), Qt::UniqueConnection);

        // Changed: 15.10.2026 — Every board hears a save, including tear-off hosts.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsTabDocumentSaved,
            this, &DrawingBoard::slotDocumentSaved, Qt::UniqueConnection);

        tabBar()->installEventFilter(this);

        // In your main window or application initialization
        QString tabBarStyle = R"(
            QTabBar::tab {
                background: #f0f0f0;
                color: #333333;
                border: 1px solid #c0c0c0;
                border-bottom: 1px solid #c0c0c0;
                padding: 6px 12px;
                margin-left: 1px;
                margin-right: 1px;
                margin-top: 3px;
                margin-bottom: 0px;
                border-top-left-radius: 8px;
                border-top-right-radius: 8px;
                border-bottom-left-radius: 2px;
                border-bottom-right-radius: 2px;
                min-width: 60px;
                font-weight: 500;
            }
            QTabBar::tab:selected {
                background: white;
                color: #000000;
                border-left: 1px solid #222222;
                border-right: 1px solid #222222;
                border-top: 1px solid #222222;
                font-weight: 600;
            }
            QTabBar::tab:hover:!selected {
                background: #e8e8e8;
                color: #0066cc;
            }
        )";
        this->setStyleSheet(tabBarStyle);
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::addAndOpenDocument()
    //-----------------------------------------------------------------------------
    void DrawingBoard::addAndOpenDocument(TabDocument* doc)
    {    
        // Open in unlocked mode by default only if the version is draft.
    #if PROTECTION_ENABLE_20231229 == 0
        doc->setProtection(doc->getDocumentVLNV().getVersion() != "draft");
    #else
        doc->setProtection(false);
    #endif
        
        // Changed: 14.10.2026 — TabDocument signal is signalContentChanged.
        connect(doc, &TabDocument::signalContentChanged, this, &DrawingBoard::slotTabDocumentContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — TabDocument signal is signalModifiedChanged.
        // slotTabDocumentModifiedChanged already uses the slot prefix.
        connect(doc, &TabDocument::signalModifiedChanged, this,&DrawingBoard::slotTabDocumentModifiedChanged, Qt::UniqueConnection);
        // Changed: 15.10.2026 — Save is AwmSignal2::signalWindowsTabDocumentSaved, connected in the constructor.
        // Changed: 14.10.2026 — documentSaved and titleChanged use the signal prefix.
        // The DrawingBoard receivers use the slot prefix.
        connect(doc, &TabDocument::signalTitleChanged, this, &DrawingBoard::slotDocumentTitleChanged, Qt::UniqueConnection);


        if (doc->getEditProvider() != 0)
        {
            connect(doc->getEditProvider().data(), SIGNAL(editStateChanged()), this, SIGNAL(documentEditStateChanged()));
        }

        // Changed: 05.10.2026 — Schematic kind is PROJECT_SCHEMATIC; text logs use IsTextEditor().
        if (doc->getWhatWindowIsThis() == TabDocument::PROJECT_DESIGN_SCHEMATIC)
        {
            QString doc_vendor = doc->getDocumentVLNV().getVendor();
            QString doc_library = doc->getDocumentVLNV().getLibrary();
            QString doc_name = doc->getDocumentVLNV().getName();
            QString doc_version = doc->getDocumentVLNV().getVersion();

            //emit inputMessage("open design " + doc_vendor + " " + doc_library + " " + doc_name + " " + doc_version);
            //emit noticeMessage("[ SYSTEM ] | Open | Design (Schematic) opened.");
            emit AwmSignal::GetInst()->signalLogApp("open design " + doc_vendor + " " + doc_library + " " + doc_name + " " + doc_version);
        }

        else if (doc->IsTextEditor())
        {
            QString doc_file = doc->getDocumentName();

            //emit inputMessage("open file " + doc_file);
            //emit noticeMessage("[ SYSTEM ] | Open | File opened.");
            emit AwmSignal::GetInst()->signalLogApp("open file " + doc_file);
        }

        addTab(doc, doc->getTitle());
        setCurrentWidget(doc);
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::addAndOpenDocument_Console()
    //-----------------------------------------------------------------------------
    void DrawingBoard::addAndOpenDocument_Console(TabDocument* doc)
    {
        // Open in unlocked mode by default only if the version is draft.
    #if PROTECTION_ENABLE_20231229 == 0
        doc->setProtection(doc->getDocumentVLNV().getVersion() != "draft");
    #else
        doc->setProtection(false);
    #endif

        //connect(doc, SIGNAL(inputMessage(QString const&)), this, SIGNAL(inputMessage(QString const&)), Qt::UniqueConnection);
        //connect(doc, SIGNAL(noticeMessage(QString const&)), this, SIGNAL(noticeMessage(QString const&)), Qt::UniqueConnection);
        //connect(doc, SIGNAL(errorMessage(QString const&)), this, SIGNAL(errorMessage(QString const&)), Qt::UniqueConnection);
        //connect(doc, SIGNAL(undefinedMessage(QString const&)), this, SIGNAL(undefinedMessage(QString const&)), Qt::UniqueConnection);
        
        // Changed: 14.10.2026 — Forward TabDocument::signalContentChanged. documentContentChanged stays on DrawingBoard.
        connect(doc, &TabDocument::signalContentChanged, this, &DrawingBoard::documentContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Forward TabDocument::signalModifiedChanged.
        // documentModifiedChanged stays on DrawingBoard.
        connect(doc, &TabDocument::signalModifiedChanged, this,
            &DrawingBoard::documentModifiedChanged, Qt::UniqueConnection);
        // Changed: 15.10.2026 — Save is AwmSignal2::signalWindowsTabDocumentSaved, connected in the constructor.
        // Changed: 14.10.2026 — Pointer-to-member connects for the renamed save and title signals.
        connect(doc, &TabDocument::signalTitleChanged, this,
            &DrawingBoard::slotDocumentTitleChanged, Qt::UniqueConnection);

        if (doc->getEditProvider() != 0)
        {
            connect(doc->getEditProvider().data(), SIGNAL(editStateChanged()), this, SIGNAL(documentEditStateChanged()));
        }

        if (doc->getSupportedWindows() == TabDocument::VENDOREXTENSIONWINDOW)
        {
            //emit noticeMessage("[ SYSTEM ] | Open | Vendor Extension opened.");
            emit AwmSignal::GetInst()->signalLogNotice("DrawingBoard,Vendor Extension opened.");
        }

        addTab(doc, doc->getTitle());
        setCurrentWidget(doc);
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::applySettings()
    //-----------------------------------------------------------------------------
    void DrawingBoard::applySettings()
    {
        QSettings settings;

        // Apply the settings to the open documents.
        for (int i = 0; i < count(); ++i)
        {
            TabDocument* doc = static_cast<TabDocument*>(widget(i));
            Q_ASSERT(doc != 0);

            doc->applySettings(settings);
        }
    }

    void DrawingBoard::gotoLineCurrentTextDocument(int lineNum)
    {
        TabDocument* doc = static_cast<TabDocument*>(currentWidget());

        // Changed: 05.10.2026 — Goto-line applies to every text-editor kind.
        if (doc->IsTextEditor())
        {
            doc->gotoLineTextDocument(lineNum);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::saveCurrentDocument()
    // Changed: 24.10.2026 — Log File Saved only when save() returns true.
    // A failed write was still reported as saved.
    //-----------------------------------------------------------------------------
    void DrawingBoard::saveCurrentDocument()
    {
        TabDocument* doc = static_cast<TabDocument*>(currentWidget());

        if (doc != 0 && shouldSave(doc) && doc->save())
        {
            //QString resultText = "[ SYSTEM ] | Save | File Saved";
            //emit noticeMessage(resultText);
            emit AwmSignal::GetInst()->signalLogNotice("DrawingBoard,File Saved");
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::saveCurrentDocumentAs()
    //-----------------------------------------------------------------------------
    void DrawingBoard::saveCurrentDocumentAs()
    {
        TabDocument* doc = static_cast<TabDocument*>(currentWidget());

        if (doc != 0 && shouldSave(doc) && doc->saveAs())
        {
            doc->refresh();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::saveAll()
    // Changed: 24.10.2026 — Log All files Saved only when every save() returns true.
    //-----------------------------------------------------------------------------
    void DrawingBoard::saveAll()
    {
        // Go through all documents and save those that have been modified.
        // False when any modified document fails to write. Added: 24.10.2026
        bool saved = true;
        for (int i = 0; i < count(); ++i)
        {
            TabDocument* doc = static_cast<TabDocument*>(widget(i));

            if (doc != 0 && doc->isModified())
            {
                if (!shouldSave(doc))
                {
                    return;
                }

                if (!doc->save())
                {
                    saved = false;
                }
            }
        }

        // Changed: 24.10.2026 — A failed document write must not report that every file was saved.
        if (saved)
        {
            //QString resultText = "[ SYSTEM ] | Save All | All files Saved";
            //emit noticeMessage(resultText);
            emit AwmSignal::GetInst()->signalLogNotice("DrawingBoard,All files Saved");
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::printCurrentDocument()
    //-----------------------------------------------------------------------------
    void DrawingBoard::printCurrentDocument()
    {
        TabDocument* doc = static_cast<TabDocument*>(currentWidget());
        Q_ASSERT(doc != 0);

        doc->print();
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::exportCurrentDocumentAsImage()
    //-----------------------------------------------------------------------------
    void DrawingBoard::exportCurrentDocumentAsImage()
    {
        TabDocument* document = static_cast<TabDocument*>(currentWidget());
        if (document)
        {
            bool exportSucceeds = document->exportImage();
            QString documentTitle = document->getTitle();
            if (exportSucceeds)
            {
                //emit noticeMessage(QStringLiteral("Image export complete for ") + documentTitle);
                emit AwmSignal::GetInst()->signalLogNotice(QStringLiteral("Image export complete for ") + documentTitle);
            }
            else
            {
                //emit errorMessage(QStringLiteral("Failed to export image of ") + documentTitle);
                emit AwmSignal::GetInst()->signalLogNotice(QStringLiteral("Failed to export image of ") + documentTitle);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::refreshCurrentDocument()
    // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
    //-----------------------------------------------------------------------------
    void DrawingBoard::refreshCurrentDocument()
    {
        TabDocument* doc = static_cast<TabDocument*>(currentWidget());

        if (doc == 0)
        {
            return;
        }

        if (doc->isModified())
        {
            QVector<QString> errorList;
            bool documentIsValid = doc->validate(errorList);

            QString warningText = tr("The document has been modified. Save changes before refresh?");

            if (!documentIsValid)
            {
                QString errorText = tr("%1 error(s) located within the document.").arg(QString::number(errorList.size()));
                warningText.append("\n" + errorText);
            }

            QString bodyText;
            if (!documentIsValid)
            {
                bodyText = QStringLiteral("* ") + QStringList(errorList.toList()).join("\n* ");
            }

            QWidget* const owner = window() != nullptr ? window() : this;
            // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox (details in body).
            if (MetroMessageDialog::ShowYesNo(owner, warningText, bodyText) == EMessageDialogResult::Affirmative)
            {
                doc->save();
            }
        }

        doc->refresh();
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::closeAndRemoveDocument()
    // Changed: 14.09.2026 — Metro ShowYesNoCancel, not QMessageBox.
    //-----------------------------------------------------------------------------
    void DrawingBoard::closeAndRemoveDocument(int index)
    {	
        Q_ASSERT(widget(index) != 0);
        TabDocument* document = static_cast<TabDocument*>(widget(index));

        // If the document has been modified, ask a confirmation from the user.
        if (document->isModified())
        {
            QWidget* const owner = window() != nullptr ? window() : this;
            EMessageDialogResult const choice = MetroMessageDialog::ShowYesNoCancel(
                owner,
                tr("Do you want to save changes to %1?").arg(document->getDocumentName()),
                tr("Yes saves the document. No discards changes. Cancel keeps it open."));
            if (choice == EMessageDialogResult::Affirmative)
            {
                if (!document->save())
                {
                    return;
                }
            }
            else if (choice == EMessageDialogResult::FirstAuxiliary)
            {
                // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
                document->slotSetModified(false);
            }
            else
            {
                return;
            }
        }

        // Changed: 05.10.2026 — Schematic kind is PROJECT_SCHEMATIC; text logs use IsTextEditor().
        if (document->getWhatWindowIsThis() == TabDocument::PROJECT_DESIGN_SCHEMATIC)
        {
            QString doc_vendor = document->getDocumentVLNV().getVendor();
            QString doc_library = document->getDocumentVLNV().getLibrary();
            QString doc_name = document->getDocumentVLNV().getName();
            QString doc_version = document->getDocumentVLNV().getVersion();

            //emit inputMessage("close design " + doc_vendor + " " + doc_library + " " + doc_name + " " + doc_version);
            //emit noticeMessage("[ SYSTEM ] | Close | Design (Schematic) closed.");
            emit AwmSignal::GetInst()->signalLogNotice("close design " + doc_vendor + " " + doc_library + " " + doc_name + " " + doc_version);
        }

        else if (document->IsTextEditor())
        {
            QString doc_file = document->getDocumentName();

            //emit inputMessage("close file " + doc_file);
            //emit noticeMessage("[ SYSTEM ] | Close | File closed.");
            emit AwmSignal::GetInst()->signalLogNotice("close file " + doc_file);
        }

        if (AL_UI::DesignWidget* designWidget = dynamic_cast<AL_UI::DesignWidget*>(document))
        {
            if (AL_UI::DesignDiagram* diagram = designWidget->getDiagram())
            {
                diagram->blockSignals(true);
            }
        }

        // Deleting a document will automatically remove the associated tab from this widget.
        // Using removeTab() triggers showEvent() in the next tab before deleted() 
        // triggers MainWindow::onClearItemSelection. This wrong order of triggers would cause the instance 
        // details editor in design editor to appear empty for a previously selected component.
        bool wasBlocked = signalsBlocked();
        blockSignals(true);
        delete document;
        document = 0;
        blockSignals(wasBlocked);

        if (count() == 0)
        {
            emit lastDocumentClosed();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::closeAndRemoveDocument_Console()
    // Changed: 14.09.2026 — Metro ShowYesNoCancel, not QMessageBox.
    //-----------------------------------------------------------------------------
    void DrawingBoard::closeAndRemoveDocument_Console(int index)
    {
        Q_ASSERT(widget(index) != 0);
        TabDocument* document = static_cast<TabDocument*>(widget(index));

        // If the document has been modified, ask a confirmation from the user.
        if (document->isModified())
        {
            QWidget* const owner = window() != nullptr ? window() : this;
            EMessageDialogResult const choice = MetroMessageDialog::ShowYesNoCancel(
                owner,
                tr("Do you want to save changes to %1?").arg(document->getDocumentName()),
                tr("Yes saves the document. No discards changes. Cancel keeps it open."));
            if (choice == EMessageDialogResult::Affirmative)
            {
                if (!document->save())
                {
                    return;
                }
            }
            else if (choice == EMessageDialogResult::FirstAuxiliary)
            {
                // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
                document->slotSetModified(false);
            }
            else
            {
                return;
            }
        }

        if (AL_UI::DesignWidget* designWidget = dynamic_cast<AL_UI::DesignWidget*>(document))
        {
            if (AL_UI::DesignDiagram* diagram = designWidget->getDiagram())
            {
                diagram->blockSignals(true);
            }
        }

        // Deleting a document will automatically remove the associated tab from this widget.
        // Using removeTab() triggers showEvent() in the next tab before deleted()
        // triggers MainWindow::onClearItemSelection. This wrong order of triggers would cause the instance
        // details editor in design editor to appear empty for a previously selected component.
        bool wasBlocked = signalsBlocked();
        blockSignals(true);
        delete document;
        document = 0;
        blockSignals(wasBlocked);

        if (count() == 0)
        {
            emit lastDocumentClosed();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::CloseAll()
    // Changed: 18.09.2026 — Close Welcome like any other tab.
    // Changed: 09.09.2026 — Return false when Cancel/save-fail leaves a tab open.
    // Changed: 15.09.2026 — Keep Welcome tab open; detect cancel via countBefore
    // (skipping WELCOME breaks the old i == count() assumption).
    //-----------------------------------------------------------------------------
    bool DrawingBoard::CloseAll()
    {
        int tabCount = count();
        for (int i = 0; i < tabCount; ++i)
        {
            if (AL_UI::DesignWidget* designWidget = dynamic_cast<AL_UI::DesignWidget*>(widget(i)))
            {
                if (AL_UI::DesignDiagram* diagram = designWidget->getDiagram())
                {
                    diagram->blockSignals(true);
                }
            }
        }

        bool wasBlocked = signalsBlocked();
        blockSignals(true);

        for (int i = count() - 1; i >= 0; --i)
        {
            int countBefore = count();
            closeAndRemoveDocument(i);

            if (count() == countBefore)
            {
                blockSignals(wasBlocked);
                return false;
            }
        }

        blockSignals(wasBlocked);
        return true;
    }

    //-----
    // Function: DrawingBoard::CloseDocumentsByVlnv()
    // Date: 10.09.2026
    // Close tabs whose identifying VLNV is in vlnvList. Discard dirty state so
    // G-Lib delete does not prompt to save a document that is about to be removed.
    //-----
    void DrawingBoard::CloseDocumentsByVlnv(QList<VLNV> const& vlnvList)
    {
        if (vlnvList.isEmpty())
        {
            return;
        }

        for (int i = count() - 1; i >= 0; --i)
        {
            TabDocument* document = dynamic_cast<TabDocument*>(widget(i));
            if (document == nullptr)
            {
                continue;
            }

            if (!vlnvList.contains(document->getIdentifyingVLNV()))
            {
                continue;
            }

            // Changed: 10.09.2026 — Skip save prompt; the VLNV is being deleted.
            if (document->isModified())
            {
                // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
                document->slotSetModified(false);
            }

            closeAndRemoveDocument(i);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::eventFilter()
    //-----------------------------------------------------------------------------
    bool DrawingBoard::event(QEvent* event)
    {
        if (event->type() == QEvent::KeyPress)
        {
            QKeyEvent* keyEvent = static_cast<QKeyEvent*>(event);

            if (keyEvent->modifiers() == Qt::ControlModifier)
            {
                if (keyEvent->key() == Qt::Key_Tab)
                {
                    int nextPage = (currentIndex() + 1) % count();
                    setCurrentIndex(nextPage);
                    return true;
                }
                else if (keyEvent->key() == Qt::Key_W)
                {
                    if (currentIndex() >= 0 && currentIndex() < count())
                    {
                        emit tabCloseRequested(currentIndex());
                    }

                    return true;
                }
            }
        }

        return QTabWidget::event(event);
    }

    //-----
    // Function: DrawingBoard::AddCopyToClipboardMenu()
    // Changed: 06.11.2026 — Project Path copies the open project root after Folder Path.
    // Changed: 30.10.2026 — IP-XACT tabs also get Open XML under Copy to Clipboard.
    // Date: 19.10.2026
    // Adds the path or VLNV submenu under Close All Tabs.
    //-----
    void DrawingBoard::AddCopyToClipboardMenu(QMenu& contextMenu, TabDocument* document)
    {
        if (document == nullptr)
        {
            return;
        }

        if (document->IsTextEditor())
        {
            // Text-editor document name is the file path. Added: 19.10.2026
            QString const filePath = document->getDocumentName();
            if (filePath.isEmpty())
            {
                return;
            }

            contextMenu.addSeparator();
            QMenu* copyMenu = contextMenu.addMenu(tr("Copy to Clipboard"));

            QAction* fullPathAction = copyMenu->addAction(tr("Full Path"));
            connect(fullPathAction, &QAction::triggered, this, [filePath]() {
                AL_Comm::Utils::CopyPathToClipboard(
                    filePath,
                    AL_Comm::Utils::ClipboardPathKind::FullPath);
            });

            QAction* fileNameAction = copyMenu->addAction(tr("File Name"));
            connect(fileNameAction, &QAction::triggered, this, [filePath]() {
                AL_Comm::Utils::CopyPathToClipboard(
                    filePath,
                    AL_Comm::Utils::ClipboardPathKind::FileName);
            });

            QAction* relativePathAction = copyMenu->addAction(tr("Relative Path"));
            connect(relativePathAction, &QAction::triggered, this, [filePath]() {
                AwmProperties* props = AwmProperties::Inst();
                if (props == nullptr)
                {
                    return;
                }

                // Project root used only for Relative Path. Added: 19.10.2026
                QSharedPointer<AL_Comm::Props::Project::Default const> const projectRoot = props->Project_Default();
                if (projectRoot.isNull())
                {
                    return;
                }

                AL_Comm::Utils::CopyPathToClipboard(
                    filePath,
                    AL_Comm::Utils::ClipboardPathKind::RelativePath,
                    projectRoot->Dir());
            });

            QAction* folderPathAction = copyMenu->addAction(tr("Folder Path"));
            connect(folderPathAction, &QAction::triggered, this, [filePath]() {
                AL_Comm::Utils::CopyPathToClipboard(
                    filePath,
                    AL_Comm::Utils::ClipboardPathKind::FolderPath);
            });

            // Changed: 06.11.2026 — Project Path copies the open project directory.
            QAction* projectPathAction = copyMenu->addAction(tr("Project Path"));
            connect(projectPathAction, &QAction::triggered, this, []() {
                AL_Comm::Utils::CopyProjectPathToClipboard();
            });
        }
        else if (IsIpxactClipboardTab(document->getWhatWindowIsThis()))
        {
            // Tab title VLNV. HW Design uses the design document, not the parent component. Added: 19.10.2026
            VLNV const vlnv = document->getIdentifyingVLNV();
            if (!vlnv.isValid())
            {
                return;
            }

            QString const xmlPath = document->DocumentXmlPath();
            contextMenu.addSeparator();
            QMenu* copyMenu = contextMenu.addMenu(tr("Copy to Clipboard"));

            QAction* vlnvAction = copyMenu->addAction(tr("VLNV"));
            connect(vlnvAction, &QAction::triggered, this, [vlnv, xmlPath]() {
                AL_Comm::Utils::CopyVlnvFieldToClipboard(vlnv, xmlPath, QStringLiteral("vlnv"));
            });

            QAction* nameAction = copyMenu->addAction(tr("Name"));
            connect(nameAction, &QAction::triggered, this, [vlnv, xmlPath]() {
                AL_Comm::Utils::CopyVlnvFieldToClipboard(vlnv, xmlPath, QStringLiteral("name"));
            });

            QAction* xmlPathAction = copyMenu->addAction(tr("XML Path"));
            connect(xmlPathAction, &QAction::triggered, this, [vlnv, xmlPath]() {
                AL_Comm::Utils::CopyVlnvFieldToClipboard(vlnv, xmlPath, QStringLiteral("xmlPath"));
            });

            QAction* folderPathAction = copyMenu->addAction(tr("Folder Path"));
            connect(folderPathAction, &QAction::triggered, this, [vlnv, xmlPath]() {
                AL_Comm::Utils::CopyVlnvFieldToClipboard(vlnv, xmlPath, QStringLiteral("folderPath"));
            });

            // Changed: 06.11.2026 — Project Path copies the open project directory.
            QAction* projectPathAction = copyMenu->addAction(tr("Project Path"));
            connect(projectPathAction, &QAction::triggered, this, []() {
                AL_Comm::Utils::CopyProjectPathToClipboard();
            });

            // Changed: 30.10.2026 — Open XML sits under Copy to Clipboard for this tab.
            AddOpenXmlMenu(contextMenu, document);
        }
    }

    //-----
    // Function: DrawingBoard::AddOpenXmlMenu()
    // Date: 30.10.2026
    // Builds the Open XML submenu and emits the existing open-xml signals.
    //-----
    void DrawingBoard::AddOpenXmlMenu(QMenu& contextMenu, TabDocument* document)
    {
        if (document == nullptr)
        {
            return;
        }

        // HW Design is a schematic tab. Other IP-XACT editors use the document file only. Added: 30.10.2026
        bool const hwDesign = IsHwDesignTab(document);
        unsigned int const kind = document->getWhatWindowIsThis();
        bool const libraryEditor = kind == TabDocument::PROJECT_LIBRARY_BUS
            || kind == TabDocument::PROJECT_LIBRARY_ABSDEF
            || kind == TabDocument::GLOBAL_LIBRARY_BUS
            || kind == TabDocument::GLOBAL_LIBRARY_ABSDEF
            || kind == TabDocument::PROJECT_LIBRARY_COMPONENT
            || kind == TabDocument::GLOBAL_LIBRARY_COMPONENT
            || kind == TabDocument::PROJECT_DESIGN_COMPONENT;
        if (!hwDesign && !libraryEditor)
        {
            return;
        }

        // Design tree Open XML uses the component VLNV, not the design document. Added: 30.10.2026
        VLNV const vlnv = (hwDesign || kind == TabDocument::PROJECT_DESIGN_COMPONENT)
            ? document->getDocumentVLNV()
            : document->getIdentifyingVLNV();
        if (!vlnv.isValid())
        {
            return;
        }

        // xmlKind values shared with AwmSignal2 Open XML signals. Added: 30.10.2026
        constexpr int xmlKindDocument = 0;
        constexpr int xmlKindDesign = 1;
        constexpr int xmlKindDesignCfg = 2;

        OpenXmlRoute const route = OpenXmlRouteFor(document, hwDesign);
        QMenu* openXmlMenu = contextMenu.addMenu(tr("Open XML"));

        auto addItem = [&](QString const& text, int xmlKind, bool openExternally) {
            QAction* action = openXmlMenu->addAction(text);
            connect(action, &QAction::triggered, this, [route, vlnv, xmlKind, openExternally]() {
                RequestOpenXml(route, vlnv, xmlKind, openExternally);
            });
        };

        if (hwDesign)
        {
            addItem(tr("Open XML (.xml)"), xmlKindDocument, false);
            addItem(tr("Open XML (.design.xml)"), xmlKindDesign, false);
            addItem(tr("Open XML (.designcfg.xml)"), xmlKindDesignCfg, false);
            openXmlMenu->addSeparator();
            addItem(tr("Open XML (.xml) Externally"), xmlKindDocument, true);
            addItem(tr("Open XML (.design.xml) Externally"), xmlKindDesign, true);
            addItem(tr("Open XML (.designcfg.xml) Externally"), xmlKindDesignCfg, true);
        }
        else
        {
            addItem(tr("Open XML (.xml)"), xmlKindDocument, false);
            addItem(tr("Open XML (.xml) Externally"), xmlKindDocument, true);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::eventFilter()
    // Changed: 05.10.2026 — Bus and AbsDef tabs use the library containing-folder signal for their kind.
    // Changed: 05.10.2026 — Project Design component tabs use signalProjectDesignRequestOpenContainingFolder.
    // Changed: 05.10.2026 — Component and Bus tabs open the VLNV folder through
    // the Global Library or Project Library containing-folder signal.
    // Changed: 05.10.2026 — Resolve the right-clicked tab from globalPos so the
    // text-editor Open Containing Folder item is not skipped.
    // Changed: 05.10.2026 — Text-editor tabs also offer Open Containing Folder.
    // Changed: 19.10.2026 — Close All Tabs is followed by Copy to Clipboard.
    //-----------------------------------------------------------------------------
    bool DrawingBoard::eventFilter(QObject* target, QEvent* event)
    {
        if (target == tabBar() && event->type() == QEvent::ContextMenu)
        {
            QContextMenuEvent* menuEvent = static_cast<QContextMenuEvent*>(event);
        
            QMenu contextMenu;

            // Changed: 05.10.2026 — BUS and ABSDEF kinds share the Component library signals.
            // Changed: 05.10.2026 — PROJECT_DESIGN_COMPONENT emits the Project Design containing-folder signal.
            // Changed: 05.10.2026 — Component and IO (Bus/AbsDef) send the VLNV to the
            // library containing-folder signal. Text editors still pass the file path.
            // Changed: 05.10.2026 — Open Containing Folder for every text-editor kind.
            // Changed: 05.10.2026 — Map the click into the tab bar, then fall back to pos().
            // Changed: 05.10.2026 — Right-clicked text editor tab opens its containing folder.
            int tabIndex = tabBar()->tabAt(tabBar()->mapFromGlobal(menuEvent->globalPos()));
            if (tabIndex < 0)
            {
                tabIndex = tabBar()->tabAt(menuEvent->pos());
            }
            // Right-clicked document, kept for the clipboard menu below Close All Tabs. Added: 19.10.2026
            TabDocument* clickedDocument = nullptr;
            if (tabIndex >= 0)
            {
                clickedDocument = static_cast<TabDocument*>(widget(tabIndex));
                if (clickedDocument != nullptr && clickedDocument->IsTextEditor())
                {
                    QString const filePath = clickedDocument->getDocumentName();
                    if (!filePath.isEmpty())
                    {
                        QAction* openFolderAction = contextMenu.addAction(tr("Open Containing Folder"));
                        connect(openFolderAction, &QAction::triggered, this, [filePath]() {
                            AL_Comm::Utils::OpenContainingFolder(filePath);
                        });
                    }
                }
                else if (clickedDocument != nullptr)
                {
                    unsigned int const kind = clickedDocument->getWhatWindowIsThis();
                    bool const globalLibrary = (kind == TabDocument::GLOBAL_LIBRARY_COMPONENT)
                        || (kind == TabDocument::GLOBAL_LIBRARY_BUS)
                        || (kind == TabDocument::GLOBAL_LIBRARY_ABSDEF);
                    bool const projectLibrary = (kind == TabDocument::PROJECT_LIBRARY_COMPONENT)
                        || (kind == TabDocument::PROJECT_LIBRARY_BUS)
                        || (kind == TabDocument::PROJECT_LIBRARY_ABSDEF);
                    bool const projectDesign = (kind == TabDocument::PROJECT_DESIGN_COMPONENT);
                    VLNV const vlnv = clickedDocument->getDocumentVLNV();
                    if ((globalLibrary || projectLibrary || projectDesign) && vlnv.isValid())
                    {
                        QAction* openFolderAction = contextMenu.addAction(tr("Open Containing Folder"));
                        connect(openFolderAction, &QAction::triggered, this, [vlnv, globalLibrary, projectDesign]() {
                            if (globalLibrary)
                            {
                                emit AwmSignal2::GetInst()->signalGlobalLibraryRequestOpenContainingFolder(vlnv);
                            }
                            else if (projectDesign)
                            {
                                emit AwmSignal2::GetInst()->signalProjectDesignRequestOpenContainingFolder(vlnv);
                            }
                            else
                            {
                                emit AwmSignal2::GetInst()->signalProjectLibraryRequestOpenContainingFolder(vlnv);
                            }
                        });
                    }
                }
            }

            contextMenu.addAction(tr("Close All Tabs"), this, SLOT(CloseAll()));
            // Changed: 19.10.2026 — Separator and Copy to Clipboard sit under Close All Tabs.
            AddCopyToClipboardMenu(contextMenu, clickedDocument);
            contextMenu.exec(menuEvent->globalPos());
            return true;
        }

        return QTabWidget::eventFilter(target, event);
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::slotDocumentTitleChanged()
    // Changed: 14.10.2026 — Renamed from onDocumentTitleChanged. AWM slot prefix.
    // Changed: 14.10.2026 — Apply the title on the QTabWidget that currently
    // contains the page. signalTitleChanged stays connected to the board that opened
    // the document, so indexOf on this board is -1 after tear-off.
    //-----------------------------------------------------------------------------
    void DrawingBoard::slotDocumentTitleChanged(TabDocument* document, QString const& newTitle)
    {
        if (document == nullptr)
        {
            return;
        }

        // Changed: 14.10.2026 — Walk parents to the tab widget that owns the page
        // after MoveTabByIndex. The page parent is the internal QStackedWidget.
        QWidget* ancestor = document->parentWidget();
        while (ancestor != nullptr)
        {
            auto* tabs = qobject_cast<QTabWidget*>(ancestor);
            if (tabs != nullptr)
            {
                const int index = tabs->indexOf(document);
                if (index >= 0)
                {
                    tabs->setTabText(index, newTitle);
                    return;
                }
            }

            ancestor = ancestor->parentWidget();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::slotDocumentSaved()
    // Changed: 15.10.2026 — AwmSignal2 passes QWidget*. Refresh related tabs on this board only.
    // Changed: 14.10.2026 — Renamed from onDocumentSaved. AWM slot prefix.
    //-----------------------------------------------------------------------------
    void DrawingBoard::slotDocumentSaved(QWidget* document)
    {
        // Changed: 15.10.2026 — The broadcast argument is QWidget*. Ignore anything that is not a tab document.
        TabDocument* doc = qobject_cast<TabDocument*>(document);
        if (doc == nullptr)
        {
            return;
        }

        VLNV savedVLNV = doc->getDocumentVLNV();

        int documentCount =  count();
        for (int i = 0; i < documentCount; i++)
        {
            TabDocument* otherDoc = static_cast<TabDocument*>(widget(i));

            if (otherDoc != doc && otherDoc->getRelatedVLNVs().contains(savedVLNV))
            {
                otherDoc->requestRefresh();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DrawingBoard::shouldSave()
    // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox (error list in body).
    //-----------------------------------------------------------------------------
    bool DrawingBoard::shouldSave(TabDocument* doc)
    {
        bool save = true;
        QVector<QString> errorList;

        if (!doc->validate(errorList))
        {
            QWidget* const owner = window() != nullptr ? window() : this;
            QString const bodyText = tr("The document contained the following error(s):\n* ")
                + QStringList(errorList.toList()).join("\n* ");
            // Changed: 14.09.2026 — Metro ShowYesNo; former QMessageBox details are the body.
            save = (MetroMessageDialog::ShowYesNo(
                owner,
                tr("Document %1 contained %2 error(s). The document can be saved but "
                "may not be opened with other IP-XACT tools. Continue save?").arg(doc->getDocumentName(),
                QString::number(errorList.size())),
                bodyText) == EMessageDialogResult::Affirmative);
        }

        return save;
    }


    void DrawingBoard::slotTabDocumentContentChanged()
    {
        emit  this->documentContentChanged();
    }

    void DrawingBoard::slotTabDocumentModifiedChanged(bool bflag)
    {
        emit  this->documentModifiedChanged(bflag);
    }

}; // end of 'namespace AL_UI'