//-----------------------------------------------------------------------------
// File: SWInterfaceDeleteCommand.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 16.02.2016
//
// Description:
// Undo delete command for SW interface in system design.
//-----------------------------------------------------------------------------

#pragma once






class ApiInterface;
class ComInterface;
class Design;


namespace AL_UI
{
    class IGraphicsItemStack;
    class SWInterfaceItem;

    //-----------------------------------------------------------------------------
    //! SWInterfaceDeleteCommand class.
    //-----------------------------------------------------------------------------
    class SWInterfaceDeleteCommand : public QUndoCommand
    {
    public:

        /*!
         *  Constructor.
         *
         *      @param [in] interface           The interface to delete.
         *      @param [in] containingDesign    Design containing the SW interface.
         *      @param [in] component           The component containing the design.
         *      @param [in] parent              The owner of this command.
         */
        SWInterfaceDeleteCommand(SWInterfaceItem* interface, QSharedPointer<AL_IPXACTModels::Design> containingDesign,
            QSharedPointer<AL_IPXACTModels::Component> component, QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~SWInterfaceDeleteCommand();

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
        SWInterfaceDeleteCommand(SWInterfaceDeleteCommand const& rhs);
        SWInterfaceDeleteCommand& operator=(SWInterfaceDeleteCommand const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The interface item.
        SWInterfaceItem* interfaceItem_;

        //! The API interface (if API).
        QSharedPointer<AL_IPXACTModels::ApiInterface> apiInterface_;

        //! The COM interface (if COM).
        QSharedPointer<AL_IPXACTModels::ComInterface> comInterface_;

        //! The parent stack.
        IGraphicsItemStack* parent_;

        //! The graphics scene.
        QGraphicsScene* scene_;

        //! Boolean flag for indicating if the connection should be deleted in the destructor.
        bool del_;

        //! The design containing the interface.
        QSharedPointer<AL_IPXACTModels::Design> containingDesign_;

        //! The component containing the SW interface.
        QSharedPointer<AL_IPXACTModels::Component> containingComponent_;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

