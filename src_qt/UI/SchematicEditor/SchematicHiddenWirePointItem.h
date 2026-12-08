#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicEndpointIdentity.h>



class QGraphicsSceneHoverEvent;
class QStyleOptionGraphicsItem;



namespace AL_UI
{
    class SchematicHiddenWirePointItem : public QGraphicsItem
    {
    public:
        enum EndpointSide
        {
            SourceEndpoint,
            TargetEndpoint
        };

        explicit SchematicHiddenWirePointItem(const QString& connectionId,
            EndpointSide endpointSide,
            QGraphicsItem* parent = nullptr,
            SchematicEndpointIdentity::Mode endpointMode =
            SchematicEndpointIdentity::ModeUnknown);

        QString connectionId() const;
        EndpointSide endpointSide() const;
        SchematicEndpointIdentity::Mode endpointMode() const;
        void setEndpointMode(SchematicEndpointIdentity::Mode mode);

        QRectF boundingRect() const override;
        QPainterPath shape() const override;
        void paint(QPainter* painter,
            const QStyleOptionGraphicsItem* option,
            QWidget* widget = nullptr) override;

        void setHighlighted(bool highlighted);
        bool isHighlighted() const;
        void setRevealPreviewSelected(bool selected);
        bool isRevealPreviewSelected() const;

    protected:
        void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
        void hoverMoveEvent(QGraphicsSceneHoverEvent* event) override;

    private:
        bool dispatchHoverPreview(QGraphicsSceneHoverEvent* event);

        QString connectionId_;
        EndpointSide endpointSide_;
        SchematicEndpointIdentity::Mode endpointMode_;
        bool highlighted_;
        bool revealPreviewSelected_;
    };
}



