//-----------------------------------------------------------------------------
// File: AssociationAddCommand.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 16.06.2014
//
// Description:
// Add command for association items.
//-----------------------------------------------------------------------------

#pragma once






namespace AL_UI
{
    class Association;

    //-----------------------------------------------------------------------------
    //! FloatingItemRemoveCommand class.
    //-----------------------------------------------------------------------------
    class AssociationAddCommand : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] association     The association to add.
         *      @param [in] scene           The scene to add the association to.
         *      @param [in] parent          The parent command.
         */
        AssociationAddCommand(Association* association, QGraphicsScene* scene, QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~AssociationAddCommand();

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
        AssociationAddCommand(AssociationAddCommand const& rhs);
        AssociationAddCommand& operator=(AssociationAddCommand const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The graphics item.
        Association* association_;

        //! The item's parent scene.
        QGraphicsScene* scene_;

        //! Boolean flag for indicating if the items should be deleted in the destructor.
        bool del_;

    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

