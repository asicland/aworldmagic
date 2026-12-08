#include <KactusAPI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/AwmAppLifecycle.h>
#include <AL_Comm/Props/RepoMacroPathResolve.h>
//-----------------------------------------------------------------------------
// File: libraryhandler.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 20.12.2010
//
// Description:
// GlobalLibraryHandler is the class that implements the services to manage the IP-XACT library.
//-----------------------------------------------------------------------------

#include "GlobalLibraryHandler.h"
#include "MessageMediator.h"
#include "utils.h"
#include "TagManager.h"


namespace AL_KactusAPI
{

    namespace
    {
        namespace Local
        {
            //-----
            // Function: ResolveDependentAbsolutePath()
            // Date: 08.12.2026
            // Resolves Global Library $(REPO_*) and ${REPO_*} under the component XML
            // directory's repo folder. An unknown prefix stays absolute or XML-relative.
            //-----
            QString ResolveDependentAbsolutePath(QString const& documentPath, QString const& path)
            {
                QString const macroPath = AL_Comm::Props::ResolveGlobalLibraryRepoMacroFilePath(documentPath, path);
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
    }

    // Singleton instance.
    GlobalLibraryHandler* GlobalLibraryHandler::instance_ = nullptr;

    EWorkType GlobalLibraryHandler::AL_WorkType()
    {
        return EWorkType::Design_GlobalLibaray;
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::getInstance()
    //-----------------------------------------------------------------------------
    GlobalLibraryHandler* GlobalLibraryHandler::getInstance()
    {
        if (instance_ == nullptr)
        {
            initialize(nullptr, nullptr);
        }

        return GlobalLibraryHandler::instance_;
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::initialize()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::initialize(MessageMediator* messageChannel, QObject* parent)
    {
        if (instance_ == nullptr)
        {
            GlobalLibraryHandler::instance_ = new GlobalLibraryHandler(messageChannel, parent);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::GlobalLibraryHandler()
    //-----------------------------------------------------------------------------
    GlobalLibraryHandler::GlobalLibraryHandler(MessageMediator* messageChannel, QObject* parent):
        LibraryInterface(parent),
        messageChannel_(messageChannel),
        loader_(messageChannel),
        documentCache_(),
        urlTester_(Utils::URL_VALIDITY_REG_EXP, this),
        validator_(QScopedPointer(new AL_KactusAPI::Validator::DocumentValidator(this))),
        treeModel_(new LibraryTreeModel(this, this)),
        hierarchyModel_(new HierarchyModel(this, this)),
        saveInProgress_(false),
        checkResults_()
    {
        // create the connections between models and library handler
        syncronizeModels();
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::getModel()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Document> GlobalLibraryHandler::getModel(VLNV const& vlnv)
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
    // Function: GlobalLibraryHandler::getModelReadOnly()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Document const> GlobalLibraryHandler::getModelReadOnly(VLNV const& vlnv)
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
    // Function: GlobalLibraryHandler::getAllVLNVs()
    //-----------------------------------------------------------------------------
    QList<VLNV> GlobalLibraryHandler::getAllVLNVs() const
    {
        return documentCache_.keys();
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::contains()
    //-----------------------------------------------------------------------------
    bool GlobalLibraryHandler::contains(const VLNV& vlnv) const
    {
        return documentCache_.contains(vlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::getPath()
    //-----------------------------------------------------------------------------
    const QString GlobalLibraryHandler::getPath(VLNV const& vlnv) const
    {
        QString s = documentCache_.value(vlnv).path;
        return s;
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::getDirectoryPath()
    //-----------------------------------------------------------------------------
    QString GlobalLibraryHandler::getDirectoryPath(VLNV const& vlnv) const
    {
        QFileInfo pathInfo(getPath(vlnv));
        return pathInfo.absolutePath();
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::writeModelToFile()
    //-----------------------------------------------------------------------------
    #if LIBRARYHANDLER_WRITEMODELTOFILE_20231206 == 1
    bool GlobalLibraryHandler::writeModelToFile(QString const& path, QSharedPointer<AL_IPXACTModels::Document> model)
    {
        VLNV vlnv = model->getVlnv();
        Q_ASSERT(contains(vlnv) == false);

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

        // the hierarchy model must be re-built
        hierarchyModel_->slotResetModel();
        treeModel_->slotAddVLNV(vlnv);

        return true;
    }
    #else
    bool GlobalLibraryHandler::writeModelToFile(QString const& path, QSharedPointer<AL_IPXACTModels::Document> model)
    {
        VLNV vlnv = model->getVlnv();
        Q_ASSERT(contains(vlnv) == false);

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

        // the hierarchy model must be re-built
        hierarchyModel_->slotResetModel();
        treeModel_->slotAddVLNV(vlnv);

        return true;
    }
    #endif

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::writeModelToFile()
    //-----------------------------------------------------------------------------
    bool GlobalLibraryHandler::writeModelToFile(QSharedPointer<AL_IPXACTModels::Document> model)
    {
        return addObject(model, getPath(model->getVlnv()));
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::SearchForIPXactFiles()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::SearchForIPXactFiles()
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
    void GlobalLibraryHandler::SearchForIPXactFiles(const VLNV& vlnv)
    {
        //clearCache();
        loadAvailableVLNVs(vlnv);
        //onCheckLibraryIntegrity();
        //resetModels();
        this->onCheckLibraryIntegrity();
        treeModel_->slotAddVLNV(vlnv);
    }
#endif

    //-----
    // Function: GlobalLibraryHandler::RegisterImportedVlnvFolder()
    // Date: 13.09.2026
    // Insert IP-XACT documents found in the VLNV directory; skip VLNVs already in cache.
    //-----
    void GlobalLibraryHandler::RegisterImportedVlnvFolder(VLNV const& folderVlnv)
    {
        for (auto const& target : loader_.parseLibrary(folderVlnv))
        {
            if (contains(target.vlnv))
            {
                continue;
            }
            documentCache_.insert(target.vlnv, DocumentInfo(target.path));
            treeModel_->slotAddVLNV(target.vlnv);
        }
    }

    //-----
    // Function: GlobalLibraryHandler::FinalizeImportedVlnvFolders()
    // Date: 13.09.2026
    // Integrity check plus hierarchy rebuild after a ZIP import batch.
    //-----
    void GlobalLibraryHandler::FinalizeImportedVlnvFolders()
    {
        onCheckLibraryIntegrity();
        hierarchyModel_->slotResetModel();
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::getNeededVLNVs()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::getNeededVLNVs(VLNV const& vlnv, QList<VLNV>& list)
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
    // Function: GlobalLibraryHandler::getDependencyFiles()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::getDependencyFiles(VLNV const& vlnv, QStringList& list)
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
    // Function: GlobalLibraryHandler::getTreeRoot()
    //-----------------------------------------------------------------------------
    LibraryItem const* GlobalLibraryHandler::getTreeRoot() const
    {
        return treeModel_->getRoot();
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::getDocumentType()
    //-----------------------------------------------------------------------------
    VLNV::IPXactType GlobalLibraryHandler::getDocumentType(VLNV const& vlnv)
    {
        auto it = documentCache_.constFind(vlnv);
        if (it == documentCache_.constEnd())
        {
            return VLNV::INVALID;
        }

        return it.key().getType();
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::referenceCount()
    //-----------------------------------------------------------------------------
    int GlobalLibraryHandler::referenceCount(VLNV const& vlnv) const
    {
        QList<VLNV> list;
        return hierarchyModel_->getOwners(list, vlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::getOwners()
    //-----------------------------------------------------------------------------
    int GlobalLibraryHandler::getOwners(QList<VLNV>& list, VLNV const& vlnvToSearch) const
    {
        return hierarchyModel_->getOwners(list, vlnvToSearch);
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::getChildren()
    //-----------------------------------------------------------------------------
    int GlobalLibraryHandler::getChildren(QList<VLNV>& list, VLNV const& vlnvToSearch) const
    {
        if (vlnvToSearch.isValid() == false)
        {
            return 0;
        }

        hierarchyModel_->getChildren(list, vlnvToSearch);
        return list.size();
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::getDesignVLNV()
    //-----------------------------------------------------------------------------
    VLNV GlobalLibraryHandler::getDesignVLNV(VLNV const& hierarchyRef)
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
    // Function: GlobalLibraryHandler::getDesign()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Design> GlobalLibraryHandler::getDesign(VLNV const& hierarchyRef)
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
    // Function: GlobalLibraryHandler::isValid()
    //-----------------------------------------------------------------------------
    bool GlobalLibraryHandler::isValid(VLNV const& vlnv)
    {    
        auto it = documentCache_.constFind(vlnv);
        if (it != documentCache_.cend())
        {
            return documentCache_.value(vlnv).isValid;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::getHierarchyModel()
    //-----------------------------------------------------------------------------
    HierarchyModel* GlobalLibraryHandler::getHierarchyModel()
    {
        return hierarchyModel_;
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::getTreeModel()
    //-----------------------------------------------------------------------------
    LibraryTreeModel* GlobalLibraryHandler::getTreeModel()
    {
        return treeModel_;
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::onCheckLibraryIntegrity()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::onCheckLibraryIntegrity()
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
                // so Manual Reload shows why GlobalLib items failed (not only the total count).
                const VLNV& vlnv = it.key();
                const QVector<QString> errors = findErrorsInDocument(model, it->path);
                if (errors.isEmpty())
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        EWorkType::Design_GlobalLibaray, ELogType::Error,
                        tr("Document %1 is invalid (no detail available).").arg(vlnv.toString()));
                }
                else
                {
                    for (QString const& err : errors)
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            EWorkType::Design_GlobalLibaray, ELogType::Error,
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
    // Function: GlobalLibraryHandler::onEditItem()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::onEditItem(VLNV const& vlnv)
    {
        if (vlnv.isValid() == false)
        {
            return;
        }

        VLNV::IPXactType documentType = getDocumentType(vlnv);
        if (documentType == VLNV::COMPONENT)
        {
            // Changed: 12.10.2026 — Window::slotOpenComponent_GlobalLibrary via AwmSignal.
            emit AwmSignal::GetInst()->signalOpenComponent_GlobalLibrary(vlnv);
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

        else
        {
            QString msg = QString(tr("Item can not be edited. [%1]").arg(vlnv.toDisplayString()));
            emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_GlobalLibaray, ELogType::Error, msg);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::onOpenDesign()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::onOpenDesign(VLNV const& vlnv, QString const& viewName)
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

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::onOpenMemoryDesign()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::onOpenMemoryDesign(VLNV const& vlnv, QString const& activeView)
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
    // Function: GlobalLibraryHandler::onOpenSWDesign()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::onOpenSWDesign(VLNV const& vlnv)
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
    // Function: GlobalLibraryHandler::onOpenSystemDesign()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::onOpenSystemDesign(VLNV const& vlnv)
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
    // Function: GlobalLibraryHandler::removeObject()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::removeObject(VLNV const& vlnv)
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
    // Function: GlobalLibraryHandler::removeObjects()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::removeObjects(QList<VLNV> const& vlnvList)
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

        emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_GlobalLibaray, ELogType::Info, removeMessage);
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::beginSave()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::beginSave()
    {
        saveInProgress_ = true;
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::endSave()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::endSave()
    {
        saveInProgress_ = false;
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::onItemSaved()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::onItemSaved(VLNV const& vlnv) 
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
    // Function: GlobalLibraryHandler::syncronizeModels()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::syncronizeModels()
    {
        // signals from tree model to library handler
 
        // Changed: 14.10.2026 — LibraryTreeModel signals and slotResetModel use the AWM prefix.
        // Handler open/edit slots keep their names.
        connect(treeModel_, &LibraryTreeModel::signalOpenDesign,
            this, &GlobalLibraryHandler::onOpenDesign, Qt::UniqueConnection);
        connect(treeModel_, &LibraryTreeModel::signalOpenMemoryDesign,
            this, &GlobalLibraryHandler::onOpenMemoryDesign, Qt::UniqueConnection);
        connect(treeModel_, &LibraryTreeModel::signalOpenSWDesign,
            this, &GlobalLibraryHandler::onOpenSWDesign, Qt::UniqueConnection);
        connect(treeModel_, &LibraryTreeModel::signalOpenSystemDesign,
            this, &GlobalLibraryHandler::onOpenSystemDesign, Qt::UniqueConnection);
        connect(treeModel_, &LibraryTreeModel::signalEditItem,
            this, &GlobalLibraryHandler::onEditItem, Qt::UniqueConnection);

        connect(this, &GlobalLibraryHandler::resetModel,
            treeModel_, &LibraryTreeModel::slotResetModel, Qt::UniqueConnection);

        //-----------------------------------------------------------------------------
        // connect the signals from the hierarchy model
        //-----------------------------------------------------------------------------

        // Changed: 14.10.2026 — HierarchyModel signals and slotResetModel use the AWM prefix.
        // Handler signals and slots keep their names.
        connect(hierarchyModel_, &HierarchyModel::signalOpenDesign,
            this, &GlobalLibraryHandler::openDesign, Qt::UniqueConnection);
        connect(hierarchyModel_, &HierarchyModel::signalOpenMemoryDesign,
            this, &GlobalLibraryHandler::onOpenMemoryDesign, Qt::UniqueConnection);
        connect(hierarchyModel_, &HierarchyModel::signalOpenSWDesign,
            this, &GlobalLibraryHandler::openSWDesign, Qt::UniqueConnection);
        connect(hierarchyModel_, &HierarchyModel::signalOpenSystemDesign,
            this, &GlobalLibraryHandler::openSystemDesign, Qt::UniqueConnection);
        connect(hierarchyModel_, &HierarchyModel::signalEditItem,
            this, &GlobalLibraryHandler::onEditItem, Qt::UniqueConnection);

        connect(this, &GlobalLibraryHandler::resetModel,
            hierarchyModel_, &HierarchyModel::slotResetModel, Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::showNotFoundError()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::showNotFoundError(VLNV const& vlnv) const
    {
    //    messageChannel_->showError(tr("VLNV: %1 was not found in library.").arg(vlnv.toString()));
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::addObject()
    // Changed: 24.10.2026 — Return false when writeDocument fails and skip the
    // cache update. Save must not clear the modified flag after a failed write.
    // Log the target path so Library and Design copies of one VLNV stay distinct.
    //-----------------------------------------------------------------------------
    bool GlobalLibraryHandler::addObject(QSharedPointer<AL_IPXACTModels::Document> model, QString const& filePath)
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

        VLNV vlnv = model->getVlnv();
        DocumentInfo docInfo = DocumentInfo(targetPath, model->clone(), validateDocument(model, targetPath));
        //documentCache_.insert(vlnv, DocumentInfo(targetPath, model->clone(), validateDocument(model, targetPath)));
        documentCache_.insert(vlnv, docInfo);

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::clearCache()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::clearCache()
    {
        documentCache_.clear();
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::loadAvailableVLNVs()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::loadAvailableVLNVs()
    {
    //    messageChannel_->showStatusMessage(tr("Scanning library. Please wait..."));

        // Read all items before validation.
        // Validation will check for VLNVs in the library, so they must be available before validation.    
        for (auto const& target: loader_.parseLibrary())
        {
            if (contains(target.vlnv))
            {
                QString msg = QString(tr("VLNV %1 was already found in the library").arg(target.vlnv.toString()));
                emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_GlobalLibaray, ELogType::Warning, msg);

            }
            else
            {
                documentCache_.insert(target.vlnv, DocumentInfo(target.path));
            }
        }
    //    messageChannel_->showStatusMessage(tr("Ready."));
    }

    void GlobalLibraryHandler::loadAvailableVLNVs(const VLNV& vlnv)
    {
        //    messageChannel_->showStatusMessage(tr("Scanning library. Please wait..."));

            // Read all items before validation.
            // Validation will check for VLNVs in the library, so they must be available before validation.    
        for (auto const& target : loader_.parseLibrary(vlnv))
        {
            if (contains(target.vlnv))
            {
                messageChannel_->showMessage(tr("VLNV %1 was already found in the library").arg(target.vlnv.toString()));

            }
            else
            {
                documentCache_.insert(target.vlnv, DocumentInfo(target.path));
            }
        }
        //    messageChannel_->showStatusMessage(tr("Ready."));
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::resetModels()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::resetModels()
    {
    //    messageChannel_->showStatusMessage(tr("Updating library view. Please wait..."));

        emit resetModel();

    //    messageChannel_->showStatusMessage(tr("Ready."));
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::showIntegrityResults()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::showIntegrityResults() const
    {
        emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_GlobalLibaray, ELogType::Info, tr("========== GLib integrity check complete =========="));
        emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_GlobalLibaray, ELogType::Info, tr("Total library object count: %1").arg(documentCache_.size()));
        emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_GlobalLibaray, ELogType::Info, tr("Total file count in the library: %1").arg(checkResults_.fileCount));

        // if errors were found then print the summary of error types
        if (checkResults_.documentCount > 0)
        {
            emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_GlobalLibaray, ELogType::Error, tr("Total items containing errors: %1").arg(checkResults_.documentCount));
        }

    }

    //-----------------------------------------------------------------------------
    // Function: LibraryData::removeFile()
    //-----------------------------------------------------------------------------
    bool GlobalLibraryHandler::removeFile(QString const& filePath) const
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
    // Function: GlobalLibraryHandler::validateDocument()
    //-----------------------------------------------------------------------------
    bool GlobalLibraryHandler::validateDocument(QSharedPointer<AL_IPXACTModels::Document> document, QString const& documentPath)
    {
        if (document.isNull() || QFileInfo(documentPath).exists() == false)
        {
            return false;
        }

        bool documentValid = validator_->validate(document);
#ifdef _DEBUG
        if (!documentValid)
        {
            validator_->validate(document);
        }
#endif

        return documentValid && validateDependentVLNVReferencences(document) &&
            validateDependentDirectories(document, documentPath) &&
            validateDependentFiles(document, documentPath);
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::findErrorsInDocument()
    //-----------------------------------------------------------------------------
    QVector<QString> GlobalLibraryHandler::findErrorsInDocument(QSharedPointer<AL_IPXACTModels::Document> document, QString const& path)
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
    // Function: GlobalLibraryHandler::getType()
    //-----------------------------------------------------------------------------
    const QString GlobalLibraryHandler::getType() const
    {
        return QString("Library");
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::validateDependentVLNVReferencences()
    //-----------------------------------------------------------------------------
    bool GlobalLibraryHandler::validateDependentVLNVReferencences(QSharedPointer<AL_IPXACTModels::Document> document)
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
    // Function: GlobalLibraryHandler::findErrorsInDependentVLNVReferencences()
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::findErrorsInDependentVLNVReferencences(QSharedPointer<const AL_IPXACTModels::Document> document,
        QVector<QString>& errorList)
    {
        for (VLNV const& vlnv : document->getDependentVLNVs())
        {
            if (contains(vlnv) == false)
            {
                errorList.append(tr("[GLib] The referenced VLNV was not found in the library: %1").arg(vlnv.toString()));
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::validateDependentDirectories()
    // Changed: 08.12.2026 — Resolve Global Library $(REPO_*) under the component
    // XML repo folder before the directory existence check.
    //-----------------------------------------------------------------------------
    bool GlobalLibraryHandler::validateDependentDirectories(QSharedPointer<AL_IPXACTModels::Document> document, QString const& documentPath)
    {
        for (QString const& directoryPath : document->getDependentDirs())
        {
            QFileInfo directory(Local::ResolveDependentAbsolutePath(documentPath, directoryPath));
            if (directory.exists() == false)
            {
                return false;
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::findErrorsInDependentDirectories()
    // Changed: 08.12.2026 — Resolve Global Library $(REPO_*) under the component
    // XML repo folder. The error text still shows the path stored in the XML.
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::findErrorsInDependentDirectories(QSharedPointer<const AL_IPXACTModels::Document> document,
        QString const& documentPath, QVector<QString>& errorList)
    {
        for (QString const& directoryPath : document->getDependentDirs())
        {
            QFileInfo directory(Local::ResolveDependentAbsolutePath(documentPath, directoryPath));
            if (directory.exists() == false)
            {
                errorList.append(tr("\tDirectory %1 was not found in the file system.").arg(directoryPath));
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: GlobalLibraryHandler::validateDependentFiles()
    // Changed: 08.12.2026 — Resolve Global Library $(REPO_*) under the component
    // XML repo folder before the file existence check.
    //-----------------------------------------------------------------------------
    bool GlobalLibraryHandler::validateDependentFiles(QSharedPointer<AL_IPXACTModels::Document> document, QString const& documentPath)
    {
        for (QString filePath : document->getDependentFiles())
        {
            int pos = 0;
            if (urlTester_.validate(filePath, pos) != QValidator::Acceptable)
            {
                filePath = Local::ResolveDependentAbsolutePath(documentPath, filePath);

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
    // Changed: 08.12.2026 — Resolve Global Library $(REPO_*) under the component
    // XML repo folder. The error text still shows the path stored in the XML.
    //-----------------------------------------------------------------------------
    void GlobalLibraryHandler::findErrorsInDependentFiles(QSharedPointer<const AL_IPXACTModels::Document> document,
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
                QString const absolutePath = Local::ResolveDependentAbsolutePath(documentPath, filePath);

                if (QFileInfo(absolutePath).exists() == false)
                {
                    errorList.append(tr("File %1 was not found in the file system.").arg(filePath));
                }
            }
        }
    }

}; // end of 'namespace AL_KactusAPI'