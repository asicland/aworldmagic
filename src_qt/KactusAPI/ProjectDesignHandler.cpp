#include <KactusAPI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/AwmAppLifecycle.h>
#include <AL_Comm/Props/RepoMacroPathResolve.h>

//-----------------------------------------------------------------------------
// File: ProjectDesignHandler.cpp
//-----------------------------------------------------------------------------
// Project: AWM
// Author: H.G.P
// Date: 10.06.2024
//
// Description:
// ProjectDesignHandler is the class that implements the services to manage the IP-XACT library.
//-----------------------------------------------------------------------------
#include "ProjectDesignHandler.h"
#include "MessageMediator.h"
#include "utils.h"
#include "TagManager.h"



namespace AL_KactusAPI
{

    namespace
    {
        //! Registered getter for the Project Library singleton. Null until ModelSet registers it. Added: 18.10.2026
        LibraryInterface* (*projectLibraryGetter)() = nullptr;

        //-----
        // Function: projectLibraryOnCacheMiss()
        // Date: 18.10.2026
        // Design-cache misses call the registered getter. No stored LibraryInterface.
        //-----
        LibraryInterface* projectLibraryOnCacheMiss()
        {
            if (projectLibraryGetter == nullptr)
            {
                return nullptr;
            }

            return projectLibraryGetter();
        }

        // Changed: 04.09.2026 — Resolve $(REPO_*) via AwmProperties before document-relative join.
        QString resolveDependentAbsolutePath(QString const& documentPath, QString const& path)
        {
            QString const macroPath = AL_Comm::Props::ResolveRepoMacroFilePath(path);
            if (!macroPath.isEmpty())
            {
                return macroPath;
            }
            if (QFileInfo(path).isAbsolute())
            {
                return path;
            }
            return General::getAbsolutePath(documentPath, path);
        }
    }

    // Singleton instance.
    ProjectDesignHandler* ProjectDesignHandler::projectHandler_instance_ = nullptr;

    EWorkType ProjectDesignHandler::AL_WorkType()
    {
        return EWorkType::Design_ProjectDesign;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getInstance()
    // Date: 31.08.2026
    // Restored singleton accessor (same pattern as ProjectLibraryHandler).
    //-----------------------------------------------------------------------------
    ProjectDesignHandler* ProjectDesignHandler::getInstance()
    {
        if (projectHandler_instance_ == nullptr)
        {
            initialize(nullptr, nullptr);
        }

        return ProjectDesignHandler::projectHandler_instance_;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::initialize()
    // Changed: 18.10.2026 — Construct without a Project Library pointer.
    // Date: 31.08.2026
    // Restored singleton construction (same pattern as ProjectLibraryHandler).
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::initialize(MessageMediator* messageChannel, QObject* parent)
    {
        if (projectHandler_instance_ == nullptr)
        {
            ProjectDesignHandler::projectHandler_instance_ = new ProjectDesignHandler(messageChannel, parent);
        }
    }

    //-----
    // Function: ProjectDesignHandler::SetProjectLibraryGetter()
    // Date: 18.10.2026
    // Stores the getter used when a VLNV is missing from the design cache.
    //-----
    void ProjectDesignHandler::SetProjectLibraryGetter(LibraryInterface* (*getter)())
    {
        projectLibraryGetter = getter;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::ProjectDesignHandler()
    // Changed: 18.10.2026 — Drop prjLibInstance. Library lookup uses SetProjectLibraryGetter().
    // Changed: 31.08.2026 — Restore injected Project Library as LibraryInterface
    // (KactusAPI cannot depend on ProjectLibraryHandler).
    //-----------------------------------------------------------------------------
    ProjectDesignHandler::ProjectDesignHandler(MessageMediator* messageChannel, QObject* parent):
        LibraryInterface(parent),
        messageChannel_(messageChannel),
        loader_(messageChannel),
        documentCache_(),
        urlTester_(Utils::URL_VALIDITY_REG_EXP, this),
        validator_(QScopedPointer(new AL_KactusAPI::Validator::DocumentValidator(this))),
        treeModel_(new ProjectTreeExModel(this, this)),
        saveInProgress_(false),
        checkResults_()
    {
        // create the connections between models and library handler
        syncronizeModels();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getModel()
    // Changed: 18.10.2026 — Cache miss uses the Project Library singleton getter.
    // Changed: 24.08.2026 — Fall back to _ProjectLibrary when VLNV is not in Design
    // cache so designcfg ViewConfigurationValidator can resolve library component views.
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Document> ProjectDesignHandler::getModel(VLNV const& vlnv)
    {
        auto info = documentCache_.find(vlnv);
        if (info == documentCache_.end())
        {
            // Changed: 18.10.2026 — Singleton instead of _ProjectLibrary. contains()
            // first so a missing VLNV does not emit a library not-found log.
            // Changed: 24.08.2026 — Resolve component/bus docs from Project Library
            // (library/) when validating Project Design (designs/) documents.
            // Use contains() first so ProjectLibraryHandler does not emit a duplicate
            // "not found" error before ProjectDesignHandler shows its own message.
            LibraryInterface* projectLibrary = projectLibraryOnCacheMiss();
            if (projectLibrary != nullptr && projectLibrary->contains(vlnv))
            {
                return projectLibrary->getModel(vlnv);
            }

            showNotFoundError(vlnv);
            return QSharedPointer<AL_IPXACTModels::Document>();
        }

        // If object has not already been parsed, read it from the disk.
        if (info->document.isNull())
        {
            info->document = DocumentFileAccess::readDocument(info->path);
        }

        QSharedPointer<AL_IPXACTModels::Document> copy;
        if (info->document.isNull() == false)
        {
            copy = info->document->clone();
        }

        return copy;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getModelReadOnly()
    // Changed: 18.10.2026 — Cache miss uses the Project Library singleton getter.
    // Changed: 24.08.2026 — Fall back to _ProjectLibrary when VLNV is not in Design
    // cache (same Design + Project Library resolve path as getModel()).
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Document const> ProjectDesignHandler::getModelReadOnly(VLNV const& vlnv)
    {
        auto info = documentCache_.find(vlnv);
        if (info == documentCache_.end())
        {
            // Changed: 18.10.2026 — Singleton instead of _ProjectLibrary. contains()
            // first so a missing VLNV does not emit a library not-found log.
            // Changed: 24.08.2026 — Read-only resolve via Project Library for Design validators.
            LibraryInterface* projectLibrary = projectLibraryOnCacheMiss();
            if (projectLibrary != nullptr && projectLibrary->contains(vlnv))
            {
                return projectLibrary->getModelReadOnly(vlnv);
            }

            return QSharedPointer<AL_IPXACTModels::Document const>();
        }

        if (info->document.isNull())
        {
            info->document = DocumentFileAccess::readDocument(info->path);
        }

        return info->document;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getAllVLNVs()
    //-----------------------------------------------------------------------------
    QList<VLNV> ProjectDesignHandler::getAllVLNVs() const
    {
        return documentCache_.keys();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::containsInDesignOrProjectLibrary()
    // Changed: 18.10.2026 — Project Library side is the registered singleton.
    // Date: 24.08.2026
    // Resolves VLNV in Project Design (designs/) then injected Project Library (library/).
    //-----------------------------------------------------------------------------
    bool ProjectDesignHandler::containsInDesignOrProjectLibrary(VLNV const& vlnv) const
    {
        if (documentCache_.contains(vlnv))
        {
            return true;
        }

        // Changed: 18.10.2026 — Singleton instead of _ProjectLibrary. No getter means design cache only.
        LibraryInterface* projectLibrary = projectLibraryOnCacheMiss();
        if (projectLibrary != nullptr && projectLibrary->contains(vlnv))
        {
            return true;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::containsInDesignCache()
    // Date: 04.09.2026
    // Design-cache-only membership for flist path ownership (excludes library/ VLNVs).
    //-----------------------------------------------------------------------------
    bool ProjectDesignHandler::containsInDesignCache(VLNV const& vlnv) const
    {
        return documentCache_.contains(vlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::contains()
    // Changed: 24.08.2026 — Delegate to containsInDesignOrProjectLibrary() so Design
    // validators (ComponentInstanceValidator) accept Project Library componentRef VLNVs.
    //-----------------------------------------------------------------------------
    bool ProjectDesignHandler::contains(const VLNV& vlnv) const
    {
        return containsInDesignOrProjectLibrary(vlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getPath()
    //-----------------------------------------------------------------------------
    const QString ProjectDesignHandler::getPath(VLNV const& vlnv) const
    {
        return documentCache_.value(vlnv).path;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getDirectoryPath()
    //-----------------------------------------------------------------------------
    QString ProjectDesignHandler::getDirectoryPath(VLNV const& vlnv) const
    {
        QFileInfo pathInfo(getPath(vlnv));
        return pathInfo.absolutePath();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::writeModelToFile()
    //-----------------------------------------------------------------------------
    #if LIBRARYHANDLER_WRITEMODELTOFILE_20231206 == 1
    bool ProjectDesignHandler::writeModelToFile(QString const& path, QSharedPointer<AL_IPXACTModels::Document> model)
    {
        VLNV vlnv = model->getVlnv();
        Q_ASSERT(documentCache_.contains(vlnv) == false);

        // Create the path if it does not exist.
        if (QDir(path).exists() == false && QDir().mkpath(path) == false)
        {
    //        messageChannel_->showFailure(tr("Could not create directory \"%1\".").arg(path));
            return false;
        }

        QString filePath = path + "/" + vlnv.getName() + "." + vlnv.getVersion() + ".xml";
        if (addObject(model, filePath) == false)
        {
            return false;
        }

        treeModel_->slotAddVLNV(vlnv);

        return true;
    }
    #else
    bool ProjectDesignHandler::writeModelToFile(QString const& path, QSharedPointer<AL_IPXACTModels::Document> model)
    {
        VLNV vlnv = model->getVlnv();
        Q_ASSERT(documentCache_.contains(vlnv) == false);

        // Create the path if it does not exist.
        if (QDir(path).exists() == false && QDir().mkpath(path) == false)
        {
            messageChannel_->showFailure(tr("Could not create directory \"%1\".").arg(path));
            return false;
        }

        QString filePath = path + "/" + vlnv.getName() + "." + vlnv.getVersion() + ".xml";
        if (addObject(model, filePath) == false)
        {
            return false;
        }

        treeModel_->slotAddVLNV(vlnv);

        return true;
    }
    #endif

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::writeModelToFile()
    //-----------------------------------------------------------------------------
    bool ProjectDesignHandler::writeModelToFile(QSharedPointer<AL_IPXACTModels::Document> model)
    {
        return addObject(model, getPath(model->getVlnv()));
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::SearchForIPXactFiles()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::SearchForIPXactFiles()
    {
        if (AwmAppLifecycle::IsApplicationShuttingDown())
        {
            return;
        }

        clearCache();

        if (AwmAppLifecycle::IsApplicationShuttingDown())
        {
            return;
        }

        loadAvailableVLNVs();
        loadAvailableVerilogs();

        if (AwmAppLifecycle::IsApplicationShuttingDown())
        {
            return;
        }

        onCheckLibraryIntegrity();

        if (AwmAppLifecycle::IsApplicationShuttingDown())
        {
            return;
        }

        resetModels();

    }

    //-----
    // Function: ProjectDesignHandler::SearchForIPXactFiles(const VLNV&)
    // Changed: 17.09.2026 — Incremental folder register (no clearCache / resetModels).
    // Insert cache + tree leaves for XMLs under designs_vlnv; skip existing VLNVs.
    //-----
    void ProjectDesignHandler::SearchForIPXactFiles(const VLNV& vlnv)
    {
        if (AwmAppLifecycle::IsApplicationShuttingDown() || !vlnv.isValid())
        {
            return;
        }

        for (auto const& target : loader_.parseLibrary(vlnv))
        {
            if (AwmAppLifecycle::IsApplicationShuttingDown())
            {
                return;
            }
            if (contains(target.vlnv))
            {
                continue;
            }
            documentCache_.insert(target.vlnv, DocumentInfo(target.path));
            treeModel_->slotAddVLNV(target.vlnv);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getNeededVLNVs()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::getNeededVLNVs(VLNV const& vlnv, QList<VLNV>& list)
    {
        if (documentCache_.contains(vlnv) == false)
        {
    //        messageChannel_->showError(tr("No item with following info was found in library: \n"
    //            "Vendor: %1\n"
    //            "Library: %2\n"
    //            "Name: %3\n"
    //            "Version: %4").arg(vlnv.getVendor(), vlnv.getLibrary(), vlnv.getName(), vlnv.getVersion()));
            return;
        }

        // This document is searched so add it to the list.
        list.append(vlnv);

        for (VLNV const& dependentVLNV : getModelReadOnly(vlnv)->getDependentVLNVs())
        {
            if (list.contains(dependentVLNV) == false)
            {
                getNeededVLNVs(dependentVLNV, list);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getDependencyFiles()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::getDependencyFiles(VLNV const& vlnv, QStringList& list)
    {
        QSharedPointer<const AL_IPXACTModels::Document> document = getModelReadOnly(vlnv);

        // Get path to the IP-Xact document that is used as base for relative file paths.
        QFileInfo documentFile(getPath(vlnv));
        QDir documentDirectory(documentFile.absolutePath());

        // Convert all relative file path to an absolute to make the file accessible in the caller function.
        for (QString const& relativePath : document->getDependentFiles())
        {
            QFileInfo dependentFile(documentDirectory.absoluteFilePath(relativePath));
        
            QString path = dependentFile.canonicalFilePath();
            if (dependentFile.exists() && list.contains(path) == false)
            {
                list.append(path);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getTreeRoot()
    //-----------------------------------------------------------------------------
    LibraryItem const* ProjectDesignHandler::getTreeRoot() const
    {
        return treeModel_->getRoot();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getDocumentType()
    // Changed: 18.10.2026 — Cache miss uses the Project Library singleton getter.
    // Changed: 24.08.2026 — Fall back to _ProjectLibrary so Project Design
    // validators can resolve abstraction definitions stored in library/.
    //-----------------------------------------------------------------------------
    VLNV::IPXactType ProjectDesignHandler::getDocumentType(VLNV const& vlnv)
    {
        auto it = documentCache_.constFind(vlnv);
        if (it == documentCache_.constEnd())
        {
            // Changed: 18.10.2026 — Singleton instead of _ProjectLibrary. contains()
            // first so a missing VLNV does not emit a library not-found log.
            // Changed: 24.08.2026 — Return the Project Library document type when
            // the VLNV does not belong to the Project Design cache.
            LibraryInterface* projectLibrary = projectLibraryOnCacheMiss();
            if (projectLibrary != nullptr && projectLibrary->contains(vlnv))
            {
                return projectLibrary->getDocumentType(vlnv);
            }

            return VLNV::INVALID;
        }

        return it.key().getType();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::referenceCount()
    //-----------------------------------------------------------------------------
    int ProjectDesignHandler::referenceCount(VLNV const& vlnv) const
    {
    //    QList<VLNV> list;
    //    return hierarchyModel_->getOwners(list, vlnv);
        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getOwners()
    //-----------------------------------------------------------------------------
    int ProjectDesignHandler::getOwners(QList<VLNV>& list, VLNV const& vlnvToSearch) const
    {
    //    return hierarchyModel_->getOwners(list, vlnvToSearch);
        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getChildren()
    //-----------------------------------------------------------------------------
    int ProjectDesignHandler::getChildren(QList<VLNV>& list, VLNV const& vlnvToSearch) const
    {
        if (vlnvToSearch.isValid() == false)
        {
            return 0;
        }

    //    hierarchyModel_->getChildren(list, vlnvToSearch);
    //    return list.size();

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getDesignVLNV()
    //-----------------------------------------------------------------------------
    VLNV ProjectDesignHandler::getDesignVLNV(VLNV const& hierarchyRef)
    {
        if (getDocumentType(hierarchyRef) == VLNV::DESIGNCONFIGURATION)
        {
            QSharedPointer<const AL_IPXACTModels::DesignConfiguration> desConf = 
                getModelReadOnly(hierarchyRef).staticCast<const AL_IPXACTModels::DesignConfiguration>();

            VLNV designVLNV = desConf->getDesignRef();
            if (!documentCache_.contains(designVLNV))
            {
                showNotFoundError(designVLNV);
                return VLNV();
            }
            else if (getDocumentType(designVLNV) != VLNV::DESIGN)
            {
                showNotFoundError(designVLNV);
                return VLNV();
            }

            designVLNV.setType(VLNV::DESIGN);
            return designVLNV;
        }
        else if (getDocumentType(hierarchyRef) == VLNV::DESIGN)
        {
            return hierarchyRef;
        }
        else if (documentCache_.contains(hierarchyRef) == false)
        {
            showNotFoundError(hierarchyRef);
            return VLNV();
        }
        else
        {
    //        messageChannel_->showError(tr("VLNV: %1 was not valid hierarchical reference.").arg(hierarchyRef.toString()));
            return VLNV();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getDesign()
    // Changed: 26.11.2026 — Drop fatal Q_ASSERT; invalid hierarchy refs return null
    // after showNotFoundError so callers can recover without a Debug crash.
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Design> ProjectDesignHandler::getDesign(VLNV const& hierarchyRef)
    {
        VLNV designVlnv = getDesignVLNV(hierarchyRef);

        if (designVlnv.isValid() == false)
        {
            showNotFoundError(hierarchyRef);
            return QSharedPointer<AL_IPXACTModels::Design>();
        }   

        return getModel(designVlnv).staticCast<AL_IPXACTModels::Design>();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::isValid()
    //-----------------------------------------------------------------------------
    bool ProjectDesignHandler::isValid(VLNV const& vlnv)
    {    
        auto it = documentCache_.constFind(vlnv);
        if (it != documentCache_.cend())
        {
            return documentCache_.value(vlnv).isValid;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getModel()
    //-----------------------------------------------------------------------------
    ProjectTreeExModel* ProjectDesignHandler::getModel()
    {
        return treeModel_;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::onCheckLibraryIntegrity()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::onCheckLibraryIntegrity()
    {
    //    messageChannel_->showStatusMessage(tr("Validating items. Please wait..."));

        checkResults_.documentCount = 0;
        checkResults_.fileCount = 0;

        QVector<AL_IPXACTModels::TagData> documentTags;
        for (auto it = documentCache_.begin(); it != documentCache_.end(); ++it)
        {
            if (AwmAppLifecycle::IsApplicationShuttingDown())
            {
                return;
            }

            // TODO: Add model to cache only, if it is already previously cached.
            // Current hierarchy model forces all models to be loaded, but this should be changed.
            QSharedPointer<AL_IPXACTModels::Document> model = it->document;
            if (model.isNull())
            {
                model = DocumentFileAccess::readDocument(it->path);
                it->document = model;
            }           

            if (model.isNull() == false)
            {
                documentTags += (model->getTags());
            }

            it->isValid = validateDocument(model, it->path);
            if (it->isValid == false)
            {
                checkResults_.documentCount++;

                // Changed: 24.08.2026 — Log per-document findErrorsInDocument() details to LogFast
                // so Manual Reload shows why Project Design items failed (not only the total count).
                const VLNV& vlnv = it.key();
                const QVector<QString> errors = findErrorsInDocument(model, it->path);
                if (errors.isEmpty())
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        EWorkType::Design_ProjectDesign, ELogType::Error,
                        tr("Document %1 is invalid (no detail available).").arg(vlnv.toString()));
                }
                else
                {
                    for (QString const& err : errors)
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_ProjectDesign, ELogType::Error,
                            tr("%1: %2").arg(vlnv.toString(), err));
                    }
                }
            }
        }

        TagManager& manager = TagManager::getInstance();
        manager.setTags(documentTags);

        showIntegrityResults();

    //    messageChannel_->showStatusMessage(tr("Ready."));
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::onEditItem()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::onEditItem(VLNV const& vlnv)
    {
        if (vlnv.isValid() == false)
        {
            return;
        }

        VLNV::IPXactType documentType = getDocumentType(vlnv);

        if (documentType == VLNV::COMPONENT)
        {
            // Changed: 12.10.2026 — Window::slotOpenComponent_ProjectDesign via AwmSignal.
            emit AwmSignal::GetInst()->signalOpenComponent_ProjectDesign(vlnv);
        }

        else
        {
    //        messageChannel_->showMessage(tr("Item can not be edited."));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::onOpenDesign()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::onOpenDesign(VLNV const& vlnv, QString const& viewName)
    {
        if (documentCache_.contains(vlnv) == false)
        {
    //        messageChannel_->showError(tr("Component was not found"));
            return;
        }

        if (getDocumentType(vlnv) == VLNV::COMPONENT)
        {
             emit openDesign(vlnv, viewName);
        }
    }

#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)
    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::onOpenDesign()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::onOpenDesignEx(VLNV const& vlnv, QString const& viewName)
    {
        if (documentCache_.contains(vlnv) == false)
        {
            return;
        }

        if (getDocumentType(vlnv) == VLNV::COMPONENT)
        {
            emit openDesignEx(vlnv, viewName);
        }
    }
#endif	

    #if MEMORYDESIGNMENU_SUPPORT_20231229 == 1
    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::onOpenMemoryDesign()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::onOpenMemoryDesign(VLNV const& vlnv, QString const& activeView)
    {
        QSharedPointer<const AL_IPXACTModels::Component> component = getModelReadOnly(vlnv).dynamicCast<const AL_IPXACTModels::Component>();
        if (component.isNull())
        {
            messageChannel_->showError(tr("Component was not found"));
            return;
        }

        if (component->getHierViews().contains(activeView))
        {
            emit openMemoryDesign(vlnv, activeView);
        }
    }
    #endif // MEMORYDESIGNMENU_SUPPORT_20231229

    #if SWDESIGNMENU_SUPPORT_20231229 == 1
    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::onOpenSWDesign()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::onOpenSWDesign(VLNV const& vlnv)
    {
        QSharedPointer<const AL_IPXACTModels::Component> component = getModelReadOnly(vlnv).dynamicCast<const AL_IPXACTModels::Component>();
        if (component.isNull())
        {
            messageChannel_->showError(tr("Component was not found"));
            return;
        }

        for (QSharedPointer<AL_IPXACTModels::View> view : *component->getViews())
        {
            VLNV reference = component->getModel()->getHierRef(view->name());

            QSharedPointer<const AL_IPXACTModels::Document> document = getModelReadOnly(reference);

            if (document && document->getImplementation() == AL_IPXACTModels::KactusAttribute::SW)
            {
                emit openSWDesign(vlnv, view->name());
                return;
            }
        }
    }
    #endif // SWDESIGNMENU_SUPPORT_20231229

    #if SYSTEMMENU_SUPPORT_20231229 == 1
    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::onOpenSystemDesign()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::onOpenSystemDesign(VLNV const& vlnv)
    {
        QSharedPointer<const AL_IPXACTModels::Component> component = getModelReadOnly(vlnv).dynamicCast<const AL_IPXACTModels::Component>();
        if (component.isNull())
        {
            messageChannel_->showError(tr("Component was not found"));
            return;
        }

        QStringList systemViews = component->getSystemViewNames();
        if (!systemViews.isEmpty())
        {
            emit openSystemDesign(vlnv, systemViews.first());
        }
    }
    #endif // MEMORYDESIGNMENU_SUPPORT_20231229

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::removeObject()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::removeObject(VLNV const& vlnv)
    {
        if (vlnv.isValid() == false || documentCache_.contains(vlnv) == false)
        {
            return;
        }

        QString path = documentCache_.find(vlnv)->path;

        documentCache_.remove(vlnv);

        treeModel_->slotRemoveVLNV(vlnv);

        removeFile(path);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::removeObjects()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::removeObjects(QList<VLNV> const& vlnvList)
    {
        QStringList changedDirectories;
        for (auto const& removedItem : vlnvList)
        {
            changedDirectories.append(QFileInfo(getPath(removedItem)).absolutePath());
            removeObject(removedItem);
        }

        changedDirectories.removeDuplicates();
        loader_.clean(changedDirectories);

        QString removeMessage = QString("Deleted %1 VLNV item(s).").arg(QString::number(vlnvList.count()));

    //    messageChannel_->showMessage(removeMessage);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::beginSave()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::beginSave()
    {
        saveInProgress_ = true;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::endSave()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::endSave()
    {
        saveInProgress_ = false;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::onItemSaved()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::onItemSaved(VLNV const& vlnv)
    {
        if (vlnv.isValid() == false)
        {
            return;
        }

        VLNV savedItem = vlnv;
        savedItem.setType(getDocumentType(vlnv));

        // Replace overwritten item with new and check validity.
        QSharedPointer<AL_IPXACTModels::Document> model = getModel(vlnv);
        documentCache_.insert(vlnv, DocumentInfo(getPath(vlnv), model, validateDocument(model, getPath(vlnv))));
    
        treeModel_->slotDocumentUpdated(vlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::syncronizeModels()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::syncronizeModels()
    {
        // signals from tree model to library handler
        // Changed: 14.10.2026 — ProjectTreeExModel signals and slotResetModel use the AWM prefix.
        // Handler slots keep their names. Menu-gated signals stay inside the same macros.
        connect(treeModel_, &ProjectTreeExModel::signalOpenDesign,
            this, &ProjectDesignHandler::onOpenDesign, Qt::UniqueConnection);

    #if MEMORYDESIGNMENU_SUPPORT_20231229 == 1
        connect(treeModel_, &ProjectTreeExModel::signalOpenMemoryDesign,
            this, &ProjectDesignHandler::onOpenMemoryDesign, Qt::UniqueConnection);
    #endif // MEMORYDESIGNMENU_SUPPORT_20231229

    #if SWDESIGNMENU_SUPPORT_20231229 == 1
        connect(treeModel_, &ProjectTreeExModel::signalOpenSWDesign,
            this, &ProjectDesignHandler::onOpenSWDesign, Qt::UniqueConnection);
    #endif // SWDESIGNMENU_SUPPORT_20231229

    #if SYSTEMMENU_SUPPORT_20231229 == 1
        connect(treeModel_, &ProjectTreeExModel::signalOpenSystemDesign,
            this, &ProjectDesignHandler::onOpenSystemDesign, Qt::UniqueConnection);
    #endif // MEMORYDESIGNMENU_SUPPORT_20231229

        connect(treeModel_, &ProjectTreeExModel::signalEditItem,
            this, &ProjectDesignHandler::onEditItem, Qt::UniqueConnection);

        connect(this, &ProjectDesignHandler::resetModel,
            treeModel_, &ProjectTreeExModel::slotResetModel, Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::showNotFoundError()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::showNotFoundError(VLNV const& vlnv) const
    {
    //    messageChannel_->showError(tr("VLNV: %1 was not found in library.").arg(vlnv.toString()));
        //emit AwmSignal::GetInst()->signalLogError(tr("VLNV: %1 was not found in library.").arg(vlnv.toString()));
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::addObject()
    // Changed: 24.10.2026 — Return false when writeDocument fails and skip the
    // cache update. Save must not clear the modified flag after a failed write.
    // Log the target path so Library and Design copies of one VLNV stay distinct.
    //-----------------------------------------------------------------------------
    bool ProjectDesignHandler::addObject(QSharedPointer<AL_IPXACTModels::Document> model, QString const& filePath)
    {
        QString targetPath = filePath;

        QFileInfo pathInfo(filePath);
        if (pathInfo.isSymLink() && pathInfo.exists())
        {
            targetPath = pathInfo.symLinkTarget();
        }

        // Changed: 24.10.2026 — Propagate write failure. Do not refresh the cache
        // from a model that was not stored.
        bool const wrote = DocumentFileAccess::writeDocument(model, targetPath);
        if (!wrote)
        {
            emit AwmSignal::GetInst()->signalLogWork(
                AL_WorkType(),
                ELogType::Error,
                tr("Could not write %1 to %2").arg(model->getVlnv().toString(), targetPath));
            return false;
        }

        // Changed: 24.10.2026 — One info line for a component file. Design writes stay quiet.
        if (model->getVlnv().getType() == VLNV::COMPONENT)
        {
            emit AwmSignal::GetInst()->signalLogWork(
                AL_WorkType(),
                ELogType::Info,
                tr("Wrote %1 to %2").arg(model->getVlnv().toString(), targetPath));
        }

        TagManager::getInstance().addNewTags(model->getTags());

        documentCache_.insert(model->getVlnv(), DocumentInfo(targetPath, model->clone(), validateDocument(model, targetPath)));

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::clearCache()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::clearCache()
    {
        documentCache_.clear();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::loadAvailableVLNVs()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::loadAvailableVLNVs()
    {
    //    messageChannel_->showStatusMessage(tr("Scanning library. Please wait..."));

        // Read all items before validation.
        // Validation will check for VLNVs in the library, so they must be available before validation.    
        for (auto const& target: loader_.parseLibrary())
        {
            if (documentCache_.contains(target.vlnv))
            {
    //            messageChannel_->showMessage(tr("VLNV %1 was already found in the library").arg(
    //                target.vlnv.toString()));
            }
            else
            {
                documentCache_.insert(target.vlnv, DocumentInfo(target.path));
            }
        }
    //    messageChannel_->showStatusMessage(tr("Ready."));
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::loadAvailableVerilogs()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::loadAvailableVerilogs()
    {
    //    messageChannel_->showStatusMessage(tr("Scanning library. Please wait..."));

    //    // Read all items before validation.
    //    // Validation will check for VLNVs in the library, so they must be available before validation.
    //    for (auto const& target: loader_.parseLibrary())
    //    {
    //        if (contains(target.vlnv))
    //        {
    //            messageChannel_->showMessage(tr("VLNV %1 was already found in the library").arg(
    //                target.vlnv.toString()));
    //        }
    //        else
    //        {
    //            documentCache_.insert(target.vlnv, DocumentInfo(target.path));
    //        }
    //    }
    //    messageChannel_->showStatusMessage(tr("Ready."));
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::resetModels()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::resetModels()
    {
    //    messageChannel_->showStatusMessage(tr("Updating library view. Please wait..."));

        emit resetModel();

    //    messageChannel_->showStatusMessage(tr("Ready."));
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::showIntegrityResults()
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::showIntegrityResults() const
    {
    //    messageChannel_->showMessage(tr("========== Design integrity check complete =========="));
    //    messageChannel_->showMessage(tr("Total library object count: %1").arg(documentCache_.size()));
    //    messageChannel_->showMessage(tr("Total file count in the library: %1").arg(checkResults_.fileCount));

        // if errors were found then print the summary of error types
    //    if (checkResults_.documentCount > 0)
    //    {
    //        messageChannel_->showError(tr("Total items containing errors: %1").arg(checkResults_.documentCount));
    //    }

        emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectDesign, ELogType::Info, tr("========== Design integrity check complete =========="));
        emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectDesign, ELogType::Info, tr("Total library object count: %1").arg(documentCache_.size()));
        emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectDesign, ELogType::Info, tr("Total file count in the library: %1").arg(checkResults_.fileCount));

        // if errors were found then print the summary of error types
        if (checkResults_.documentCount > 0)
        {
            emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectDesign, ELogType::Error, tr("Total items containing errors: %1").arg(checkResults_.documentCount));
        }

    }

    //-----------------------------------------------------------------------------
    // Function: LibraryData::removeFile()
    //-----------------------------------------------------------------------------
    bool ProjectDesignHandler::removeFile(QString const& filePath) const
    {
        QFile file(filePath);
        if (file.remove() == false)
        {
    //        messageChannel_->showError(tr("File %1 could not be removed from the file system.").arg(filePath));
            return false;
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::validateDocument()
    //-----------------------------------------------------------------------------
    bool ProjectDesignHandler::validateDocument(QSharedPointer<AL_IPXACTModels::Document> document, QString const& documentPath)
    {
        if (document.isNull() || QFileInfo(documentPath).exists() == false)
        {
            return false;
        }

        bool documentValid = validator_->validate(document);

        return documentValid && validateDependentVLNVReferencences(document) &&
            validateDependentDirectories(document, documentPath) &&
            validateDependentFiles(document, documentPath);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::findErrorsInDocument()
    //-----------------------------------------------------------------------------
    QVector<QString> ProjectDesignHandler::findErrorsInDocument(QSharedPointer<AL_IPXACTModels::Document> document, QString const& path)
    {
        QVector<QString> errorList;
        if (document.isNull())
        {
            if (path.isEmpty() == false)
            {
                auto it = std::find_if(documentCache_.cbegin(), documentCache_.cend(),
                    [path](DocumentInfo const& info) { return info.path == path;  });
            
                if (it != documentCache_.cend())
                {
                    errorList.append(tr("File %1 could not be read.").arg(path));
                }
            }

            return errorList;
        }

        if (QFileInfo(path).exists() == false)
        {
            errorList.append(tr("File %1 for the document was not found.").arg(path));
        }

        validator_->findErrorsIn(document, errorList);

        findErrorsInDependentVLNVReferencences(document, errorList);

        findErrorsInDependentDirectories(document, path, errorList);

        findErrorsInDependentFiles(document, path, errorList);

        return errorList;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::getType()
    //-----------------------------------------------------------------------------
    const QString ProjectDesignHandler::getType() const
    {
        return QString("Project");
    }

    bool ProjectDesignHandler::writeProjectToFile(Project const& project, VLNV const& vlnv, QString const& directoryl)
    {
        Q_ASSERT(documentCache_.contains(vlnv) == false);

        // Create the path if it does not exist.
    //    if (QDir(path).exists() == false && QDir().mkpath(path) == false)
    //    {
    //        messageChannel_->showFailure(tr("Could not create directory \"%1\".").arg(path));
    //        return false;
    //    }

    //    QDate currentDate = QDate::currentDate();

    //    QString iniFilePath = directory + "/awm.conf";

    //    QSettings settings(iniFilePath, QSettings::IniFormat);

    //    // 데이터 저장
    //    settings.setValue("apr/valid", true);
    //    settings.setValue("version/release", pri.getVersion());
    //    settings.setValue("version/date", currentDate.toString("yyyyMMdd"));
    //    settings.setValue("owner/name", pri.getAuthor());
    //    settings.setValue("owner/description", pri.getDescription());


    //    QString filePath = path + "/" + vlnv.getName() + "." + vlnv.getVersion() + ".xml";
    //    if (addObject(model, filePath) == false)
    //    {
    //        return false;
    //    }

        treeModel_->slotAddVLNV(vlnv);

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::validateDependentVLNVReferencences()
    // Changed: 24.08.2026 — Accept dependent VLNVs present in injected Project Library.
    //-----------------------------------------------------------------------------
    bool ProjectDesignHandler::validateDependentVLNVReferencences(QSharedPointer<AL_IPXACTModels::Document> document)
    {
        for (VLNV const& vlnv : document->getDependentVLNVs())
        {
            if (containsInDesignOrProjectLibrary(vlnv) == false)
            {
               return false;
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::findErrorsInDependentVLNVReferencences()
    // Changed: 24.08.2026 — Report missing only when absent from Design and Project Library.
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::findErrorsInDependentVLNVReferencences(QSharedPointer<const AL_IPXACTModels::Document> document,
        QVector<QString>& errorList)
    {
        for (VLNV const& vlnv : document->getDependentVLNVs())
        {
            if (containsInDesignOrProjectLibrary(vlnv) == false)
            {
                errorList.append(tr("[Design] The referenced VLNV was not found in the library: %1").arg(vlnv.toString()));
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::validateDependentDirectories()
    // Changed: 04.09.2026 — Resolve $(REPO_SIM) and other $(REPO_*) before existence check.
    //-----------------------------------------------------------------------------
    bool ProjectDesignHandler::validateDependentDirectories(QSharedPointer<AL_IPXACTModels::Document> document, QString const& documentPath)
    {
        for (QString const& directoryPath : document->getDependentDirs())
        {
            QFileInfo directory(resolveDependentAbsolutePath(documentPath, directoryPath));
            if (directory.exists() == false)
            {
                return false;
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::findErrorsInDependentDirectories()
    // Changed: 04.09.2026 — Resolve $(REPO_*) so Ver1 [ProjectRoot]/[SOC]_sim paths validate.
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::findErrorsInDependentDirectories(QSharedPointer<const AL_IPXACTModels::Document> document,
        QString const& documentPath, QVector<QString>& errorList)
    {
        for (QString const& directoryPath : document->getDependentDirs())
        {
            QFileInfo directory(resolveDependentAbsolutePath(documentPath, directoryPath));
            if (directory.exists() == false)
            {
                errorList.append(tr("\tDirectory %1 was not found in the file system.").arg(directoryPath));
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectDesignHandler::validateDependentFiles()
    // Changed: 04.09.2026 — Resolve $(REPO_*) before existence check.
    //-----------------------------------------------------------------------------
    bool ProjectDesignHandler::validateDependentFiles(QSharedPointer<AL_IPXACTModels::Document> document, QString const& documentPath)
    {
        for (QString filePath : document->getDependentFiles())
        {
            int pos = 0;
            if (urlTester_.validate(filePath, pos) != QValidator::Acceptable)
            {
                filePath = resolveDependentAbsolutePath(documentPath, filePath);

                if (QFileInfo(filePath).exists() == false)
                {
                    return false;
                }
                else
                {
                    checkResults_.fileCount++;
                }
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryData::findErrorsInDependentFiles()
    // Changed: 04.09.2026 — Resolve $(REPO_*) before existence check (fixes Design/ProjectDesign log).
    //-----------------------------------------------------------------------------
    void ProjectDesignHandler::findErrorsInDependentFiles(QSharedPointer<const AL_IPXACTModels::Document> document,
        QString const& documentPath, QVector<QString>& errorList)
    {
        for (QString filePath : document->getDependentFiles())
        {
            // Check if the path is actually a URL to (external) location.
            int pos = 0;
            if (urlTester_.validate(filePath, pos) == QValidator::Acceptable)
            {
                checkResults_.fileCount++;
            }

            // The path was not URL so it must be file reference on the disk.
            else
            {
                QString const absolutePath = resolveDependentAbsolutePath(documentPath, filePath);

                if (QFileInfo(absolutePath).exists() == false)
                {
                    errorList.append(tr("File %1 was not found in the file system.").arg(filePath));
                }
            }
        }
    }

} // end of 'namespace AL_KactusAPI'
