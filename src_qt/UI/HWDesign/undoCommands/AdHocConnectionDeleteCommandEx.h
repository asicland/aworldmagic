//-----------------------------------------------------------------------------
// File: AdHocConnectionDeleteCommandEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 04.02.2016
//
// Description:
// Undo command for removing a AdHocConnection in design diagram.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <IPXACTModels/generaldeclarations.h>

#include <QObject>
#include <QSharedPointer>
#include <QUndoCommand>



class PortMap;



namespace AL_UI
{
    class AdHocConnectionItemEx;
    class DesignDiagramEx;

    //-----------------------------------------------------------------------------
    //! Undo command for removing a AdHocConnection in design diagram.
    //-----------------------------------------------------------------------------
    class AdHocConnectionDeleteCommandEx : public QUndoCommand
    {
    public:

        /*!
         *  The constructor.
         *
         *      @param [in] diagram             The diagram containing the AdHocConnection item.
         *      @param [in] adHocConnection     The AdHocConnection to remove.
         *      @param [in] parent              The parent command.
         */
        AdHocConnectionDeleteCommandEx(DesignDiagramEx* diagram, AdHocConnectionItemEx* AdHocConnection,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~AdHocConnectionDeleteCommandEx();

        /*!
         *  Undoes the command.
         */
        virtual void undo();

        /*!
         *  Redoes the command.
         */
        virtual void redo();

    private:
        // Disable copying.
        AdHocConnectionDeleteCommandEx(AdHocConnectionDeleteCommandEx const& rhs);
        AdHocConnectionDeleteCommandEx& operator=(AdHocConnectionDeleteCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The connection.
        AdHocConnectionItemEx* adHocConnection_;

        //! The port maps for the hierarchical end point (if any).
        QList< QSharedPointer<PortMap> > portMaps_;

        //! The graphics scene.
        DesignDiagramEx* diagram_;

        //! Boolean flag for indicating if the AdHocConnection should be deleted in the destructor.
        bool del_;
    };
}



