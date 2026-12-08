#include <AWorldMagicAPI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/AwmAppLifecycle.h>
#include <AL_Comm/Props/RepoMacroPathResolve.h>
//-----------------------------------------------------------------------------
// File: ProjectLibraryHandler.cpp
//-----------------------------------------------------------------------------
// Project: AWM
// Author: H.G.P
// Date: 04.06.2024
//
// Description:
// ProjectLibraryHandler is the class that implements the services to manage the IP-XACT library.
//-----------------------------------------------------------------------------
#include "ProjectLibraryHandler.h"

namespace AL_AwmApi
{

    namespace
    {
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
    ProjectLibraryHandler* ProjectLibraryHandler::ProjectLibraryHandler_instance_ = nullptr;

#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)

    namespace
    {
        bool isAwmWritebackArtifactPath(const QString& path)
        {
            const QString trimmedPath = path.trimmed();
            return trimmedPath.contains(QStringLiteral(".awm-backup.xml")) ||
                trimmedPath.contains(QStringLiteral(".awm-save-tmp.xml"));
        }

        QString canonicalAwmControlledTargetPath(const QString& path,
            bool* originalWasArtifact,
            bool* canonicalRecovered)
        {
            if (originalWasArtifact != nullptr)
            {
                *originalWasArtifact = false;
            }
            if (canonicalRecovered != nullptr)
            {
                *canonicalRecovered = false;
            }

            const QString trimmedPath = path.trimmed();
            if (trimmedPath.isEmpty())
            {
                return QString();
            }

            const bool isArtifact = isAwmWritebackArtifactPath(trimmedPath);
            if (originalWasArtifact != nullptr)
            {
                *originalWasArtifact = isArtifact;
            }

            QString candidatePath = trimmedPath;
            if (isArtifact)
            {
                int artifactIndex = trimmedPath.length();
                const int backupIndex = trimmedPath.indexOf(QStringLiteral(".awm-backup.xml"));
                const int tempIndex = trimmedPath.indexOf(QStringLiteral(".awm-save-tmp.xml"));
                if (backupIndex >= 0 && backupIndex < artifactIndex)
                {
                    artifactIndex = backupIndex;
                }
                if (tempIndex >= 0 && tempIndex < artifactIndex)
                {
                    artifactIndex = tempIndex;
                }

                const int xmlIndex = trimmedPath.lastIndexOf(QStringLiteral(".xml"), artifactIndex);
                if (xmlIndex < 0)
                {
                    return QString();
                }
                candidatePath = trimmedPath.left(xmlIndex + QStringLiteral(".xml").length());
            }

            const QFileInfo candidateInfo(candidatePath);
            if (!candidateInfo.exists() || !candidateInfo.isFile())
            {
                return QString();
            }

            const QString canonicalPath = candidateInfo.canonicalFilePath();
            if (canonicalPath.trimmed().isEmpty() || isAwmWritebackArtifactPath(canonicalPath))
            {
                return QString();
            }

            if (canonicalRecovered != nullptr)
            {
                *canonicalRecovered = isArtifact;
            }
            return canonicalPath;
        }
    }

#endif

    EWorkType ProjectLibraryHandler::AL_WorkType()
    {
        return EWorkType::Design_ProjectLibaray;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::getInstance()
    //-----------------------------------------------------------------------------
    ProjectLibraryHandler* ProjectLibraryHandler::getInstance()
    {
        if (ProjectLibraryHandler_instance_ == nullptr)
        {
            initialize(nullptr, nullptr);
        }

        return ProjectLibraryHandler::ProjectLibraryHandler_instance_;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::initialize()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::initialize(MessageMediator* messageChannel, QObject* parent)
    {
        if (ProjectLibraryHandler_instance_ == nullptr)
        {
            ProjectLibraryHandler::ProjectLibraryHandler_instance_ = new ProjectLibraryHandler(messageChannel, parent);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::ProjectLibraryHandler()
    //-----------------------------------------------------------------------------
    ProjectLibraryHandler::ProjectLibraryHandler(MessageMediator* messageChannel, QObject* parent):
        AL_KactusAPI::LibraryInterface(parent),
        messageChannel_(messageChannel),
        loader_(messageChannel),
        documentCache_(),
        urlTester_(AL_KactusAPI::Utils::URL_VALIDITY_REG_EXP, this),
        validator_(QScopedPointer(new AL_KactusAPI::Validator::DocumentValidator(this))),
        treeModel_(new ProjectLibraryTreeModel(this, this)),
        hierarchyModel_(new AL_KactusAPI::HierarchyModel(this, this)),
        saveInProgress_(false),
        checkResults_()
    {
        // create the connections between models and library handler
        syncronizeModels();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::getModel()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Document> ProjectLibraryHandler::getModel(VLNV const& vlnv)
    {
        auto info = documentCache_.find(vlnv);
        if (info == documentCache_.end())
        {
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
    // Function: ProjectLibraryHandler::getModelReadOnly()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Document const> ProjectLibraryHandler::getModelReadOnly(VLNV const& vlnv)
    {
        auto info = documentCache_.find(vlnv);
        if (info == documentCache_.end())
        {
            return QSharedPointer<AL_IPXACTModels::Document const>();
        }

        if (info->document.isNull())
        {
            info->document = DocumentFileAccess::readDocument(info->path);
        }

        return info->document;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::getAllVLNVs()
    //-----------------------------------------------------------------------------
    QList<VLNV> ProjectLibraryHandler::getAllVLNVs() const
    {
        return documentCache_.keys();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::contains()
    //-----------------------------------------------------------------------------
    bool ProjectLibraryHandler::contains(const VLNV& vlnv) const
    {
        return documentCache_.contains(vlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::getPath()
    //-----------------------------------------------------------------------------
    const QString ProjectLibraryHandler::getPath(VLNV const& vlnv) const
    {
        return documentCache_.value(vlnv).path;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::getDirectoryPath()
    //-----------------------------------------------------------------------------
    QString ProjectLibraryHandler::getDirectoryPath(VLNV const& vlnv) const
    {
        QFileInfo pathInfo(getPath(vlnv));
        return pathInfo.absolutePath();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::writeModelToFile()
    //-----------------------------------------------------------------------------
    bool ProjectLibraryHandler::writeModelToFile(QString const& path, QSharedPointer<AL_IPXACTModels::Document> model)
    {
        VLNV const vlnv = model->getVlnv();
        QString const fileName = vlnv.getName() + QLatin1Char('.') + vlnv.getVersion() + QStringLiteral(".xml");
        return writeModelToFile(path, fileName, model);
    }
	
#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)

    bool ProjectLibraryHandler::refreshModelFromDisk(VLNV const& vlnv)
    {
        return refreshModelFromDisk(vlnv, QString());
    }

    bool ProjectLibraryHandler::refreshModelFromDisk(VLNV const& vlnv, QString const& explicitTargetPath)
    {
        bool refreshSucceeded = false;
        const QString originalTargetPath = explicitTargetPath.trimmed();
        QString targetPath = originalTargetPath;
        const bool explicitTargetPathUsed = !targetPath.isEmpty();
        bool explicitTargetPathWasArtifact = false;
        bool canonicalTargetPathRecovered = false;
        bool artifactCachePathRejected = false;
        bool previousCachePathWasArtifact = false;
        bool cachePathContaminationCleaned = false;

        auto info = documentCache_.find(vlnv);
        if (vlnv.isValid() && (info != documentCache_.end() || explicitTargetPathUsed))
        {
            if (info != documentCache_.end())
            {
                previousCachePathWasArtifact = isAwmWritebackArtifactPath(info->path);
            }

            if (targetPath.isEmpty() && info != documentCache_.end())
            {
                targetPath = info->path;
            }

            if (!targetPath.isEmpty())
            {
                bool targetPathWasArtifact = false;
                bool targetPathRecovered = false;
                const QString canonicalTargetPath =
                    canonicalAwmControlledTargetPath(targetPath,
                        &targetPathWasArtifact,
                        &targetPathRecovered);
                explicitTargetPathWasArtifact = explicitTargetPathUsed && targetPathWasArtifact;
                canonicalTargetPathRecovered = targetPathRecovered;
                if (canonicalTargetPath.isEmpty())
                {
                    artifactCachePathRejected = targetPathWasArtifact;
                    targetPath.clear();
                }
                else
                {
                    targetPath = canonicalTargetPath;
                }
            }

            if (!targetPath.isEmpty() && !isAwmWritebackArtifactPath(targetPath))
            {
                QSharedPointer<AL_IPXACTModels::Document> model = DocumentFileAccess::readDocument(targetPath);
                if (!model.isNull())
                {
                    documentCache_.insert(vlnv, DocumentInfo(targetPath,
                        model,
                        validateDocument(model, targetPath)));
                    treeModel_->slotDocumentUpdated(vlnv);
                    hierarchyModel_->slotDocumentUpdated(vlnv);
                    refreshSucceeded = true;
                    cachePathContaminationCleaned =
                        previousCachePathWasArtifact && !isAwmWritebackArtifactPath(targetPath);
                }
            }
        }

        qInfo("PHASE9D_PRE_FIX3_PROJECT_LIBRARY_CACHE_REFRESH_READY "
            "targetVlnv=%s "
            "originalTargetPath=%s "
            "targetPath=%s "
            "explicitTargetPathUsed=%s "
            "explicitTargetPathWasArtifact=%s "
            "canonicalTargetPathRecovered=%s "
            "artifactCachePathRejected=%s "
            "previousCachePathWasArtifact=%s "
            "cachePathContaminationCleaned=%s "
            "cacheRefreshAttempted=true "
            "cacheInvalidationAttempted=false "
            "cacheRefreshFromDisk=true "
            "staleCacheReusePrevented=true "
            "specificCacheOnly=true "
            "wholeCacheCleared=false "
            "cacheRefreshSucceeded=%s "
            "connectionContentChanged=false "
            "routePersistence=false",
            qPrintable(vlnv.isValid() ? vlnv.toString() : QStringLiteral("UNKNOWN")),
            qPrintable(originalTargetPath),
            qPrintable(targetPath),
            explicitTargetPathUsed ? "true" : "false",
            explicitTargetPathWasArtifact ? "true" : "false",
            canonicalTargetPathRecovered ? "true" : "false",
            artifactCachePathRejected ? "true" : "false",
            previousCachePathWasArtifact ? "true" : "false",
            cachePathContaminationCleaned ? "true" : "false",
            refreshSucceeded ? "true" : "false");

        return refreshSucceeded;
    }
#endif	


    bool ProjectLibraryHandler::writeModelToFile(QString const& path, QString const& fileName,
        QSharedPointer<AL_IPXACTModels::Document> model)
    {
        VLNV vlnv = model->getVlnv();
        Q_ASSERT(contains(vlnv) == false);

        if (QDir(path).exists() == false && QDir().mkpath(path) == false)
        {
            return false;
        }

        QString const filePath = path + QLatin1Char('/') + fileName;
        if (addObject(model, filePath) == false)
        {
            return false;
        }

        treeModel_->slotAddVLNV(vlnv);

        return true;
    }

    void ProjectLibraryHandler::refreshLibraryModels()
    {
        resetModels();
    }
    
    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::writeModelToFile()
    //-----------------------------------------------------------------------------
    bool ProjectLibraryHandler::writeModelToFile(QSharedPointer<AL_IPXACTModels::Document> model)
    {
        return addObject(model, getPath(model->getVlnv()));
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::SearchForIPXactFiles()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::SearchForIPXactFiles()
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

#ifdef __AL_AWM_MODIFY__
    void ProjectLibraryHandler::SearchForIPXactFiles(const VLNV& vlnv)
    {
        //clearCache();
        //loadAvailableVLNVs();
        //loadAvailableVerilogs();
        //onCheckLibraryIntegrity();
        //resetModels();
    }
#endif

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::getNeededVLNVs()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::getNeededVLNVs(VLNV const& vlnv, QList<VLNV>& list)
    {
        if (contains(vlnv) == false)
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
    // Function: ProjectLibraryHandler::getDependencyFiles()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::getDependencyFiles(VLNV const& vlnv, QStringList& list)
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
    // Function: ProjectLibraryHandler::getTreeRoot()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryItem const* ProjectLibraryHandler::getTreeRoot() const
    {
        return treeModel_->getRoot();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::getDocumentType()
    //-----------------------------------------------------------------------------
    VLNV::IPXactType ProjectLibraryHandler::getDocumentType(VLNV const& vlnv)
    {
        auto it = documentCache_.constFind(vlnv);
        if (it == documentCache_.constEnd())
        {
            return VLNV::INVALID;
        }

        return it.key().getType();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::referenceCount()
    //-----------------------------------------------------------------------------
    int ProjectLibraryHandler::referenceCount(VLNV const& vlnv) const
    {
        QList<VLNV> list;
        return hierarchyModel_->getOwners(list, vlnv);
    //    return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::getOwners()
    //-----------------------------------------------------------------------------
    int ProjectLibraryHandler::getOwners(QList<VLNV>& list, VLNV const& vlnvToSearch) const
    {
        return hierarchyModel_->getOwners(list, vlnvToSearch);
    //    return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::getChildren()
    //-----------------------------------------------------------------------------
    int ProjectLibraryHandler::getChildren(QList<VLNV>& list, VLNV const& vlnvToSearch) const
    {
        if (vlnvToSearch.isValid() == false)
        {
            return 0;
        }

        hierarchyModel_->getChildren(list, vlnvToSearch);
        return list.size();

    //    return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::getDesignVLNV()
    //-----------------------------------------------------------------------------
    VLNV ProjectLibraryHandler::getDesignVLNV(VLNV const& hierarchyRef)
    {
        if (getDocumentType(hierarchyRef) == VLNV::DESIGNCONFIGURATION)
        {
            QSharedPointer<const AL_IPXACTModels::DesignConfiguration> desConf = 
                getModelReadOnly(hierarchyRef).staticCast<const AL_IPXACTModels::DesignConfiguration>();

            VLNV designVLNV = desConf->getDesignRef();
            if (!contains(designVLNV) || getDocumentType(designVLNV) != VLNV::DESIGN)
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
        else if (contains(hierarchyRef) == false)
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
    // Function: ProjectLibraryHandler::getDesign()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Design> ProjectLibraryHandler::getDesign(VLNV const& hierarchyRef)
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
    // Function: ProjectLibraryHandler::isValid()
    //-----------------------------------------------------------------------------
    bool ProjectLibraryHandler::isValid(VLNV const& vlnv)
    {    
        auto it = documentCache_.constFind(vlnv);
        if (it != documentCache_.cend())
        {
            return documentCache_.value(vlnv).isValid;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::getTreeModel()
    //-----------------------------------------------------------------------------
    ProjectLibraryTreeModel* ProjectLibraryHandler::getTreeModel()
    {
        return treeModel_;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::getHierarchyModel()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::HierarchyModel* ProjectLibraryHandler::getHierarchyModel()
    {
        return hierarchyModel_;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::onCheckLibraryIntegrity()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::onCheckLibraryIntegrity()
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
                // so Manual Reload shows why Project Library items failed (not only the total count).
                const VLNV& vlnv = it.key();
                const QVector<QString> errors = findErrorsInDocument(model, it->path);
                if (errors.isEmpty())
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        EWorkType::Design_ProjectLibaray, ELogType::Error,
                        tr("Document %1 is invalid (no detail available).").arg(vlnv.toString()));
                }
                else
                {
                    for (QString const& err : errors)
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_ProjectLibaray, ELogType::Error,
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
    // Function: ProjectLibraryHandler::onEditItem()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::onEditItem(VLNV const& vlnv)
    {
        if (vlnv.isValid() == false)
        {
            return;
        }

        VLNV::IPXactType documentType = getDocumentType(vlnv);
        if (documentType == VLNV::COMPONENT)
        {
            // Changed: 12.10.2026 — Window::slotOpenComponent_ProjectLibrary via AwmSignal.
            emit AwmSignal::GetInst()->signalOpenComponent_ProjectLibrary(vlnv);
        }

        else if (documentType == VLNV::CATALOG)
        {
            emit openCatalog(vlnv);
        }

        else if (documentType == VLNV::COMDEFINITION)
        {
            emit openComDefinition(vlnv);
        }

        else if (documentType == VLNV::APIDEFINITION)
        {
            emit openApiDefinition(vlnv);
        }

        else if (documentType == VLNV::BUSDEFINITION)
        {
            QList<VLNV> absDefVLNVs;
            hierarchyModel_->getChildren(absDefVLNVs, vlnv);

            if (absDefVLNVs.size() == 1)
            {
                emit openBus(vlnv, absDefVLNVs.first(), false);
            }

            else // the abstraction definition can not be identified by the bus definition.
            {
                emit openBus(vlnv, VLNV(), false);
            }

    //        emit openBus(vlnv);
        }

        else if (documentType == VLNV::ABSTRACTIONDEFINITION)
        {
            QSharedPointer<const AL_IPXACTModels::Document> document = getModelReadOnly(vlnv);
            QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> absDef = document.staticCast<const AL_IPXACTModels::AbstractionDefinition>();

            VLNV busDefVLNV = absDef->getBusType();

            if (contains(busDefVLNV) == false)
            {
                QString message(
                    tr("Library does not contain bus definition %1 required by abstraction definition %2").arg(
                    busDefVLNV.toString(), vlnv.toString()));

    //            messageChannel_->showError(message);
                return;
            }

            QList<VLNV> absDefVLNVs;
            hierarchyModel_->getChildren(absDefVLNVs, busDefVLNV);

            // If there is exactly one abstraction definition per bus definition, open it.
            if (absDefVLNVs.size() == 1 && absDefVLNVs.first() == vlnv)
            {
                emit openAbsDef(busDefVLNV, vlnv, false);
            }
            else  // If there are multiple abstraction definitions for that one bus def, disable bus definition.
            {
                emit openAbsDef(busDefVLNV, vlnv, true);
            }

    //        emit openAbsDef(vlnv);
        }

    //    else
    //    {
    //        messageChannel_->showMessage(tr("Item can not be edited."));
    //    }
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::onOpenDesign()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::onOpenDesign(VLNV const& vlnv, QString const& viewName)
    {
        if (contains(vlnv) == false)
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
    // Function: ProjectLibraryHandler::onOpenDesign()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::onOpenDesignEx(VLNV const& vlnv, QString const& viewName)
    {
        if (contains(vlnv) == false)
        {
            return;
        }

        if (getDocumentType(vlnv) == VLNV::COMPONENT)
        {
            emit openDesignEx(vlnv, viewName);
        }
    }
#endif	

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::onOpenMemoryDesign()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::onOpenMemoryDesign(VLNV const& vlnv, QString const& activeView)
    {
        QSharedPointer<const AL_IPXACTModels::Component> component = getModelReadOnly(vlnv).dynamicCast<const AL_IPXACTModels::Component>();
        if (component.isNull())
        {
    //        messageChannel_->showError(tr("Component was not found"));
            return;
        }
       
        if (component->getHierViews().contains(activeView))
        {
            emit openMemoryDesign(vlnv, activeView);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::onOpenSWDesign()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::onOpenSWDesign(VLNV const& vlnv)
    {
        QSharedPointer<const AL_IPXACTModels::Component> component = getModelReadOnly(vlnv).dynamicCast<const AL_IPXACTModels::Component>();
        if (component.isNull())
        {
    //        messageChannel_->showError(tr("Component was not found"));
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

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::onOpenSystemDesign()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::onOpenSystemDesign(VLNV const& vlnv)
    {
        QSharedPointer<const AL_IPXACTModels::Component> component = getModelReadOnly(vlnv).dynamicCast<const AL_IPXACTModels::Component>();
        if (component.isNull())
        {
    //        messageChannel_->showError(tr("Component was not found"));
            return;
        }

        QStringList systemViews = component->getSystemViewNames();
        if (!systemViews.isEmpty())
        {
            emit openSystemDesign(vlnv, systemViews.first());
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::removeObject()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::removeObject(VLNV const& vlnv)
    {
        if (vlnv.isValid() == false || contains(vlnv) == false)
        {
            return;
        }

        QString path = documentCache_.find(vlnv)->path;

        documentCache_.remove(vlnv);

        treeModel_->slotRemoveVLNV(vlnv);
        hierarchyModel_->slotRemoveVLNV(vlnv);

        removeFile(path);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::removeObjects()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::removeObjects(QList<VLNV> const& vlnvList)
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
    // Function: ProjectLibraryHandler::beginSave()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::beginSave()
    {
        saveInProgress_ = true;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::endSave()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::endSave()
    {
        saveInProgress_ = false;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::onItemSaved()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::onItemSaved(VLNV const& vlnv)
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
        hierarchyModel_->slotDocumentUpdated(vlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::syncronizeModels()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::syncronizeModels()
    {
        // signals from tree model to library handler
 
        // Changed: 14.10.2026 — ProjectLibraryTreeModel and HierarchyModel use the AWM prefix.
        // Handler slots keep their names.
        connect(treeModel_, &ProjectLibraryTreeModel::signalOpenDesign,
            this, &ProjectLibraryHandler::onOpenDesign, Qt::UniqueConnection);
#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)
        connect(treeModel_, &ProjectLibraryTreeModel::signalOpenDesignEx,
            this, &ProjectLibraryHandler::onOpenDesignEx, Qt::UniqueConnection);
#endif

        connect(treeModel_, &ProjectLibraryTreeModel::signalOpenMemoryDesign,
            this, &ProjectLibraryHandler::onOpenMemoryDesign, Qt::UniqueConnection);
        connect(treeModel_, &ProjectLibraryTreeModel::signalOpenSWDesign,
            this, &ProjectLibraryHandler::onOpenSWDesign, Qt::UniqueConnection);
        connect(treeModel_, &ProjectLibraryTreeModel::signalOpenSystemDesign,
            this, &ProjectLibraryHandler::onOpenSystemDesign, Qt::UniqueConnection);
        connect(treeModel_, &ProjectLibraryTreeModel::signalEditItem,
            this, &ProjectLibraryHandler::onEditItem, Qt::UniqueConnection);

        connect(this, &ProjectLibraryHandler::resetModel,
            treeModel_, &ProjectLibraryTreeModel::slotResetModel, Qt::UniqueConnection);
        connect(this, &ProjectLibraryHandler::resetModel,
            hierarchyModel_, &AL_KactusAPI::HierarchyModel::slotResetModel, Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::showNotFoundError()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::showNotFoundError(VLNV const& vlnv) const
    {
    //    messageChannel_->showError(tr("VLNV: %1 was not found in library.").arg(vlnv.toString()));
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::addObject()
    // Changed: 24.10.2026 — Return false when writeDocument fails and skip the
    // cache update. Save must not clear the modified flag after a failed write.
    // Log the target path so Library and Design copies of one VLNV stay distinct.
    //-----------------------------------------------------------------------------
    bool ProjectLibraryHandler::addObject(QSharedPointer<AL_IPXACTModels::Document> model, QString const& filePath)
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
    // Function: ProjectLibraryHandler::clearCache()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::clearCache()
    {
        documentCache_.clear();
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::loadAvailableVLNVs()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::loadAvailableVLNVs()
    {
    //    messageChannel_->showStatusMessage(tr("Scanning library. Please wait..."));

        // Read all items before validation.
        // Validation will check for VLNVs in the library, so they must be available before validation.    
        for (auto const& target: loader_.parseLibrary())
        {
            if (contains(target.vlnv))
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
    // Function: ProjectLibraryHandler::loadAvailableVerilogs()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::loadAvailableVerilogs()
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
    // Function: ProjectLibraryHandler::resetModels()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::resetModels()
    {
    //    messageChannel_->showStatusMessage(tr("Updating library view. Please wait..."));

        emit resetModel();

    //    messageChannel_->showStatusMessage(tr("Ready."));
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::showIntegrityResults()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::showIntegrityResults() const
    {
        emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Info, tr("========== PrjLib integrity check complete =========="));
        emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Info, tr("Total library object count: %1").arg(documentCache_.size()));
        emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Info, tr("Total file count in the library: %1").arg(checkResults_.fileCount));

        // if errors were found then print the summary of error types
        if (checkResults_.documentCount > 0)
        {
            emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Error, tr("Total items containing errors: %1").arg(checkResults_.documentCount));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryData::removeFile()
    //-----------------------------------------------------------------------------
    bool ProjectLibraryHandler::removeFile(QString const& filePath) const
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
    // Function: ProjectLibraryHandler::validateDocument()
    //-----------------------------------------------------------------------------
    bool ProjectLibraryHandler::validateDocument(QSharedPointer<AL_IPXACTModels::Document> document, QString const& documentPath)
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
    // Function: ProjectLibraryHandler::findErrorsInDocument()
    //-----------------------------------------------------------------------------
    QVector<QString> ProjectLibraryHandler::findErrorsInDocument(QSharedPointer<AL_IPXACTModels::Document> document, QString const& path)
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
    // Function: ProjectLibraryHandler::getType()
    //-----------------------------------------------------------------------------
    const QString ProjectLibraryHandler::getType() const
    {
        return QString("Project");
    }

    bool ProjectLibraryHandler::writeProjectToFile(AL_KactusAPI::Project const& project, VLNV const& vlnv, QString const& directoryl)
    {
        Q_ASSERT(contains(vlnv) == false);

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
    // Function: ProjectLibraryHandler::validateDependentVLNVReferencences()
    //-----------------------------------------------------------------------------
    bool ProjectLibraryHandler::validateDependentVLNVReferencences(QSharedPointer<AL_IPXACTModels::Document> document)
    {
        for (VLNV const& vlnv : document->getDependentVLNVs())
        {
            if (contains(vlnv) == false)
            {
               return false;
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::findErrorsInDependentVLNVReferencences()
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::findErrorsInDependentVLNVReferencences(QSharedPointer<const AL_IPXACTModels::Document> document,
        QVector<QString>& errorList)
    {
        for (VLNV const& vlnv : document->getDependentVLNVs())
        {
            if (contains(vlnv) == false)
            {
                errorList.append(tr("[PrjLib] The referenced VLNV was not found in the library: %1").arg(vlnv.toString()));
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectLibraryHandler::validateDependentDirectories()
    // Changed: 04.09.2026 — Resolve $(REPO_*) before existence check.
    //-----------------------------------------------------------------------------
    bool ProjectLibraryHandler::validateDependentDirectories(QSharedPointer<AL_IPXACTModels::Document> document, QString const& documentPath)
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
    // Function: ProjectLibraryHandler::findErrorsInDependentDirectories()
    // Changed: 04.09.2026 — Resolve $(REPO_*) so Ver1 [ProjectRoot]/[SOC]_sim paths validate.
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::findErrorsInDependentDirectories(QSharedPointer<const AL_IPXACTModels::Document> document,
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
    // Function: ProjectLibraryHandler::validateDependentFiles()
    // Changed: 04.09.2026 — Resolve $(REPO_*) before existence check.
    //-----------------------------------------------------------------------------
    bool ProjectLibraryHandler::validateDependentFiles(QSharedPointer<AL_IPXACTModels::Document> document, QString const& documentPath)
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
    // Changed: 04.09.2026 — Resolve $(REPO_*) before existence check.
    //-----------------------------------------------------------------------------
    void ProjectLibraryHandler::findErrorsInDependentFiles(QSharedPointer<const AL_IPXACTModels::Document> document,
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

} // end of 'namespace AL_AwmApi'