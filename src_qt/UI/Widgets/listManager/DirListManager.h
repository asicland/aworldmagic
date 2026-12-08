//-----------------------------------------------------------------------------
// File: DirListManager.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 04.02.2011
//
// Description:
// DirListManager can be used to manage a list of relative directory paths.
//-----------------------------------------------------------------------------

#pragma once

#include "ListManager.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! DirListManager can be used to manage a list of relative directory paths.
    //-----------------------------------------------------------------------------
    class DirListManager : public ListManager
    {
        Q_OBJECT

    public:

        /*!
         *  The constructor.
         *
         *      @param [in] title              Title to be set for the QGroupBox
         *      @param [in] basePath           Path to start relative paths from.
         *      @param [in] parent             The owner of this widget.
         *      @param [in] componentXmlPath   Global Library component XML. Empty keeps project REPO_* roots.
         *                                     Added: 08.12.2026
         */
        // Changed: 08.12.2026 — Optional component XML path selects Global Library REPO_* roots.
        DirListManager(QString const& title, QString const& basePath, QWidget *parent = 0,
            QString const& componentXmlPath = QString());

        //! The destructor.
        virtual ~DirListManager();

        /*!
         *  Initialize the directory list manager.
         *
         *  This function must be called after creating the directory list manager and before using it.
         * 
         *      @param [in] items   QStringList that contains the items to add to the widget.
         */
        virtual void initialize(const QStringList& items = QStringList());

    private:
        
        //! No copying. No assignment.
        DirListManager(const DirListManager& other);
        DirListManager& operator=(const DirListManager& other);

        //! Path to start search for relative paths.
        QString basePath_;

        //! Global Library component XML. Empty uses project REPO_* roots. Added: 08.12.2026
        QString _ComponentXmlPath;
    };

}; // end of 'namespace AL_UI'

