#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicDesignDiagramColorProfile.h>
#include <UI/SchematicEditor/SchematicPortItem.h>
#include <UI/SchematicEditor/SchematicBlockTitleRenderer.h>



class QPainter;
class QStyleOptionGraphicsItem;
class QWidget;



namespace AL_UI
{
    class SchematicComponentBlockItem : public QGraphicsItem
    {
    public:
        struct PortProjectionSpec
        {
            QString label;
            QString connectorId;
            QString interfacePath;
            SchematicPortItem::VisualMode mode;
            SchematicPortItem::VisualDirection direction;
        };

        explicit SchematicComponentBlockItem(const QString& title, const QStringList& portNames, QGraphicsItem* parent = nullptr);
        explicit SchematicComponentBlockItem(const QString& title, const QList<PortProjectionSpec>& portProjections, QGraphicsItem* parent = nullptr);
        virtual ~SchematicComponentBlockItem();

        QRectF boundingRect() const override;
        void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget = nullptr) override;

        QString title() const;
        QRectF blockRect() const;
        QList<SchematicPortItem*> portItems() const;
        void setComponentInstanceId(const QString& componentInstanceId);
        QString componentInstanceId() const;
        QList<PortProjectionSpec> portProjectionSpecs() const;
        void setAbnormalVisualState(bool enabled, const QString& errorCode = QString());
        void clearAbnormalVisualState();
        bool hasAbnormalVisualState() const;
        QString abnormalVisualErrorCode() const;
        void setDesignDiagramColorProfile(const SchematicDesignDiagramColorProfile& profile);

    protected:
        struct GeometryMetrics
        {
            qreal width;
            qreal height;
            qreal titleHeight;
            qreal bodyTop;
            qreal leftColumnWidth;
            qreal rightColumnWidth;
            qreal rowHeight;
            qreal outerPadding;
            qreal columnGap;
            qreal portZoneTop;
        };

        virtual QString defaultTitle() const;
        virtual QColor frameColor() const;
        virtual QColor bodyColor() const;
        virtual QColor titleBandColor() const;
        virtual QStringList initialPortNames() const;

        virtual SchematicPortItem::VisualMode portModeForIndex(int index) const;
        virtual SchematicPortItem::VisualDirection portDirectionForIndex(int index) const;
        virtual bool reversePortOrientation() const;

        void rebuildGeometry();
        void setIdentityKind(int kind);
        SchematicDesignDiagramColorProfile colorProfile_;

    private:
        GeometryMetrics computeMetrics() const;
        void ensurePorts();
        void layoutPorts(const GeometryMetrics& metrics);
        bool isBusInterfaceProjection(int index) const;

    private:
        QString title_;
        QStringList portNames_;
        QList<PortProjectionSpec> portProjectionSpecs_;
        QList<SchematicPortItem*> ports_;
        QRectF boundingRect_;
        SchematicBlockTitleRenderer titleRenderer_;
        bool abnormalVisualState_;
        QString abnormalVisualErrorCode_;
    };
}



