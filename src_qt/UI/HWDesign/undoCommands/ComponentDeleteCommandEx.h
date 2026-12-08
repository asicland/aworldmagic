//-----------------------------------------------------------------------------
// File: ComponentDeleteCommandEx.h
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <QUndoCommand>
#include <QObject>



namespace AL_UI
{
    class ComponentItemEx;
    class ConnectionEndpointEx;
    class DesignDiagramEx;
    class HWComponentItemEx;

    //-----------------------------------------------------------------------------
    //! Undo command for removing a component item in a design diagram.
    //-----------------------------------------------------------------------------
    class ComponentDeleteCommandEx : public QObject, public QUndoCommand
    {
        Q_OBJECT

    public:

        /*!
         *  The constructor.
         *
         *      @param [in] diagram     The diagram containing the component item.
         *      @param [in] component   The component item to remove.
         *      @param [in] parent      The parent command.
         */
        ComponentDeleteCommandEx(DesignDiagramEx* diagram, HWComponentItemEx* component,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~ComponentDeleteCommandEx();

        /*!
         *  Undoes the command.
         */
        virtual void undo();

        /*!
         *  Redoes the command.
         */
        virtual void redo();

    signals:

        void componentInstantiated(ComponentItemEx*);
        void componentInstanceRemoved(ComponentItemEx*);

    private:
        ComponentDeleteCommandEx(ComponentDeleteCommandEx const& rhs);
        ComponentDeleteCommandEx& operator=(ComponentDeleteCommandEx const& rhs);

        void createTieOffDeleteCommand(ConnectionEndpointEx* endPoint);

        HWComponentItemEx* componentItem_;
        DesignDiagramEx* diagram_;
        bool del_;
    };
}



