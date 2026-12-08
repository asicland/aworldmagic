#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicComponentBlockItem.h>



namespace AL_UI
{
    class SchematicTopIoBlockItem : public SchematicComponentBlockItem
    {
    public:
        explicit SchematicTopIoBlockItem(const QStringList& portNames = QStringList(), QGraphicsItem* parent = nullptr);
        explicit SchematicTopIoBlockItem(
            const QList<SchematicComponentBlockItem::PortProjectionSpec>& portProjections,
            QGraphicsItem* parent = nullptr);
        void setTopIoIdentity(const QString& topIoIdentity);
        QString topIoIdentity() const;

    protected:
        QString defaultTitle() const override;
        QColor frameColor() const override;
        QColor bodyColor() const override;
        QColor titleBandColor() const override;
        QStringList initialPortNames() const override;
        bool reversePortOrientation() const override;
    };
}



