//-----------------------------------------------------------------------------
// File: AdHocConnectionAddCommandEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 02.10.2015
//
// Description:
// <Short description of the class/file contents>
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <QSharedPointer>
#include <QUndoCommand>



class AdHocConnection;
class Design;



namespace AL_UI
{
    class AdHocConnectionItemEx;
    class DesignDiagramEx;

    //-----------------------------------------------------------------------------
    //! AhHocConnectionAddCommand class.
    //-----------------------------------------------------------------------------
    class AdHocConnectionAddCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] diagram     The diagram containing the item.
         *      @param [in] conn        The adhoc connection to add.
         *      @param [in] design      The design containing the adhoc connection.
         *      @param [in] parent      The parent command.
         */
        AdHocConnectionAddCommandEx(DesignDiagramEx* diagram, AdHocConnectionItemEx* conn, QSharedPointer<AL_IPXACTModels::Design> design,
            QUndoCommand* parent = 0);

        //! The destructor.
        ~AdHocConnectionAddCommandEx();

        //! Undoes the command.
        virtual void undo();

        //! Redoes the command.
        virtual void redo();

    private:
        // Disable copying.
        AdHocConnectionAddCommandEx(AdHocConnectionAddCommandEx const& rhs);
        AdHocConnectionAddCommandEx& operator=(AdHocConnectionAddCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The interconnection.
        AdHocConnectionItemEx* connection_;

        //! The diagram containing the added item.
        DesignDiagramEx* scene_;

        //! The design containing the ad hoc connection represented by the item.
        QSharedPointer<AL_IPXACTModels::Design> design_;

        //! Boolean flag for indicating if the connection should be deleted in the destructor.
        bool del_;
    };
}



