//-----------------------------------------------------------------------------
// File: AWMWidget.cpp
//-----------------------------------------------------------------------------
// Project: AWM
// Author: H.G.P
// Date: 04.06.2024
//
// Description:
// Widget for Project & IP-XACT library widgets.
//-----------------------------------------------------------------------------
#include <AL_MainWindow/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>

#include <UI/LibraryErrorModel.h>
#include <UI/LibraryItemSelectionFactory.h>
#include <UI/Dialogs/newObjectDialog/NewObjectDialog.h>
#include <UI/Dialogs/ObjectSelectionDialog/ObjectSelectionListItem.h>
#include <UI/Dialogs/ObjectRemoveDialog/ObjectRemoveDialog.h>
#include <UI/FPGATreeWidget/FPGATreeWidget.h>
#include <UI/HWDesign/HWComponentItem.h>

#include <AL_Factory/Mvvm.h>
#include <AWorldMagicAPI/ProjectLibraryTreeModel.h>

#include "AWMWidget.h"

namespace AL_MainWindow
{

    //-----------------------------------------------------------------------------
    // Function: AWMWidget::AWMWidget()
    //-----------------------------------------------------------------------------
    AWMWidget::AWMWidget(QSharedPointer<AL_Interface::ModelMain> modelMain, 
                         AL_KactusAPI::ProjectDesignHandler* project,
                         AL_AwmApi::ProjectLibraryHandler* projectLibrary,
                         AL_AwmApi::FPGAHandler* fpga,
                         AL_KactusAPI::GlobalLibraryHandler* library,
                         QWidget *parent): QWidget(parent),
        _ProjectDesignHandler(project),
        _ProjectLibraryHandler(projectLibrary),
        fpgaHandler_(fpga),
        libraryHandler_(library),
        //projectExporter_(libraryHandler_, this, this),
        //projectImporter_(libraryHandler_, this, this),
        itemExporter_(libraryHandler_, this, this),
        _ProjectDesignWidget_(AL_Factory::Mvvm::ProjectDesign(modelMain, this)), 
        _ProjectLibraryTreeWidget(AL_Factory::Mvvm::ProjectLibraryTree(modelMain, this)), 
        _ProjectFileWidget(AL_Factory::Mvvm::ProjectFile(modelMain, this)),
        //fpgaTreeWidget_(new AL_UI::FPGATreeWidget(fpgaHandler_, fpgaHandler_->getModel(), this)),
        libraryTreeWidget_(AL_Factory::Mvvm::GlobalLibraryTree(modelMain, this)), // new GlobalLibraryTree(libraryHandler_, libraryHandler_->getTreeModel(), this)),
        previewWidget_(new AL_UI::ComponentPreviewBox(projectLibrary, this)),
        integrityWidget_(nullptr),
        hidePreview_(false),
        _PackageTabs(new QTabWidget(this))
    {

        connect(_ProjectDesignHandler, SIGNAL(itemSelected(const VLNV&)),
            this, SLOT(setComponent_Design(const VLNV&)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — signalPreviewSelected. setComponent is overloaded;
        // bind the library-interface and VLNV overload.
        connect(this, &AWMWidget::signalPreviewSelected, previewWidget_,
            static_cast<void (AL_UI::ComponentPreviewBox::*)(AL_KactusAPI::LibraryInterface*, VLNV const&)>(
                &AL_UI::ComponentPreviewBox::setComponent),
            Qt::UniqueConnection);


        auto projectTreeModel = _ProjectDesignHandler->getModel();

        // Changed: 14.10.2026 — Model signal names stay. Receivers are AWMWidget signals.
        connect(projectTreeModel, &AL_KactusAPI::ProjectTreeExModel::signalErrorMessage,
            this, &AWMWidget::signalErrorMessage, Qt::UniqueConnection);
        connect(projectTreeModel, &AL_KactusAPI::ProjectTreeExModel::signalNoticeMessage,
            this, &AWMWidget::signalNoticeMessage, Qt::UniqueConnection);

        // Changed: 14.10.2026 — ProjectTreeExModel::showErrors stays. Receiver is an AWMWidget slot.
        connect(projectTreeModel, &AL_KactusAPI::ProjectTreeExModel::signalShowErrors,
            this, &AWMWidget::slotShowErrors, Qt::UniqueConnection);

#if DELETEMENU_SUPPORT_20231229 == 1
        // Changed: 14.10.2026 — removeVLNV exists only when the delete menu macro is on.
        connect(projectTreeModel, &AL_KactusAPI::ProjectTreeExModel::signalRemoveVLNV,
            this, &AWMWidget::slotRemoveVLNV, Qt::UniqueConnection);
#endif // DELETEMENU_SUPPORT_20231229

        // Changed: 14.10.2026 — ProjectTreeExModel does not declare these signals, so the
        // old string connects never bound. Left commented so SIGNAL() does not keep the old names.
        // connect(projectTreeModel, &AL_KactusAPI::ProjectTreeExModel::signalCreateBus, this, &AWMWidget::slotCreateNewItem, Qt::UniqueConnection);
        // connect(projectTreeModel, &AL_KactusAPI::ProjectTreeExModel::signalCreateComDef, this, &AWMWidget::slotCreateNewItem, Qt::UniqueConnection);
        // connect(projectTreeModel, &AL_KactusAPI::ProjectTreeExModel::signalCreateApiDef, this, &AWMWidget::slotCreateNewItem, Qt::UniqueConnection);
        // connect(projectTreeModel, &AL_KactusAPI::ProjectTreeExModel::signalCreateComponent, this, &AWMWidget::slotCreateNewItem, Qt::UniqueConnection);
        // connect(projectTreeModel, &AL_KactusAPI::ProjectTreeExModel::signalCreateDesign, this, &AWMWidget::slotCreateDesign, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Model signals stay. Receivers are AWMWidget signals.
        // These ProjectTreeExModel signals exist only when the menu macros are on.
#if SWDESIGNMENU_SUPPORT_20231229 == 1
        connect(projectTreeModel, &AL_KactusAPI::ProjectTreeExModel::signalCreateSWDesign,
            this, &AWMWidget::signalCreateSWDesign, Qt::UniqueConnection);
#endif // SWDESIGNMENU_SUPPORT_20231229
#if SYSTEMDESIGNMENU_SUPPORT_20231229 == 1
        connect(projectTreeModel, &AL_KactusAPI::ProjectTreeExModel::signalCreateSystemDesign,
            this, &AWMWidget::signalCreateSystemDesign, Qt::UniqueConnection);
#endif // SYSTEMDESIGNMENU_SUPPORT_20231229

    //    connect(_ProjectLibraryTreeWidget, SIGNAL(itemSelected(const VLNV&)),
    //        projectLibraryHandler_, SIGNAL(itemSelected(const VLNV&)), Qt::UniqueConnection);

        //connect(_ProjectLibraryTreeWidget, SIGNAL(itemSelected(const VLNV&)),
          //  projectLibraryHandler_, SIGNAL(itemSelected(const VLNV&)), Qt::UniqueConnection);

        //connect(_ProjectLibraryTreeWidget, SIGNAL(copyVLNV(const VLNV&)),
          //  projectLibraryHandler_, SIGNAL(copyVLNV(const VLNV&)), Qt::UniqueConnection);

    //    connect(projectLibraryHandler_, SIGNAL(itemSelected(const VLNV&)),
    //        previewWidget_, SLOT(setComponent(const VLNV&)), Qt::UniqueConnection);

        connect(_ProjectLibraryHandler, SIGNAL(itemSelected(const VLNV&)),
            this, SLOT(setComponent_ProjectLibrary(const VLNV&)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — signalPreviewSelected. setComponent is overloaded;
        // bind the library-interface and VLNV overload.
        connect(this, &AWMWidget::signalPreviewSelected, previewWidget_,
            static_cast<void (AL_UI::ComponentPreviewBox::*)(AL_KactusAPI::LibraryInterface*, VLNV const&)>(
                &AL_UI::ComponentPreviewBox::setComponent),
            Qt::UniqueConnection);



        //connect(libraryTreeWidget_, SIGNAL(createNewBus()), this, &AWMWidget::signalCreateNewBus, Qt::UniqueConnection);
        //connect(libraryTreeWidget_, SIGNAL(createNewHWComponent()), this, &AWMWidget::signalCreateNewHWComponent, Qt::UniqueConnection);

        //connect(libraryTreeWidget_, SIGNAL(itemSelected(const VLNV&)),
          //  libraryHandler_, SIGNAL(itemSelected(const VLNV&)), Qt::UniqueConnection);

        //connect(libraryTreeWidget_, SIGNAL(changeDesignProtection(bool const&)),
          //  libraryHandler_, SIGNAL(changeDesignProtection(bool const&)), Qt::UniqueConnection);

        connect(libraryHandler_, SIGNAL(itemSelected(const VLNV&)),
            previewWidget_, SLOT(setComponent(const VLNV&)), Qt::UniqueConnection);

        connect(libraryHandler_, SIGNAL(itemSelected(const VLNV&)),
            this, SLOT(setComponent_Library(const VLNV&)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — signalPreviewSelected. setComponent is overloaded;
        // bind the library-interface and VLNV overload.
        connect(this, &AWMWidget::signalPreviewSelected, previewWidget_,
            static_cast<void (AL_UI::ComponentPreviewBox::*)(AL_KactusAPI::LibraryInterface*, VLNV const&)>(
                &AL_UI::ComponentPreviewBox::setComponent),
            Qt::UniqueConnection);


        auto projectLibraryTreeModel = _ProjectLibraryHandler->getTreeModel();

        // Changed: 14.10.2026 — Model signal names stay. Receivers are AWMWidget signals.
        connect(projectLibraryTreeModel, &AL_AwmApi::ProjectLibraryTreeModel::signalErrorMessage,
            this, &AWMWidget::signalErrorMessage, Qt::UniqueConnection);
        connect(projectLibraryTreeModel, &AL_AwmApi::ProjectLibraryTreeModel::signalNoticeMessage,
            this, &AWMWidget::signalNoticeMessage, Qt::UniqueConnection);

        // Changed: 14.10.2026 — Model signal names stay. Receivers are AWMWidget slots.
        connect(projectLibraryTreeModel, &AL_AwmApi::ProjectLibraryTreeModel::signalShowErrors,
            this, &AWMWidget::slotShowErrors, Qt::UniqueConnection);
        connect(projectLibraryTreeModel, &AL_AwmApi::ProjectLibraryTreeModel::signalRemoveVLNV,
            this, &AWMWidget::slotRemoveVLNV, Qt::UniqueConnection);


        auto treeModel = libraryHandler_->getTreeModel();

        // Changed: 14.10.2026 — Model signal names stay. Receivers are AWMWidget signals.
        connect(treeModel, &AL_KactusAPI::LibraryTreeModel::signalErrorMessage,
            this, &AWMWidget::signalErrorMessage, Qt::UniqueConnection);
        connect(treeModel, &AL_KactusAPI::LibraryTreeModel::signalNoticeMessage,
            this, &AWMWidget::signalNoticeMessage, Qt::UniqueConnection);

        // Changed: 14.10.2026 — LibraryTreeModel signal names stay. Receivers are AWMWidget slots.
        connect(treeModel, &AL_KactusAPI::LibraryTreeModel::signalShowErrors,
            this, &AWMWidget::slotShowErrors, Qt::UniqueConnection);
        connect(treeModel, &AL_KactusAPI::LibraryTreeModel::signalCreateBus,
            this, &AWMWidget::slotCreateNewItem, Qt::UniqueConnection);
        connect(treeModel, &AL_KactusAPI::LibraryTreeModel::signalCreateComDef,
            this, &AWMWidget::slotCreateNewItem, Qt::UniqueConnection);
        connect(treeModel, &AL_KactusAPI::LibraryTreeModel::signalCreateApiDef,
            this, &AWMWidget::slotCreateNewItem, Qt::UniqueConnection);
        connect(treeModel, &AL_KactusAPI::LibraryTreeModel::signalCreateComponent,
            this, &AWMWidget::slotCreateNewItem, Qt::UniqueConnection);
        // Changed: 14.10.2026 — LibraryTreeModel signal uses the signal prefix.
        connect(treeModel, &AL_KactusAPI::LibraryTreeModel::signalCreateAbsDef,
            this, &AWMWidget::onCreateAbsDef_Library, Qt::UniqueConnection);
        connect(treeModel, &AL_KactusAPI::LibraryTreeModel::signalCreateDesign,
            this, &AWMWidget::slotCreateDesign, Qt::UniqueConnection);

        // Changed: 14.10.2026 — Model signals stay. Receivers are AWMWidget signals.
        connect(treeModel, &AL_KactusAPI::LibraryTreeModel::signalCreateSWDesign,
            this, &AWMWidget::signalCreateSWDesign, Qt::UniqueConnection);
        connect(treeModel, &AL_KactusAPI::LibraryTreeModel::signalCreateSystemDesign,
            this, &AWMWidget::signalCreateSystemDesign, Qt::UniqueConnection);

        // Changed: 14.10.2026 — LibraryTreeModel::removeVLNV stays. Receiver is an AWMWidget slot.
        connect(treeModel, &AL_KactusAPI::LibraryTreeModel::signalRemoveVLNV,
            this, &AWMWidget::slotRemoveVLNV, Qt::UniqueConnection);
        // Changed: 14.10.2026 — LibraryTreeModel signal uses the signal prefix.
        connect(treeModel, &AL_KactusAPI::LibraryTreeModel::signalExportItems,
            &itemExporter_, &AL_UI::ItemExporter::onExportItems, Qt::UniqueConnection);
    
        // Changed: 14.10.2026 — ItemExporter signal names stay. Receivers are AWMWidget signals.
        connect(&itemExporter_, &AL_UI::ItemExporter::noticeMessage,
            this, &AWMWidget::signalNoticeMessage, Qt::UniqueConnection);
        connect(&itemExporter_, &AL_UI::ItemExporter::errorMessage,
            this, &AWMWidget::signalErrorMessage, Qt::UniqueConnection);
        connect(&itemExporter_, &AL_UI::ItemExporter::projectSearch,
            this, &AWMWidget::signalProjectSearch, Qt::UniqueConnection);

        //connect(&projectImporter_, SIGNAL(inputMessage(QString const&)), this, &AWMWidget::signalInputMessage);
        //connect(&projectImporter_, SIGNAL(noticeMessage(QString const&)), this, &AWMWidget::signalNoticeMessage);
        //connect(&projectImporter_, SIGNAL(errorMessage(QString const&)), this, &AWMWidget::signalErrorMessage);
        //connect(&projectImporter_, SIGNAL(undefinedMessage(QString const&)), this, &AWMWidget::signalUndefinedMessage);
        //connect(&projectImporter_, SIGNAL(projectSearch()), this, &AWMWidget::signalProjectSearch, Qt::UniqueConnection);

        //connect(&projectExporter_, SIGNAL(inputMessage(QString const&)), this, &AWMWidget::signalInputMessage);
        //connect(&projectExporter_, SIGNAL(noticeMessage(QString const&)), this, &AWMWidget::signalNoticeMessage);
        //connect(&projectExporter_, SIGNAL(errorMessage(QString const&)), this, &AWMWidget::signalErrorMessage);
        //connect(&projectExporter_, SIGNAL(undefinedMessage(QString const&)), this, &AWMWidget::signalUndefinedMessage);

        setupLayout();


        connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramNotifyUserComponentSelected, this, &AWMWidget::slotDesignDiagramNotifyUserComponentSelected);
    } 

    //-----------------------------------------------------------------------------
    // Function: AWMWidget::getLibraryHandler()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::GlobalLibraryHandler* AWMWidget::getLibraryHandler() const
    {
        return libraryHandler_;
    }
    
    //-----------------------------------------------------------------------------
    // Function: AWMWidget::slotShowErrors()
    // Changed: 14.10.2026 — Renamed from onShowErrors. AWM slot prefix.
    //-----------------------------------------------------------------------------
    void AWMWidget::slotShowErrors(VLNV const& vlnv)
    {
        if (vlnv.isValid() == false || libraryHandler_->contains(vlnv) == false)
        {
            return;
        }

        QSharedPointer<AL_IPXACTModels::Document> document = libraryHandler_->getModel(vlnv);

        // Show error list in a dialog.
        AL_UI::TableViewDialog* dialog = new AL_UI::TableViewDialog(this);
        dialog->setWindowTitle(tr("Errors in %1").arg(vlnv.toString()));
        dialog->setDescription(tr("<b>Integrity check</b><br>The following errors were found."));
        dialog->resize(700, 350);

        AL_UI::LibraryErrorModel* model = new AL_UI::LibraryErrorModel(dialog);
        model->addErrors(libraryHandler_->findErrorsInDocument(document, libraryHandler_->getPath(vlnv)), vlnv.toString());

        dialog->show();

        dialog->setModel(model);

        connect(dialog, SIGNAL(finished(int)), dialog, SLOT(deleteLater()));
    }

    //-----------------------------------------------------------------------------
    // Function: AWMWidget::slotCreateNewItem()
    // Changed: 14.10.2026 — Renamed from onCreateNewItem. AWM slot prefix.
    //-----------------------------------------------------------------------------
    void AWMWidget::slotCreateNewItem(VLNV const& vlnv)
    {
        VLNV::IPXactType documentType = vlnv.getType();

        bool showAttributes = (documentType == VLNV::COMPONENT);
        AL_UI::NewObjectDialog newDesignDialog(libraryHandler_, vlnv.getType(), showAttributes, this);

        if (libraryHandler_->contains(vlnv) && libraryHandler_->getDocumentType(vlnv) == VLNV::COMPONENT)
        {
            QSharedPointer<const AL_IPXACTModels::Document> document = libraryHandler_->getModelReadOnly(vlnv);
            QSharedPointer<const AL_IPXACTModels::Component> component = document.staticCast<const AL_IPXACTModels::Component>();

            AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier = component->getHierarchy();
            AL_IPXACTModels::KactusAttribute::Firmness firmness = component->getFirmness();
            QVector<AL_IPXACTModels::TagData> tags = component->getTags();

            newDesignDialog.setKactusAttributes(prodHier, firmness, tags);
        }

        newDesignDialog.setVLNV(vlnv);

        if (documentType == VLNV::ABSTRACTIONDEFINITION || documentType == VLNV::BUSDEFINITION)
        {
            newDesignDialog.setWindowTitle("New Bus");
        }
        else if (documentType == VLNV::COMPONENT)
        {
            newDesignDialog.setWindowTitle("New Component");
        }
        else if (documentType == VLNV::APIDEFINITION)
        {
            newDesignDialog.setWindowTitle(tr("New API Definition"));
        }
        else if (documentType == VLNV::COMDEFINITION)
        {
            newDesignDialog.setWindowTitle(tr("New COM Definition"));
        }

        newDesignDialog.exec();

        if (newDesignDialog.result() == QDialog::Rejected)
        {
            return;
        }

        VLNV newVlnv = newDesignDialog.getVLNV();
        QString directory = newDesignDialog.getPath();

        // create an object of correct type
        if (documentType == VLNV::ABSTRACTIONDEFINITION || documentType == VLNV::BUSDEFINITION)
        {
            // Changed: 14.10.2026 — Emit the renamed AWMWidget signal.
            emit signalCreateBus(newVlnv, directory);
        }
        else if (documentType == VLNV::COMPONENT)
        {
            // Changed: 14.10.2026 — Emit the renamed AWMWidget signal.
            emit signalCreateComponent(newDesignDialog.getProductHierarchy(), newDesignDialog.getFirmness(),
                newDesignDialog.getTags(), newVlnv, directory);
        }
        else if (documentType == VLNV::APIDEFINITION)
        {
            // Changed: 14.10.2026 — Emit the renamed AWMWidget signal.
            emit signalCreateApiDef(newVlnv, directory);
        }
        else if (documentType == VLNV::COMDEFINITION)
        {
            // Changed: 14.10.2026 — Emit the renamed AWMWidget signal.
            emit signalCreateComDef(newVlnv, directory);
        }
        else
        {
            // Changed: 14.10.2026 — Emit the renamed AWMWidget signal.
            emit signalNoticeMessage(tr("The item type is not supported"));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AWMWidget::onCreateAbsDef_ProjectLibrary()
    //-----------------------------------------------------------------------------
    void AWMWidget::onCreateAbsDef_ProjectLibrary(VLNV const& busDefVLNV)
    {
        if (busDefVLNV.isValid() == false)
        {
            return;
        }

        Q_ASSERT(_ProjectLibraryHandler->getDocumentType(busDefVLNV) == VLNV::BUSDEFINITION);
        Q_ASSERT(_ProjectLibraryHandler->contains(busDefVLNV));

        QFileInfo busDefInfo(_ProjectLibraryHandler->getPath(busDefVLNV));
        QString directory = busDefInfo.absolutePath();

        // Changed: 14.10.2026 — Emit the renamed AWMWidget signal.
        emit signalCreateAbsDef(busDefVLNV, directory);
    }

    //-----------------------------------------------------------------------------
    // Function: AWMWidget::onCreateAbsDef_Library()
    //-----------------------------------------------------------------------------
    void AWMWidget::onCreateAbsDef_Library(VLNV const& busDefVLNV)
    {
        if (busDefVLNV.isValid() == false)
        {
            return;
        }

        Q_ASSERT(libraryHandler_->getDocumentType(busDefVLNV) == VLNV::BUSDEFINITION);
        Q_ASSERT(libraryHandler_->contains(busDefVLNV));

        QFileInfo busDefInfo(libraryHandler_->getPath(busDefVLNV));
        QString directory = busDefInfo.absolutePath();

        // Changed: 14.10.2026 — Emit the renamed AWMWidget signal.
        emit signalCreateAbsDef(busDefVLNV, directory);
    }

    //-----------------------------------------------------------------------------
    // Function: AWMWidget::slotCreateDesign()
    // Changed: 14.10.2026 — Renamed from onCreateDesign. AWM slot prefix.
    //-----------------------------------------------------------------------------
    void AWMWidget::slotCreateDesign(VLNV const& vlnv)
    {
        // Changed: 14.10.2026 — Emit the renamed AWMWidget signal.
        emit signalCreateDesignForExistingComponent(vlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: AWMWidget::onGenerateIntegrityReport()
    //-----------------------------------------------------------------------------
    void AWMWidget::onGenerateIntegrityReport()
    {
        if (!integrityWidget_)
         {
             integrityWidget_ = new AL_UI::TableViewDialog(this);
             integrityWidget_->setWindowTitle(tr("Library Integrity Report"));
             integrityWidget_->setDescription(tr("<b>Integrity check</b><br>The following errors were found."));
             integrityWidget_->resize(1000, 800);

             AL_UI::LibraryErrorModel* model = new AL_UI::LibraryErrorModel(integrityWidget_);

             for (auto const& vlnv : libraryHandler_->getAllVLNVs())
             {
                 if (libraryHandler_->isValid(vlnv) == false)
                 {
                     model->addErrors(libraryHandler_->findErrorsInDocument(libraryHandler_->getModel(vlnv), libraryHandler_->getPath(vlnv)), vlnv.toString());
                 }
             }

             integrityWidget_->setModel(model);

             integrityWidget_->show();

             connect(integrityWidget_, SIGNAL(finished(int)), this, SLOT(onCloseIntegrityReport()));
         }

         integrityWidget_->raise();
    }
    //-----------------------------------------------------------------------------
    // Function: AWMWidget::closeIntegrityReport()
    //-----------------------------------------------------------------------------
    void AWMWidget::onCloseIntegrityReport()
    {
          integrityWidget_->deleteLater();
          integrityWidget_ = 0;
    }

    //-----------------------------------------------------------------------------
    // Function: AWMWidget::slotRemoveVLNV()
    // Changed: 14.10.2026 — Renamed from onRemoveVLNV. AWM slot prefix.
    //-----------------------------------------------------------------------------
    void AWMWidget::slotRemoveVLNV(const QList<VLNV> vlnvs)
    {
        // create the dialog to select which items to remove
        AL_UI::ObjectRemoveDialog removeDialog(this);
        AL_UI::LibraryItemSelectionFactory::constructItemsForSelectionDialog(libraryHandler_, &removeDialog, vlnvs);

        if (removeDialog.exec() == QDialog::Rejected)
        {
            return;
        }

        QList<VLNV> removedVLNVs;
        QStringList removedFilePaths;
        for (AL_UI::ObjectSelectionListItem const* removedItem : removeDialog.getSelectedItems())
        {
            if (removedItem->getType() == AL_UI::ObjectSelectionListItem::VLNVOJBECT)
            {
                removedVLNVs.append(removedItem->getVLNV());
            }
            else if (removedItem->getType() == AL_UI::ObjectSelectionListItem::FILE)
            {
                QFileInfo fileInfo(removedItem->getPath());
                if (fileInfo.exists())
                {
                    removedFilePaths.append(removedItem->getPath());
                }
            }
        }

        libraryHandler_->removeObjects(removedVLNVs);

        for (auto const& path : removedFilePaths)
        {
            QFile file(path);
            if (file.remove() == false)
            {
    //           emit signalErrorMessage(tr("File %1 could not be removed from the file system.").arg(path));
            }
        }
    }

    void AWMWidget::onChangeProject()
    {
        QString companyPath = AwmProperties::Inst()->Project_Default()->Dir();
        QDir companyDirectory(companyPath);
        QString companyName = companyDirectory.dirName(); // 디렉토리명
    }
        
    void AWMWidget::onImportProject_Console(QString const& fileDest, QString const& filePath, QString const& fileName)
    {
        //projectImporter_.requestImportProject(fileDest, filePath, fileName);
    }

    void AWMWidget::onExportProject_Console(QString const& fileDest, QString const& filePath, QString const& fileName)
    {
        //projectExporter_.requestExportProject(fileDest, filePath, fileName);
    }

    void AWMWidget::setComponent_Design(const VLNV& vlnv)
    {
    //    emit signalPreviewSelected(project_, vlnv);
        previewWidget_->setComponent(_ProjectDesignHandler, vlnv);
    }

    void AWMWidget::setComponent_ProjectLibrary(const VLNV& vlnv)
    {
    //    emit signalPreviewSelected(projectLibraryHandler_, vlnv);
        previewWidget_->setComponent(_ProjectLibraryHandler, vlnv);
    }

    void AWMWidget::setComponent_Library(const VLNV& vlnv)
    {
    //    emit signalPreviewSelected(libraryHandler_, vlnv);
        previewWidget_->setComponent(libraryHandler_, vlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: AWMWidget::setupLayout()
    //-----------------------------------------------------------------------------
    // Apply modern styling to both tab widgets

    void AWMWidget::setupLayout()
    {
        QString companyPath = AwmProperties::Inst()->Project_Default()->Dir();
        QFileInfo fileInfo(companyPath);
        QString projectName = fileInfo.baseName();
        QString packageTabStyle = R"(
            QTabWidget::pane {
                border: 1px solid #c0c0c0;
                background: white;
                top: -1px;
            }
    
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
    
            QTabBar::tab:first {
                margin-left: 10;
            }
    
            QTabBar::tab:last {
                margin-right: 0;
            }
        )";

        _PackageTabs->addTab(_ProjectDesignWidget_.get(), tr("Prj-Design"));
        _PackageTabs->addTab(_ProjectLibraryTreeWidget.get(), tr("Prj-Lib"));
        _PackageTabs->addTab(_ProjectFileWidget.get(), tr("Prj-File"));
        //_PackageTabs->addTab(fpgaTreeWidget_, tr("Project Bin"));
        _PackageTabs->addTab(libraryTreeWidget_.get(), tr("G-Lib"));
        _PackageTabs->setStyleSheet(packageTabStyle);
        _PackageTabs->setContentsMargins(0, 0, 0, 0);

        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowActivateProjectDesignTab,
            this, &AWMWidget::slotWindowActivateProjectDesignTab, Qt::UniqueConnection);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowActivateProjectLibraryTab,
            this, &AWMWidget::slotWindowActivateProjectLibraryTab, Qt::UniqueConnection);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowActivateProjectFileTab,
            this, &AWMWidget::slotWindowActivateProjectFileTab, Qt::UniqueConnection);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowActivateGlobalLibraryTab,
            this, &AWMWidget::slotWindowActivateGlobalLibraryTab, Qt::UniqueConnection);

        //QWidget* previewGroup = new QWidget(this);
        //auto previewLayout = new QGridLayout(previewGroup);
        //QLabel* previewLabel = new QLabel(tr("Preview"), this);
        //previewLayout->addWidget(previewLabel, 0, 0, 1, 1);
        //previewLayout->addWidget(previewWidget_, 1, 0, 1, 2);
        //previewLayout->setContentsMargins(4, 0, 4, 0);

        QSplitter* viewSplit = new QSplitter(this);
        viewSplit->setOrientation(Qt::Vertical);
        viewSplit->addWidget(_PackageTabs);
        //viewSplit->addWidget(libraryGroup);
        viewSplit->addWidget(previewWidget_);
        viewSplit->setStretchFactor(0, 4);
        viewSplit->setContentsMargins(2, 0, 0, 0);

        QSplitterHandle* handle = viewSplit->handle(1);
        QVBoxLayout* handleLayout = new QVBoxLayout(handle);
        handleLayout->setSpacing(0);
        handleLayout->setContentsMargins(2, 0, 0, 0);

        /*QFrame* line = new QFrame(handle);
        line->setLineWidth(2);
        line->setMidLineWidth(2);
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        handleLayout->addWidget(line);*/

        viewSplit->setHandleWidth(10);

        auto containerLayout = new QVBoxLayout(this);
        containerLayout->addWidget(viewSplit, 1);
        containerLayout->setSpacing(0);
        containerLayout->setContentsMargins(0, 0, 0, 0);
    }

    void AWMWidget::slotDesignDiagramNotifyUserComponentSelected(QObject* diagram, QObject* componentItem)
    {
        AL_UI::ComponentItem* component = (AL_UI::ComponentItem*)componentItem;
        VLNV componentVLNV = component->componentModel()->getVlnv();
        //this->selectComponent(componentVLNV);
        
        if (componentVLNV.isValid()) {
        
            if (_ProjectDesignHandler->contains(componentVLNV)) {
                _PackageTabs->setCurrentIndex(0);
            }
            else if (_ProjectLibraryHandler->contains(componentVLNV)) {
                _PackageTabs->setCurrentIndex(1);
            }

            previewWidget_->setComponent(componentVLNV);
        
        }
        
    }

    void AWMWidget::slotWindowActivateProjectDesignTab()
    {
        _PackageTabs->setCurrentIndex(0);
        _ProjectDesignWidget_->setFocus(Qt::OtherFocusReason);
    }

    void AWMWidget::slotWindowActivateProjectLibraryTab()
    {
        _PackageTabs->setCurrentIndex(1);
        _ProjectLibraryTreeWidget->setFocus(Qt::OtherFocusReason);
    }

    void AWMWidget::slotWindowActivateProjectFileTab()
    {
        _PackageTabs->setCurrentIndex(2);
        _ProjectFileWidget->setFocus(Qt::OtherFocusReason);
    }

    void AWMWidget::slotWindowActivateGlobalLibraryTab()
    {
        _PackageTabs->setCurrentIndex(3);
        libraryTreeWidget_->setFocus(Qt::OtherFocusReason);
    }

}; // end of 'namespace AL_UI'