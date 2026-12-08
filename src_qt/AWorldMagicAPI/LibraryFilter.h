//-----------------------------------------------------------------------------
// File: LibraryFilter.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 10.03.2015
//
// Description:
// Base class for library filters.
//-----------------------------------------------------------------------------
#pragma once









namespace AL_AwmApi
{
    //-----------------------------------------------------------------------------
    //! Base class for library filters.
    //-----------------------------------------------------------------------------
    class AL_AWMAPI_EXPORT LibraryFilter : public QSortFilterProxyModel
    {
	    Q_OBJECT

    public:

        /*!
         *  The constructor.
         *
         *      @param [in] libraryAccess   Access to the library.
         *      @param [in] parent          The parent object.
         *
         *      @return <Description>.
         */
        LibraryFilter(AL_KactusAPI::LibraryInterface* libraryAccess, QObject *parent = 0);

	    //! The destructor
        virtual ~LibraryFilter() = default;

    public slots:

	    //! Handler for when the text in vendor combobox is changed.
	    void onVendorChanged(QString const& vendorText);

	    //! Handler for when the text in library combobox is changed.
	    void onLibraryChanged(QString const& libraryText);

	    //! Handler for when the text in name combobox is changed.
	    void onNameChanged(QString const& nameText);

	    //! Handler for when the text in version combobox is changed.
	    void onVersionChanged(QString const& versionText);

        //! Handler for when all options are changed.
        void onFiltersChanged(AL_KactusAPI::Utils::FilterOptions const& filters);

	    //! Handler for when firmness options change.
	    void onFirmnessChanged(AL_KactusAPI::Utils::FirmnessOptions const& options);

	    //! Handler for when implementation options change.
	    void onImplementationChanged(AL_KactusAPI::Utils::ImplementationOptions const& options);

	    //! Handler for when type options change.
	    void onTypeChanged(AL_KactusAPI::Utils::TypeOptions const& options);

	    //! Handler for when hierarchy options change.
	    void onHierarchyChanged(AL_KactusAPI::Utils::HierarchyOptions const& options);

        /*!
         *  Handler for changing the filtered tags.
         *
         *      @param [in] filteredTags    The new visible tags.
         */
        void onTagFilterChanged(QVector<AL_IPXACTModels::TagData> filteredTags);

    protected:

	    /*! Checks if the row should be shown in the view or not.
	     *
	     *     @param [in]  sourceRow       Specifies the row number of the item
	     *     @param [in]  sourceParent    Specifies the parent of the item.
	     *
	     *     @return True if item is shown.
	    */
	    virtual bool filterAcceptsRow(int sourceRow, QModelIndex const& sourceParent) const = 0;
    
        /*!
         *  Gets the current firmness filter.
         *
         *      @return The firmness filter.
         */
        AL_KactusAPI::Utils::FirmnessOptions firmness() const;
    
        /*!
         *  Gets the current implementation filter.
         *
         *      @return The implementation filter.
         */
        AL_KactusAPI::Utils::ImplementationOptions implementation() const;
         
        /*!
         *  Gets the current VLNV type filter.
         *
         *      @return The VLNV type filter.
         */   
        AL_KactusAPI::Utils::TypeOptions type() const;

        /*!
         *  Checks if no VLVN filters have been set.
         *
         *      @return True, if all fields of VLNV filters are empty, otherwise false.
         */
        bool hasEmptyVLNVfilter() const;

        //! Check the firmness matching.
	    bool checkFirmness(QSharedPointer<AL_IPXACTModels::Component const> component) const;

	    //! Check the implementation matching.
	    bool checkImplementation(QSharedPointer<AL_IPXACTModels::Component const> component) const;

	    //! Check the hierarchy matching.
	    bool checkHierarchy(QSharedPointer<AL_IPXACTModels::Component const> component) const;

        /*!
         *  Check the tag matching of the selected document.
         *
         *      @param [in] document    The selected document.
         *
         *      @return True, if the tags match the visible tags, false otherwise.
         */
        bool checkTags(QSharedPointer<AL_IPXACTModels::Document const> document) const;

	    /*! Check the list of vlnvs if they match the search rules
	     *
	     *      @param [in]  list Contains the vlnvs to check. 
	     *
	     *      @return True if at least one match is found.
	    */
	    bool checkVLNVs(QVector<VLNV> const& list) const;

        /*!
         *  Get the access to the library.
         *
         *      @return Access to the library.
         */
        AL_KactusAPI::LibraryInterface* getLibraryInterface() const;

    private:

	    //! No copying
	    LibraryFilter(const LibraryFilter& other);

	    //! No assignment
	    LibraryFilter& operator=(const LibraryFilter& other);

        /*!
         *  Check if a document contains the selected tag.
         *
         *      @param [in] document    The selected document.
         *      @param [in] tag         The selected tag.
         *
         *      @return True, if the selected document contains the selected tag, false otherwise.
         */
        bool documentContainsTag(QSharedPointer<AL_IPXACTModels::Document const> document, AL_IPXACTModels::TagData const& tag) const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

	    //! Contains filters for re-usability
	    AL_KactusAPI::Utils::FirmnessOptions firmness_;

	    //! Contains filters for firmness
	    AL_KactusAPI::Utils::ImplementationOptions implementation_;

	    //! Contains filters for type
	    AL_KactusAPI::Utils::TypeOptions type_;
 
	    //! Contains filters for hierarchy
	    AL_KactusAPI::Utils::HierarchyOptions hierarchy_; //!

        //! List of the visible tags.
        QVector<AL_IPXACTModels::TagData> tags_;

	    //! The validator that checks vendor rules
	    QRegularExpressionValidator vendorValidator_;

	    //! The validator that checks library rules
	    QRegularExpressionValidator libraryValidator_;

	    //! The validator that checks name rules
	    QRegularExpressionValidator nameValidator_;

	    //! The validator that checks version rules
	    QRegularExpressionValidator versionValidator_;

	    //! Contains filters for vendor
	    QString vendorFilter_;

	    //! Contains filters for library
	    QString libraryFilter_; 

	    //! Contains filters for name
        QString nameFilter_;  

	    //! Contains filters for version
	    QString versionFilter_; 

        //! Access to the library.
        AL_KactusAPI::LibraryInterface* libraryAccess_;
    };

}; // end of 'namespace AL_UI'


