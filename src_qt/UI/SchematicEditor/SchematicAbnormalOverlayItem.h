#pragma once



#include <UI/BuildOptionsH.h>



class QPainter;
class QStyleOptionGraphicsItem;
class QWidget;



namespace AL_UI
{
    class SchematicAbnormalOverlayItem : public QGraphicsItem
    {
    public:
        explicit SchematicAbnormalOverlayItem(QGraphicsItem* parent = nullptr);

        QRectF boundingRect() const override;

        void paint(QPainter* painter,
            const QStyleOptionGraphicsItem* option,
            QWidget* widget = nullptr) override;

        void setIssueSummary(const QString& errorCode,
            const QString& targetKind,
            const QString& targetId);

        QString errorCode() const;
        QString targetKind() const;
        QString targetId() const;

    private:
        QString errorCode_;
        QString targetKind_;
        QString targetId_;
    };
}



