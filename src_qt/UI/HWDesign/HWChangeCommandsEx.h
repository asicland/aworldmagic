//-----------------------------------------------------------------------------
// File: HWChangeCommandsEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 5.8.2011
//
// Description:
// Undo change commands for the block diagram.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <IPXACTModels/generaldeclarations.h>

#include <IPXACTModels/Component/PortMap.h>

#include <IPXACTModels/common/DirectionTypes.h>

#include <IPXACTModels/kactusExtensions/ApiInterface.h>

#include <QUndoCommand>
#include <QSharedPointer>
#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QString>
#include <QMap>



class AdHocEnabled;
class ConfigurableElementValue;
class GraphicsColumn;
class GraphicsColumnLayout;

class AdHocConnection;
class ComponentInstance;
class Design;
class HierInterface;
class ViewConfiguration;
class PortReference;
class AbstractionType;



namespace AL_UI
{
    class ActiveBusInterfaceItemEx;
    class ActivePortItemEx;
    class ActiveViewModel;
    class AdHocConnectionItemEx;
    class ComponentItemEx;
    class ConnectionEndpointEx;
    class DesignDiagramEx;
    class GraphicsConnectionEx;
    class HierarchicalBusInterfaceItemEx;
    class HWComponentItemEx;
    class HWConnectionEx;
    class HWConnectionEndpointEx;

    //-----------------------------------------------------------------------------
    //! ComponentChangeNameCommandEx class.
    //-----------------------------------------------------------------------------
    class ComponentChangeNameCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] component   The component.
         *      @param [in] newName     The component's new name.
         *      @param [in] design      Design containing the component instance.
         *      @param [in] parent      The parent command.
         */
        ComponentChangeNameCommandEx(ComponentItemEx* component, QString const& newName, QSharedPointer<AL_IPXACTModels::Design> design,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~ComponentChangeNameCommandEx();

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
        ComponentChangeNameCommandEx(ComponentChangeNameCommandEx const& rhs);
        ComponentChangeNameCommandEx& operator=(ComponentChangeNameCommandEx const& rhs);

        /*!
         *  Renames the component instance and change the component reference in connections.
         *
         *      @param [in] oldReference    The old component reference.
         *      @param [in] newReference    The new component reference.
         */
        void renameInstanceAndConnections(QString const& previousName, QString const& newReference);

        /*!
         *  Change the default name of an ad hoc connection.
         *
         *      @param [in] connection      The selected ad hoc connection.
         *      @param [in] portReference   The reference port of the containing interface.
         *      @param [in] oldReference    Old component reference.
         *      @param [in] newReference    New component reference.
         */
        void changeAdHocConnectionDefaultName(QSharedPointer<AL_IPXACTModels::AdHocConnection> connection, QString const& portReference,
            QString const& oldReference, QString const& newReference);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The diagram component.
        ComponentItemEx* component_;

        //! The component's old name.
        QString oldName_;

        //! The component's new name.
        QString newName_;

        //! Design containing the componnet instance.
        QSharedPointer<AL_IPXACTModels::Design> containingDesign_;
    };

    class ComponentChangeDisplayNameCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] component      The component.
         *      @param [in] newDisplayName The component's new display name.
         *      @param [in] parent         The parent command.
         */
        ComponentChangeDisplayNameCommandEx(ComponentItemEx* component, QString const& newDisplayName,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~ComponentChangeDisplayNameCommandEx();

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
        ComponentChangeDisplayNameCommandEx(ComponentChangeDisplayNameCommandEx const& rhs);
        ComponentChangeDisplayNameCommandEx& operator=(ComponentChangeDisplayNameCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The diagram component.
        ComponentItemEx* component_;

        //! The component's old display name.
        QString oldDisplayName_;

        //! The component's new display name.
        QString newDisplayName_;
    };

    class ComponentChangeDescriptionNameCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] component      The component.
         *      @param [in] newDescription The component's new description.
         *      @param [in] parent         The parent command.
         */
        ComponentChangeDescriptionNameCommandEx(ComponentItemEx* component, QString const& newDescription,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~ComponentChangeDescriptionNameCommandEx();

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
        ComponentChangeDescriptionNameCommandEx(ComponentChangeDescriptionNameCommandEx const& rhs);
        ComponentChangeDescriptionNameCommandEx& operator=(ComponentChangeDescriptionNameCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The diagram component.
        ComponentItemEx* component_;

        //! The component's old display name.
        QString oldDescription_;

        //! The component's new display name.
        QString newDescription_;
    };

    class ComponentActiveViewChangeCommandEx : public QUndoCommand
    {
    public:

        /*!
         *  The constructor
         *
         *      @param [in] instanceName        The name of the component instance
         *      @param [in] oldActiveView       The name of the previous active view.
         *      @param [in] newActiveView       The name of the new active view.
         *      @param [in] activeViewModel     Pointer to the model that manages the active views.
         *      @param [in] parent              Pointer to the parent command.
         */
        ComponentActiveViewChangeCommandEx(const QString& instanceName, QString const& oldActiveView,
            QString const& newActiveView, ActiveViewModel* activeViewModel, QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~ComponentActiveViewChangeCommandEx();

        // Disable copying.
        ComponentActiveViewChangeCommandEx(ComponentChangeNameCommandEx const& rhs) = delete;
        ComponentActiveViewChangeCommandEx& operator=(ComponentChangeNameCommandEx const& rhs) = delete;

        /*!
         *  Undoes the command.
         */
        virtual void undo();

        /*!
         *  Redoes the command.
         */
        virtual void redo();

    private:

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The component's old active view.
        QString instanceName_;

        //! The component's new name.
        QString newViewName_;

        //! The component's new active view.
        QString oldViewName_;

        //! Pointer to the model that manages the active views.
        ActiveViewModel* activeViewModel_;
    };

    //-----------------------------------------------------------------------------
    //! ComponentPacketizeCommandEx class.
    //-----------------------------------------------------------------------------
    class ComponentPacketizeCommandEx : public QObject, public QUndoCommand
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] diagram     The design diagram containing the packaged component.
         *      @param [in] component   The component to package.
         *      @param [in] vlnv        The VLNV of the packaged component.
         *      @param [in] parent      The parent command.
         */
        ComponentPacketizeCommandEx(DesignDiagramEx* diagram, ComponentItemEx* component, VLNV const& vlnv,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~ComponentPacketizeCommandEx();

        /*!
         *  Undoes the command.
         */
        virtual void undo();

        /*!
         *  Redoes the command.
         */
        virtual void redo();

    signals:
        void contentChanged();

    private:
        // Disable copying.
        ComponentPacketizeCommandEx(ComponentPacketizeCommandEx const& rhs);
        ComponentPacketizeCommandEx& operator=(ComponentPacketizeCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The containing design diagram.
        DesignDiagramEx* diagram_;

        //! The diagram component.
        ComponentItemEx* componentItem_;

        //! The component VLNV.
        VLNV vlnv_;
    };

    //-----------------------------------------------------------------------------
    //! EndpointChangeCommandEx class.
    //-----------------------------------------------------------------------------
    class EndpointChangeCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] endpoint          The diagram connection end point.
         *      @param [in] newInterfaceMode  The end point's new interface mode.
         *      @param [in] parent            The parent command.
         */
        EndpointChangeCommandEx(ConnectionEndpointEx* endpoint,
            General::InterfaceMode newMode,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~EndpointChangeCommandEx();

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
        EndpointChangeCommandEx(EndpointChangeCommandEx const& rhs);
        EndpointChangeCommandEx& operator=(EndpointChangeCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The diagram connection end point.
        ConnectionEndpointEx* endpoint_;

        //! The end point's old interface mode.
        General::InterfaceMode oldMode_;

        //! The end point's new interface mode.
        General::InterfaceMode newMode_;

    };

    //-----------------------------------------------------------------------------
    //! EndpointNameChangeCommandEx class.
    //-----------------------------------------------------------------------------
    class EndpointNameChangeCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] endpoint  The connection endpoint.
         *      @param [in] newName   The endpoint's new name.
         *      @param [in] parent    The parent command.
         */
        EndpointNameChangeCommandEx(ConnectionEndpointEx* endpoint,
            QString const& newName,
            QList<QSharedPointer<AL_IPXACTModels::HierInterface> > activeIntefaces,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~EndpointNameChangeCommandEx();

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
        EndpointNameChangeCommandEx(EndpointNameChangeCommandEx const& rhs);
        EndpointNameChangeCommandEx& operator=(EndpointNameChangeCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The connection endpoint.
        ConnectionEndpointEx* endpoint_;

        //! The endpoint's old name.
        QString oldName_;

        //! The endpoint's new name.
        QString newName_;

        //! The interfaces affected by the name change.
        QList<QSharedPointer<AL_IPXACTModels::HierInterface> > activeIntefaces_;
    };

    //-----------------------------------------------------------------------------
    //! EndpointDescChangeCommandEx class.
    //-----------------------------------------------------------------------------
    class EndpointDescChangeCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] endpoint        The connection endpoint.
         *      @param [in] newDescription  The endpoint's new description.
         *      @param [in] parent          The parent command.
         */
        EndpointDescChangeCommandEx(ConnectionEndpointEx* endpoint, QString const& newDescription,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~EndpointDescChangeCommandEx();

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
        EndpointDescChangeCommandEx(EndpointDescChangeCommandEx const& rhs);
        EndpointDescChangeCommandEx& operator=(EndpointDescChangeCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The connection endpoint.
        ConnectionEndpointEx* endpoint_;

        //! The endpoint's old description.
        QString oldDescription_;

        //! The endpoint's new description.
        QString newDescription_;
    };

    //-----------------------------------------------------------------------------
    //! EndpointDependencyDirectionChangeCommandEx class.
    //-----------------------------------------------------------------------------
    class EndpointDependencyDirectionChangeCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] endpoint  The connection endpoint.
         *      @param [in] newDir    The endpoint's new dependency direction.
         *      @param [in] parent    The parent command.
         */
        EndpointDependencyDirectionChangeCommandEx(ConnectionEndpointEx* endpoint, AL_IPXACTModels::DependencyDirection newDir,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~EndpointDependencyDirectionChangeCommandEx();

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
        EndpointDependencyDirectionChangeCommandEx(EndpointDependencyDirectionChangeCommandEx const& rhs);
        EndpointDependencyDirectionChangeCommandEx& operator=(EndpointDependencyDirectionChangeCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The connection endpoint.
        ConnectionEndpointEx* endpoint_;

        //! The endpoint's old dependency direction.
        AL_IPXACTModels::DependencyDirection oldDir_;

        //! The endpoint's new dependency direction.
        AL_IPXACTModels::DependencyDirection newDir_;
    };

    //-----------------------------------------------------------------------------
    //! EndpointComDirectionChangeCommandEx class.
    //-----------------------------------------------------------------------------
    class EndpointComDirectionChangeCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] endpoint  The connection endpoint.
         *      @param [in] newDir    The endpoint's new COM direction.
         *      @param [in] parent    The parent command.
         */
        EndpointComDirectionChangeCommandEx(ConnectionEndpointEx* endpoint, AL_IPXACTModels::DirectionTypes::Direction newDir,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~EndpointComDirectionChangeCommandEx();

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
        EndpointComDirectionChangeCommandEx(EndpointComDirectionChangeCommandEx const& rhs);
        EndpointComDirectionChangeCommandEx& operator=(EndpointComDirectionChangeCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The connection endpoint.
        ConnectionEndpointEx* endpoint_;

        //! The endpoint's old COM direction.
        AL_IPXACTModels::DirectionTypes::Direction oldDir_;

        //! The endpoint's new COM direction.
        AL_IPXACTModels::DirectionTypes::Direction newDir_;
    };

    //-----------------------------------------------------------------------------
    //! EndpointTransferTypeChangeCommandEx class.
    //-----------------------------------------------------------------------------
    class EndpointTransferTypeChangeCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] endpoint  The connection endpoint.
         *      @param [in] newDir    The endpoint's new COM data type.
         *      @param [in] parent    The parent command.
         */
        EndpointTransferTypeChangeCommandEx(ConnectionEndpointEx* endpoint, QString const& newTransferType,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~EndpointTransferTypeChangeCommandEx();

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
        EndpointTransferTypeChangeCommandEx(EndpointTransferTypeChangeCommandEx const& rhs);
        EndpointTransferTypeChangeCommandEx& operator=(EndpointTransferTypeChangeCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The connection endpoint.
        ConnectionEndpointEx* endpoint_;

        //! The endpoint's old COM data type.
        QString oldTransferType_;

        //! The endpoint's new COM direction.
        QString newTransferType_;
    };

    //-----------------------------------------------------------------------------
    //! EndpointPropertyValuesChangeCommandEx class.
    //-----------------------------------------------------------------------------
    class EndpointPropertyValuesChangeCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] endpoint   The connection endpoint.
         *      @param [in] newValues  The endpoint's new property values.
         *      @param [in] parent     The parent command.
         */
        EndpointPropertyValuesChangeCommandEx(ConnectionEndpointEx* endpoint,
            QMap<QString, QString> const& newValues,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~EndpointPropertyValuesChangeCommandEx();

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
        EndpointPropertyValuesChangeCommandEx(EndpointPropertyValuesChangeCommandEx const& rhs);
        EndpointPropertyValuesChangeCommandEx& operator=(EndpointPropertyValuesChangeCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The connection endpoint.
        ConnectionEndpointEx* endpoint_;

        //! The endpoint's old property values.
        QMap<QString, QString> oldValues_;

        //! The endpoint's new property values.
        QMap<QString, QString> newValues_;
    };

    //-----------------------------------------------------------------------------
    //! EndPointTypesCommandEx class.
    //-----------------------------------------------------------------------------
    class EndPointTypesCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] endpoint    The diagram connection end point.
         *      @param [in] busType     The end point's current bus type.
         *      @param [in] absType     The end point's current abs type.
         *      @param [in] activeView  The active view of the containing item.
         *      @param [in] parent      The parent command.
         */
        EndPointTypesCommandEx(ConnectionEndpointEx* endpoint, VLNV const& busType, VLNV const& absType,
            QString const& activeView, QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~EndPointTypesCommandEx();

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
        EndPointTypesCommandEx(EndPointTypesCommandEx const& rhs);
        EndPointTypesCommandEx& operator=(EndPointTypesCommandEx const& rhs);

        void setTypes(VLNV const& busType, VLNV const& absType);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The diagram connection end point.
        ConnectionEndpointEx* endpoint_;

        //! The end point's old bus type.
        VLNV oldBusType_;

        //! The end point's old abs type.
        VLNV oldAbsType_;

        //! The end point's new bus type.
        VLNV newBusType_;

        //! The end point's new abs type.
        VLNV newAbsType_;

        //! The active view of the containing item.
        QString activeView_;
    };

    //-----------------------------------------------------------------------------
    //! EndPointPortMapCommandEx class.
    //-----------------------------------------------------------------------------
    class EndPointPortMapCommandEx : public QUndoCommand
    {
    public:
        /*!
         *  Constructor.
         *
         *      @param [in] endpoint          The diagram connection end point.
         *      @param [in] newPortMaps       The new port maps for the end point.
         *      @param [in] parent            The parent command.
         */
        EndPointPortMapCommandEx(ConnectionEndpointEx* endpoint,
            QList< QSharedPointer<AL_IPXACTModels::PortMap> > newPortMaps,
            QUndoCommand* parent = 0);

        /*!
         *  Destructor.
         */
        ~EndPointPortMapCommandEx();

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
        EndPointPortMapCommandEx(EndPointPortMapCommandEx const& rhs);
        EndPointPortMapCommandEx& operator=(EndPointPortMapCommandEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The diagram connection end point.
        ConnectionEndpointEx* endpoint_;

        //! The currently active abstraction type.
        QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction_;

        //! The end point's old port maps.
        QList< QSharedPointer<AL_IPXACTModels::PortMap> > oldPortMaps_;

        //! The end point's new port maps.
        QList< QSharedPointer<AL_IPXACTModels::PortMap> > newPortMaps_;
    };
}



