//-----------------------------------------------------------------------------
// File: DirListManagerModel.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 26.04.2013
//
// Description:
// The model which re-implements the validity check of dir paths.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/Widgets/listManager/ListManagerModel.h>



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! The model which re-implements the validity check of dir paths.
    //-----------------------------------------------------------------------------
    class DirListManagerModel : public ListManagerModel
    {
        Q_OBJECT

    public:

        /*!
         *  The constructor.
         *
         *      @param [in] basePath           Path to start the relative paths from.
         *      @param [in] items              QStringList which contains the items to add.
         *      @param [in] parent             The owner of the model.
         *      @param [in] componentXmlPath   Global Library component XML. Empty keeps project REPO_* roots.
         *                                     Added: 08.12.2026
         */
        // Changed: 08.12.2026 — Optional component XML path selects Global Library REPO_* roots.
        DirListManagerModel(QString const& basePath, QStringList const& items = QStringList(), QObject* parent = 0,
            QString const& componentXmlPath = QString());
        
        //! The destructor.
        virtual ~DirListManagerModel();

        /*!
         *  Get the data stored for the specified item.
         *
         *      @param [in] index   ModelIndex of the wanted item.
         *      @param [in] role    Specifies what kind of data is requested.
         */
        virtual QVariant data(QModelIndex const& index, int role = Qt::DisplayRole) const;

    private:
        
        //! No copying. No assignment.
        DirListManagerModel(const DirListManagerModel& other);
        DirListManagerModel& operator=(const DirListManagerModel& other);

        /*!
         *  Check if the file exists for the given path.
         *
         *      @param [in] relativePath    The path to the file.
         *
         *      @return True, if the path exists, otherwise false.
         */
        bool directoryExistsForPath(QString const& relativePath) const;

        //! The path to start relative paths from.
        QString basePath_;

        //! Global Library component XML. Empty uses project REPO_* roots. Added: 08.12.2026
        QString _ComponentXmlPath;
    };

}; // end of 'namespace AL_UI'

