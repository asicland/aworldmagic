//-----------------------------------------------------------------------------
// File: ReplaceComponentCommandEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 04.04.2016
//
// Description:
// Undo command for replacing a HW component instance with another one.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <QUndoCommand>
#include <QPointF>



class ComponentInstance;
class Design;



namespace AL_UI
{
    class ComponentItemEx;
    class ConnectionEndpointEx;
    class DesignDiagramEx;
    class GraphicsConnectionEx;
    class HWComponentItemEx;
    class HWConnectionEndPointEx;

    //-----------------------------------------------------------------------------
    //! Undo command for replacing a HW component instance with another one.
    //-----------------------------------------------------------------------------
    class ReplaceComponentCommandEx : public QObject, public QUndoCommand
    {
        Q_OBJECT

    public:

        /*!
         *  The constructor.
         *
         *      @param [in] diagram     The containing design diagram.
         *      @param [in] oldComp     The replaced component.
         *      @param [in] newComp     The new component.
         *      @param [in] diagram     Diagram containing the scene of the component items.
         *      @param [in] parent      Owner of this command.
         */
        ReplaceComponentCommandEx(HWComponentItemEx* oldComp, HWComponentItemEx* newComp, DesignDiagramEx* diagram,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        virtual ~ReplaceComponentCommandEx();

        /*!
         *  Undoes the command.
         */
        virtual void undo();

        /*!
         *  Redoes the command.
         */
        virtual void redo();

    signals:
        //! Emitted when a new component is instantiated to the design.
        void componentInstantiated(ComponentItemEx*);

        //! Emitted when a component instance is removed from the design.
        void componentInstanceRemoved(ComponentItemEx*);

    private:
        // Disable copying.
        ReplaceComponentCommandEx(ReplaceComponentCommandEx const& rhs);
        ReplaceComponentCommandEx& operator=(ReplaceComponentCommandEx const& rhs);

        /*!
         *  Change connections.
         *
         *      @param [in] keepExistingComponent   Flag for existence checking.
         *      @param [in] connectionNames         Names of the changed connections.
         *      @param [in] oldComponentItem        The replaced component.
         *      @param [in] newComponentItem        The new component.
         *      @param [in] diagram                 The containing design diagram.
         */
        void changeConnections(HWComponentItemEx* oldComponentItem, HWComponentItemEx* newComponentItem, QStringList& connectionNames);

        /*!
         *  Create exchange commands for connections between the end points.
         *
         *      @param [in] connectionNames     Names of the changed connections.
         *      @param [in] oldEndpoint         The replaced end point.
         *      @param [in] newEndpoint         The new end point.
         */
        void createConnectionExchangeCommands(ConnectionEndpointEx* oldEndpoint,
            HWConnectionEndPointEx* newEndpoint, QStringList& connectionNames);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The old component to replace.
        QPointF position_;

        //! The new component that replaces the old one.
        HWComponentItemEx* newComp_;

        //! Diagram containing the scene of the component items.
        DesignDiagramEx* diagram_;
    };
}



