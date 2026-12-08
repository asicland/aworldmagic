//-----------------------------------------------------------------------------
// File: ComponentItemEx.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 6.11.2011
//
// Description:
// Base class for all graphics items that represent an IP-XACT component.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/Common/diagramgrid.h>

#include <UI/Common/Association/Associable.h>

//#include <QGraphicsRectItem>
//#include <QSharedPointer>



class AL_IPXACTModels::Component;
class AL_IPXACTModels::ComponentInstance;
class AL_KactusAPI::LibraryInterface;



namespace AL_UI
{
    class ConnectionEndpointEx;
    class IGraphicsItemStack;

    //-----------------------------------------------------------------------------
    //! ComponentItemEx class.
    //-----------------------------------------------------------------------------
    class ComponentItemEx : public QObject, public QGraphicsRectItem, public Associable
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] size                      The initial rectangle size.
         *      @param [in] libInterface              The library interface.
         *      @param [in] component                 The actual component.
         *      @param [in] instanceName              The name of the component instance.
         *      @param [in] parent                    The parent graphics item.
         */


        ComponentItemEx(QRectF const& size,
            AL_KactusAPI::LibraryInterface* designInterface,
            AL_KactusAPI::LibraryInterface* libInterface,
            QSharedPointer<AL_IPXACTModels::ComponentInstance> instance,
            QSharedPointer<AL_IPXACTModels::Component> component,
            QGraphicsItem* parent);

        /*!
         *  Destructor.
         */
        virtual ~ComponentItemEx();

        /*!
         *  Updates the component item to reflect the current state of the component model.
         */
        virtual void updateComponent();

        /*!
         *  Updates the size of the component box.
         */
        void updateSize();

        /*!
         *  Returns the height of the component box.
         */
        virtual qreal getHeight();

        /*!
         *  Returns the width of the component box.
         */
        virtual qreal getWidth();

        /*!
         *  Defines the connection point for associations in scene coordinates.
         *
         *      @param [in] otherEnd   The position of the other end connection point.
         *
         *      @return The connection point of the item.
         */
        virtual QPointF connectionPoint(QPointF const& otherEnd = QPointF()) const;

        /*!
         *  Marks the component as a packetized component.
         */
        virtual void setPackaged() = 0;

        /*!
         *  Marks the component as a draft component.
         */
        virtual void setDraft() = 0;

        /*!
         *  Handle the movement of a connection end point item.
         *
         *      @param [in] port    The selected connection end point item.
         */
        virtual void onMovePort(ConnectionEndpointEx* port) = 0;

        /*!
         *  Sets the instance name.
         *
         *      @param [in] newName The instance name to set.
         */
        void setName(QString const& newName);

        /*!
         *  Sets the display name for the component instance.
         *
         *      @param [in] displayName The display name to set.
         */
        void setDisplayName(QString const& displayName);

        /*!
         *  Sets the description of the component instance.
         *
         *      @param [in] description The description to set.
         */
        void setDescription(const QString& description);

        /*!
         *  Returns the instance name.
         */
        QString name() const;

        /*!
         *  Returns the display name of the component instance.
         */
        QString displayName() const;

        /*!
         *  Returns the description of the component instance.
         */
        QString description() const;

        /*!
         *  Returns the IP-XACT component model.
         */
        QSharedPointer<AL_IPXACTModels::Component> componentModel() const;

        /*!
         *  Returns the IP-XACT component instance.
         */
        QSharedPointer<AL_IPXACTModels::ComponentInstance> getComponentInstance() const;

        /*! \brief Get list of views the component has.
         *
         * \return QStringList containing the names of the views for the component.
        */
        QStringList getViews() const;

        /*!
         *  Returns the list of endpoints in the component.
         */
        QList<ConnectionEndpointEx*> getEndpoints() const;

        /*!
         *  Returns the parent graphics item stack.
         */
        IGraphicsItemStack* getParentStack();

        /*! \brief Get the uuid of the instance.
         *
         * \return QString containing uuid.
         */
        QString getUuid() const;

        /*!
         *  Returns the current item size used for schematic persistence.
         */
        QSizeF itemSize() const;

        // The basic width of the components.
        static const int COMPONENTWIDTH = 220;

    signals:
        //! Emitted when an endpoint has been moved.
        void endpointMoved(ConnectionEndpointEx* endpoint);

        //! Sends an error message to the user.
        void errorMessage(const QString& errorMessage) const;

        //! \brief Emitted when the name of the component item changes.
        void nameChanged(QString const& newName, QString const& oldName);

        //! \brief Emitted when the display name changes.
        void displayNameChanged(QString const& newName);

        //! \brief Emitted when the description changes.
        void descriptionChanged(QString const& newDescription);

        //! \brief Emitted when the configurable elements change.
        void confElementsChanged(QMap<QString, QString> const& confElements);

        //! \brief Emitted right before this component is destroyed.
        void destroyed(ComponentItemEx* comp);

        //! Emitted when component geometry should be persisted.
        void geometryPersistenceRequested(ComponentItemEx* comp);

    protected:
        QVariant itemChange(GraphicsItemChange change, const QVariant& value);

        /*!
         *  Returns the design interface.
         */
        AL_KactusAPI::LibraryInterface* getDesignInterface();

        /*!
         *  Returns the library interface.
         */
        AL_KactusAPI::LibraryInterface* getLibraryInterface();

        /*!
         *  Updates the name label with the given text.
         *
         *      @param [in] text The text to display in the label.
         */
        virtual void updateNameLabel(QString const& text);

    private:
        // Disable copying.
        ComponentItemEx(ComponentItemEx const& rhs);
        ComponentItemEx& operator=(ComponentItemEx const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Design interface.
        AL_KactusAPI::LibraryInterface* designInterface_;

        //! The library interface.
        AL_KactusAPI::LibraryInterface* libInterface_;

        //! The component model.
        QSharedPointer<AL_IPXACTModels::Component> component_;

        //! The component instance.
        QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance_;

        //! The name label.
        QGraphicsTextItem* nameLabel_;

    };
}



