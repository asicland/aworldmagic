//-----------------------------------------------------------------------------
// File: ProjectHandler.h
//-----------------------------------------------------------------------------
// Project: AWM
// Author: H.G.P
// Date: 10.06.2024
//
// Description:
// ProjectHandler is the class that implements the services to manage the IP-XACT library.
//-----------------------------------------------------------------------------

#pragma once

#include "LibraryInterface.h"
#include "ProjectLoader.h"
#include "ProjectTreeExModel.h"

#include "DocumentFileAccess.h"
#include <KactusAPI/Validators/ValidateAliases.h>

class MessageMediator;

namespace AL_KactusAPI
{
    class Project;
    class LibraryItem;
    class LibraryInterface;

	//-----------------------------------------------------------------------------
	//! ProjectDesignHandler is the class that implements the services to manage the IP-XACT library.
	//-----------------------------------------------------------------------------
	//class KACTUS2_API ProjectDesignHandler : public QObject, public LibraryInterface
	class AL_KactusAPI_EXPORT ProjectDesignHandler : public LibraryInterface
	{
		Q_OBJECT

	public:

        EWorkType AL_WorkType() override final;

		static ProjectDesignHandler* getInstance();
		static void initialize(MessageMediator* messageChannel, QObject* parent = nullptr);

		/*!
		 * Register the function that returns the Project Library singleton.
		 * Added: 18.10.2026
		 *
		 * Called once after both singletons exist. A design-cache miss uses this
		 * getter instead of a stored LibraryInterface. KactusAPI does not link
		 * ProjectLibraryHandler, so the upper layer supplies getInstance().
		 *
		 * @param [in] getter Returns the live Project Library, or null when none is registered.
		 */
		static void SetProjectLibraryGetter(LibraryInterface* (*getter)());

		//! No copying
		ProjectDesignHandler(const ProjectDesignHandler &other) = delete;

		//! The destructor
		virtual ~ProjectDesignHandler() = default;

		//! No assignment
		ProjectDesignHandler &operator=(const ProjectDesignHandler &other) = delete;

		// Changed: 18.10.2026 — Cache miss uses SetProjectLibraryGetter(), not a stored library pointer.
		/*! Get a model that matches given VLNV.
		 *
		 * This function can be called to get a model that matches an IP-Xact document.
		 * Looks up Project Design cache first, then the Project Library singleton.
		 * Changed: 24.08.2026 — Fall back to _ProjectLibrary so Design validators
		 * (e.g. ViewConfigurationValidator) can load library component view names.
		 * 
		 *      @param [in] vlnv Identifies the desired document.
		 *
		 *      @return The model that matches the document.
		*/
		virtual QSharedPointer<AL_IPXACTModels::Document> getModel(VLNV const& vlnv) override final;

    // Changed: 18.10.2026 — Cache miss uses SetProjectLibraryGetter(), not a stored library pointer.
    /*! Get a model that matches given VLNV for read-only access.
     *
     * This function can be called to get a model that matches an IP-Xact document.
     * Looks up Project Design cache first, then the Project Library singleton.
     * Changed: 24.08.2026 — Fall back to _ProjectLibrary (same resolve path as getModel()).
     * 
     *      @param [in] vlnv Identifies the desired document.
     *
     *      @return The model that matches the document.
    */
    virtual QSharedPointer<AL_IPXACTModels::Document const> getModelReadOnly(VLNV const& vlnv) override final;

    /*! Gets all the VLNVs currently in the library.
     *
     *      @return All known VLNVs in the library.
    */
    virtual QList<VLNV> getAllVLNVs() const override final;

    /*! Checks if the library already contains the specified vlnv.
     *
     *      @param [in] vlnv The vlnv that is searched within the library.
     *
     *      @return True if the vlnv was found
    */
    virtual bool contains(VLNV const& vlnv) const override final;

    /*!
     * True only when VLNV is in Project Design documentCache_ (designs/), not Project Library.
     * Added: 04.09.2026
     *
     * Use for flist/design-tree ownership checks. Prefer contains() when validators must
     * also accept library/ componentRef VLNVs.
     *
     * @param [in] vlnv VLNV to look up in Design cache only.
     * @return True if documentCache_ contains the VLNV.
     */
    bool containsInDesignCache(VLNV const& vlnv) const;

    /*! Get a path to the specified IP-Xact document.
     *
     *      @param [in] vlnv Specifies the wanted IP-Xact document.
     *
     *      @return The path to the document. If vlnv is not found then empty string is returned.
    */
    virtual const QString getPath(VLNV const& vlnv) const override final;

    /*! Get the directory path to the specified IP-XACT document.
     *
     *      @param [in] vlnv Specifies the wanted IP-XACT document.
     *
     *      @return The directory path to the document. Does not contain the xml file name.
    */
    virtual QString getDirectoryPath(VLNV const& vlnv) const override final;

    /*! Write the model to file system to given file path
     *
     * This function takes the given directory path and writes the given model to
     * that directory. The path must not contain the file name.
     * If file already exists in file system it is written over.
     * 
     * When model is saved using this function it is not necessary to call 
     * onItemSaved() because it is called by this function.
     *
     *      @param [in] path            Directory path that specifies the directory to save to file into.
     *      @param [in] model           The library component that is written.
     * 
     *      @return True if the model was in valid state and was successfully written.
     */
    virtual bool writeModelToFile(QString const& path, QSharedPointer<AL_IPXACTModels::Document> model) override final;

    /*! Write the already registered model to file system.
     *
     * This function demands that the model is already part of the library and
     * it's file path can be found. The changes made to the model are written
     * to the previous file so the model can not be restored to it's previous 
     * state after this operation.
     * 
     *      @param [in] model           The model to be written.
     * 
     *      @return True if the model was in valid state and was successfully written.
    */
    virtual bool writeModelToFile(QSharedPointer<AL_IPXACTModels::Document> model) override final;

    //! Search for IP-Xact files in the file system and add them to library
    virtual void SearchForIPXactFiles() override final;
#ifdef __AL_AWM_MODIFY__
    // Changed: 17.09.2026 — Incremental designs_vlnv register; no clearCache/resetModels.
    virtual void SearchForIPXactFiles(const VLNV& vlnv) override final;
#endif

    /*! Get list of vlnvs that are needed by given document.
     *
     * This function takes an IP-Xact document and searches it and returns list
     * of all vlnvs that are needed by that document. Function also searches
     * all possible sub vlnvs that need other vlnvs and adds them to the list.
     * The list doesn't contain single vlnv twice.
     *
     *      @param [in] vlnv Reference to the vlnv that is used as starting point for the search.
     *      @param [out] list Reference to the list where all vlnvs are added to.
     *
     *      @return List containing all vlnvs that are referenced in any of the documents.
     */
     virtual void getNeededVLNVs(VLNV const& vlnv, QList<VLNV>& list) override final;

     /*! Get list of files that are needed by the given document.
     *
     * This function returns a list of file paths that are converted as
     * absolute file paths to the needed files. This function searches files
     * only from this document, it does not search possible subcomponents.
     *
     *      @param [in] vlnv    Reference to the vlnv that is used for the search.
     *      @param [out] list   The files are appended to the list if they are not already on the list.
     */
     virtual void getDependencyFiles(VLNV const& vlnv, QStringList& list) override final;

     /*! Get the library tree's root item
     *
     *      @return The root item.
     */
     virtual LibraryItem const* getTreeRoot() const override final;

     /*! Get the document type of given vlnv.
     * 
     * If vlnv is not found in the library then VLNV::INVALID is returned.
     *
     *      @param [in] vlnv Specifies the document that's type is wanted.
     *
     *      @return Type of the document.
    */
    virtual VLNV::IPXactType getDocumentType(VLNV const& vlnv) override final;

    /*! Count how many times the given component is instantiated in the library.
     *
     *      @param [in] vlnv Identifies the component that's instances are searched.
     *
     *      @return Number of found instances.
     */
    virtual int referenceCount(VLNV const& vlnv) const override final;

    /*! Get the items that have referenced the given vlnv in their meta data.
     *
     *      @param [out] list           The search results.
     *      @param [in] vlnvToSearch    Identifies the item to search for.
     * 
     *      @return Number of owners found.
    */
    virtual int getOwners(QList<VLNV>& list, VLNV const& vlnvToSearch) const override final;

    /*! Get the items that are needed by the specified item.
     *
     *      @param [in] list QList where the search results are appended.
     *      @param [in] vlnvToSearch Identifies the item thats child-items are wanted.
     *
     *      @return int The number of found children.
    */
    virtual int getChildren(QList<VLNV>& list, VLNV const& vlnvToSearch) const override final;

    /*! Get the VLNV of the design for a given hierarchy reference.
     *
     * This function can be used by calling it with a hierarchy reference found
     * if a component's hierarchical view. Function checks if the reference is
     * directly for a design and returns the design vlnv. If reference is for a
     * configuration then the design vlnv is searched from the configuration and
     * design vlnv is returned. If design is not found then invalid vlnv is 
     * returned.
     * 
     *      @param [in] hierarchyRef The hierarchical reference obtained from component's view.
     *
     *      @return VLNV The vlnv identifying the design object.
    */
    virtual VLNV getDesignVLNV(VLNV const& hierarchyRef) override final;

    /*! Get pointer to the design for a given hierarchy reference.
     * 
     * * This function can be used by calling it with a hierarchy reference found
     * if a component's hierarchical view. Function checks if the reference is
     * directly for a design and returns the design pointer. If reference is for a
     * configuration then the design vlnv is searched from the configuration and
     * design pointer is returned. If design is not found then null pointer is 
     * returned.
     * 
     *      @param [in] hierarchyRef The hierarchical reference obtained from component's view.
     *
     *      @return QSharedPointer<AL_IPXACTModels::Design> The design.
    */
    virtual QSharedPointer<AL_IPXACTModels::Design> getDesign(VLNV const& hierarchyRef) override final;

    /*! Check if the identified object is in valid state.
     *
     *      @param [in] vlnv Identifies the object to check.
     *
     *      @return bool True if the object was valid. False if invalid or object was not found in library.
    */
    virtual bool isValid(VLNV const& vlnv) override final;

    ProjectTreeExModel* getModel();

    /*!
     *  Find errors in the given document.
     *
     *      @param [in] document           The document to check.
     *      @param [in] documentPath       The path to the document file on disk.
     *
     *      @return List of errors in the document.
     */
    QVector<QString> findErrorsInDocument(QSharedPointer<AL_IPXACTModels::Document> document, QString const& path);

    virtual const QString getType() const override final;


    bool writeProjectToFile(Project const& project, VLNV const& vlnv, QString const& directory);

public slots:

    /*! Check the library items for validity
     * 
     * This function automatically removes the invalid library items.
     *
    */
    virtual void onCheckLibraryIntegrity() override final;

    /*! Edit an item in the library
     *
     *      @param [in] vlnv Reference to the vlnv that identifies the object to edit.
     *
    */
    virtual void onEditItem(VLNV const& vlnv) override final;

    /*! Open the specified component design
     *
     *      @param [in] vlnv         Identifies the component that's design is wanted
     *      @param [in] viewName     Identifies the view for the design.
     *
    */
    virtual void onOpenDesign(VLNV const& vlnv, QString const& viewName) override final;
#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)
    virtual void onOpenDesignEx(VLNV const& vlnv, QString const& viewName);
#endif

#if MEMORYDESIGNMENU_SUPPORT_20231229 == 1
    /*!
     *  Opens the memory design of the given HW design.
     *
     *      @param [in] vlnv        The vlnv of the HW design.
     *      @param [in] activeView  The active view of the selected HW design.
     */
    void onOpenMemoryDesign(VLNV const& vlnv, QString const& activeView);
#endif // MEMORYDESIGNMENU_SUPPORT_20231229

#if SWDESIGNMENU_SUPPORT_20231229 == 1
    /*! Open the specified component SW design
     *
     *      @param [in] vlnv Identifies the component that's SW design is wanted
     *
    */
    void onOpenSWDesign(VLNV const& vlnv);
#endif // SWDESIGNMENU_SUPPORT_20231229

#if SYSTEMMENU_SUPPORT_20231229 == 1
    /*! Open the specified component system design
     *
     *      @param [in] vlnv Identifies the component that's system design is wanted
     *
    */
    void onOpenSystemDesign(VLNV const& vlnv);
#endif // MEMORYDESIGNMENU_SUPPORT_20231229

    /*! Remove the specified library object from the library and file system.
     * 
     * This function does not ask user to verify the deletion, it just removes the object and
     * it's xml file. If vlnv is for component the component's files are not removed.
     * 
     *      @param [in] vlnv Identifies the object.
     *
    */
    virtual void removeObject(VLNV const& vlnv) override final;

    /*! Remove the specified library objects from the library and file system.
     * 
     * This function opens a dialog that asks user to confirm the deletion of the objects.
     * 
     *      @param [in] vlnvList Identifies the objects to remove.
     *
    */
    virtual void removeObjects(const QList<VLNV>& vlnvList) override final;

    /*! Call this function before saving several objects to library.
    *
    * When calling this before saving and then using writeModelToFile() the 
    * library is not update between each save operation thus making the program
    * faster.
    * 
    * Be sure to call endSave() after all items are saved.
    */
    virtual void beginSave();

    /*! End the saving operation and update the library.
    *
    * This function must be called always after calling the beginSave().
    */
    virtual void endSave();

signals:


    void progressStatus();

    //! Signal that user wants to open the specified component for editing.
    void openDesign(VLNV const& vlnv, const QString& viewName);

    void openDesignEx(VLNV const& vlnv, const QString& viewName);

#if MEMORYDESIGNMENU_SUPPORT_20231229 == 1
    //! Signal that user wants to open the memory design of the specified component for editing.
    void openMemoryDesign(VLNV const& vlnv, const QString& viewName);
#endif // MEMORYDESIGNMENU_SUPPORT_20231229

#if SWDESIGNMENU_SUPPORT_20231229 == 1
    //! Signal that user wants to open the specified software design for editing.
    void openSWDesign(VLNV const& vlnv, QString const& viewName);
#endif // SWDESIGNMENU_SUPPORT_20231229

#if SYSTEMMENU_SUPPORT_20231229 == 1
    //! Signal that user wants to open a system for editing.
    void openSystemDesign(VLNV const& vlnv, QString const& viewName);
#endif // MEMORYDESIGNMENU_SUPPORT_20231229

    //! Signal that user wants to open specified component for editing
    void openComponent(VLNV const& vlnv);

    //! Create new design
    void createNewDesign();

    //! Signal that the library item specified by vlnv is selected in one of the views.
//    void itemSelected(VLNV const& vlnv);
    void itemSelected(VLNV const& vlnv);

    //! Inform that object has been updated.
    void updatedVLNV(VLNV const& vlnv);

    //! Inform tree model that a vlnv is to be added to the tree.
    void addVLNV(VLNV const& vlnv);

    //! Inform tree model that a vlnv is to be removed from the tree.
    void removeVLNV(VLNV const& vlnv);

    //! Inform both models that the content must be reset.
    void resetModel();

private slots:
    
    /*! This function should be called every time an object is written to disk.
    * 
    * This function makes sure that the library object is displayed correctly 
    * on library views and possible changes made to the object are updated to
    * views.
    * 
    *      @param [in] vlnv Identifies the object that was saved.
    *
    */
    void onItemSaved(VLNV const& vlnv);

public slots:

public:
    // Changed: 18.10.2026 — Drop prjLibInstance. Library lookup uses SetProjectLibraryGetter().
    /*! The constructor
*
*      @param [in] messageChannel  Channel for library errors/information.
*      @param [in] parent  The parent widget of this instance.
* Changed: 31.08.2026 — Restore _ProjectLibrary injection; KactusAPI must not include ProjectLibraryHandler.
*/
    ProjectDesignHandler(MessageMediator* messageChannel, QObject* parent = nullptr);


private:

    //! All relevant data about an IP-XACT document is stored in DocumentInfo.
    struct DocumentInfo
    {
        QSharedPointer<AL_IPXACTModels::Document> document;  //<! The model for the document.
        QString path;                       //<! The path to the file containing the document.
        bool isValid;                       //<! Flag for well-formed content.

        //! Constructor.
        explicit DocumentInfo(QString const& filePath = QString(), 
            QSharedPointer<AL_IPXACTModels::Document> doc = QSharedPointer<AL_IPXACTModels::Document>(),
            bool valid = false): document(doc), path(filePath), isValid(valid) {}
    };

    //! Struct for collecting document statistics e.g. in export.
    struct DocumentStatistics
    {
        int fileCount = 0;
        int documentCount = 0;
    };

    //-----------------------------------------------------------------------------
    // The private functions used by public class methods
    //-----------------------------------------------------------------------------



    //! Connect the signals and slots that keep the data models synchronized.
    void syncronizeModels();

    //! Show error message for VLNV not found in the library.
    void showNotFoundError(VLNV const& vlnv) const;

    //! Adds a IP-XACT document into the library cache.
    bool addObject(QSharedPointer<AL_IPXACTModels::Document> model, QString const& filePath);

    //! Clears the library cache of documents.
    void clearCache();

    //! Loads all available VLNVs into the project cache.
    void loadAvailableVLNVs();

    //! Loads all available verilog into the project cache.
    void loadAvailableVerilogs();

    //! Resets the tree and hierarchy model.
    void resetModels();

    //! Shows the results of the library integrity check.
    void showIntegrityResults() const;

    /*!
     * Removes the given file from the file system.
     *
     *     @param [in] filePath  Path to the file to be removed.
     *
     *     @return True, if the file was successfully removed, otherwise false.
     */
     bool removeFile(QString const& filePath) const;

    /*!
     *  Check if the given document is valid IP-XACT.
     *
     *      @param [in] document           The document to check.
     *      @param [in] documentPath       The path to the document file on disk.
     *
     *      @return True, if the document is valid, otherwise false.
     */
    bool validateDocument(QSharedPointer<AL_IPXACTModels::Document> document, QString const& documentPath);

    // Changed: 18.10.2026 — Project Library side is the registered singleton, not a stored pointer.
    /*!
     * Returns true when VLNV exists in Project Design cache or the Project Library singleton.
     * Added: 24.08.2026
     *
     * Used for dependent-VLNV validation and Design validators so componentInstance
     * references resolved from library/ are accepted without widening documentCache_ scope.
     *
     * @param [in] vlnv VLNV to resolve across Project Design and Project Library.
     * @return True if found in either handler cache.
     */
    bool containsInDesignOrProjectLibrary(VLNV const& vlnv) const;

    /*! Check the validity of VLNV references within a document.
     *
     *      @param [in] document    The document to check.
     *
     *      @return True if the VLVN references are valid, otherwise false.
     */
    bool validateDependentVLNVReferencences(QSharedPointer<AL_IPXACTModels::Document> document);

    /*!
     *  Finds any errors within a given document VLNV references.
     *
     *      @param [in] document    The document whose VLNV references to check.
     *      @param [out] errorList  The list of errors to add any found errors.
     */
    void findErrorsInDependentVLNVReferencences(QSharedPointer<const AL_IPXACTModels::Document> document, QVector<QString>& errorList);

    /*! Check the validity of directory references within a document.
     *
     *      @param [in] document    The document to check.
     *      @param [in] documentPath    The path to the document XML file.
     *
     *      @return True if the directory references are valid, otherwise false.
     */
    bool validateDependentDirectories(QSharedPointer<AL_IPXACTModels::Document> document, QString const& documentPath);

    /*!
     *  Finds any errors within a given document directory references.
     *
     *      @param [in] document        The document whose directory references to check.
     *      @param [in] documentPath    The path to the document XML file.
     *      @param [out] errorList      The list of errors to add any found errors.
     */
    void findErrorsInDependentDirectories(QSharedPointer<const AL_IPXACTModels::Document> document, QString const& documentPath,
        QVector<QString>& errorList);

    /*! Check the validity of file references within a document.
     *
     *      @param [in] document    The document to check.
     *
     *      @return True if the file references are valid, otherwise false.
     */
    bool validateDependentFiles(QSharedPointer<AL_IPXACTModels::Document> document, QString const& documentPath);

    /*!
     *  Finds any errors within a given document file references.
     *
     *      @param [in] document        The document whose file references to check.
     *      @param [in] documentPath    The path to the document XML file.
     *      @param [out] errorList      The list of errors to add any found errors.
     */
    void findErrorsInDependentFiles(QSharedPointer<const AL_IPXACTModels::Document> document, QString const& documentPath,
        QVector<QString>& errorList);

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

#ifdef _DEBUG
    const QString _ClassName = "ProjectDesignHandler";
#endif

    //! Singleton instance. Added: 31.08.2026 — Restored with getInstance()/initialize().
    static ProjectDesignHandler* projectHandler_instance_;
    
    //! Message channel for errors/informations.
    MessageMediator* messageChannel_;

    //! Loads the library content.
    ProjectLoader loader_;

    /*! Cache of documents in the library.
     *
     * Key = VLNV that identifies the library object.
     * Value = Information on the document.
     */
    QMap<VLNV, DocumentInfo> documentCache_;

    //! Checks if the given string is a URL (invalids are allowed) or not.
    QRegularExpressionValidator urlTester_;

    //! Validator for IP-XACT documents in the library.
    QScopedPointer<AL_KactusAPI::Validator::DocumentValidator> validator_;

    //! The model for the tree view
    ProjectTreeExModel* treeModel_;

    //! If true then items are being saved and library is not refreshed
    bool saveInProgress_;

    //! Statistics for library integrity check.
    DocumentStatistics checkResults_;

};

} // end of 'namespace AL_KactusAPI'

