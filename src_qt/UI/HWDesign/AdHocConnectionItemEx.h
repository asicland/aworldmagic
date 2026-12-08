//-----------------------------------------------------------------------------
// File: AdHocConnectionItemEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 02.10.2015
//
// Description:
// Graphical item to represent ad-hoc connections in a design.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/Common/graphicsItems/GraphicsConnectionEx.h>
#include <UI/Common/graphicsItems/GraphicsItemTypes.h>

#include <QGraphicsPathItem>
#include <QGraphicsTextItem>
#include <QUndoCommand>



class AdHocConnection;
class ConnectionRoute;



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    //! Graphical item to represent ad-hoc connections in a design.
    //-----------------------------------------------------------------------------
    class AdHocConnectionItemEx : public GraphicsConnectionEx
    {
        Q_OBJECT

    public:
        enum { Type = GFX_TYPE_DIAGRAM_ADHOC_CONNECTION };

        explicit AdHocConnectionItemEx(QPointF const& p1, QVector2D const& dir1, QPointF const& p2,
            QVector2D const& dir2, DesignDiagramEx* parent);

        AdHocConnectionItemEx(ConnectionEndpointEx* endpoint1, ConnectionEndpointEx* endpoint2,
            QSharedPointer<AL_IPXACTModels::AdHocConnection> adhocConnection, QSharedPointer<AL_IPXACTModels::ConnectionRoute> route,
            DesignDiagramEx* parent);

        virtual ~AdHocConnectionItemEx();

        virtual void setName(QString const& name);

        virtual QString name() const;

        virtual void setDescription(QString const& description);

        virtual QString description() const;

        QSharedPointer<AL_IPXACTModels::AdHocConnection> getAdHocConnection();

        QSharedPointer<AL_IPXACTModels::ConnectionRoute> getRouteExtension() const;

        /*!
         *  Connects the ends of the interconnection.
         *
         *      @remarks There must be valid endpoints below the start and end positions
         *               of the interconnection.
         */
        virtual bool connectEnds();

        /*!
         *  Toggles the connection between normal and off-page.
         */
        virtual void toggleOffPage();

        /*! Set the routing of the interconnection
         *
         */
        virtual void setRoute(QList<QPointF> path);

        /*!
         *  Returns true if the connection is a bus connection. Returns false if it isn't (i.e. it is an ad-hoc
         *  connection).
         */
        bool isBus() const;

        /*!
         *  Get the type of this connection item.
         *
         *      @return Ad hoc connection item type.
         */
        int type() const { return Type; }

        /*!
         *  Change the component reference of a contained interface.
         *
         *      @param [in] oldName     The old component reference.
         *      @param [in] newName     The new component reference.
         */
        virtual void changeConnectionComponentReference(QString const& oldName, QString const& newName);

    private:

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        QSharedPointer<AL_IPXACTModels::AdHocConnection> adHocConnection_;

        QSharedPointer<AL_IPXACTModels::ConnectionRoute> route_;
    };
}



