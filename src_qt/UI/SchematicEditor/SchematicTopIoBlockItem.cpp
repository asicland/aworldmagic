#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicTopIoBlockItem.h>

#include <UI/SchematicEditor/SchematicIdentityRole.h>



namespace AL_UI
{
    namespace
    {
        void applyTopIoDisplayOrientation(SchematicTopIoBlockItem* topIoBlock)
        {
            if (topIoBlock == nullptr)
            {
                return;
            }

            for (SchematicPortItem* port : topIoBlock->portItems())
            {
                if (port != nullptr)
                {
                    port->setReverseOrientation(true);
                }
            }
        }
    }

    SchematicTopIoBlockItem::SchematicTopIoBlockItem(const QStringList& portNames, QGraphicsItem* parent)
        : SchematicComponentBlockItem(QStringLiteral("Top I/O"), portNames, parent)
    {
        applyTopIoDisplayOrientation(this);

        setZValue(0.5);

        setIdentityKind(SchematicIdentityRole::TopIoBlock);
    }

    SchematicTopIoBlockItem::SchematicTopIoBlockItem(
        const QList<SchematicComponentBlockItem::PortProjectionSpec>& portProjections,
        QGraphicsItem* parent)
        : SchematicComponentBlockItem(QStringLiteral("Top I/O"), portProjections, parent)
    {
        applyTopIoDisplayOrientation(this);

        setZValue(0.5);

        setIdentityKind(SchematicIdentityRole::TopIoBlock);
    }

    void SchematicTopIoBlockItem::setTopIoIdentity(const QString& topIoIdentity)
    {
        const QString normalized = topIoIdentity.trimmed();

        setData(SchematicIdentityRole::TopIoIdentityRole, normalized);

        //qInfo() << "[PHASE5_1][IDENTITY_ROLE_SET]"
        //    << "kind=TopIoBlock"
        //    << "topIoIdentity=" << normalized;
    }

    QString SchematicTopIoBlockItem::topIoIdentity() const
    {
        return data(SchematicIdentityRole::TopIoIdentityRole).toString().trimmed();
    }

    QString SchematicTopIoBlockItem::defaultTitle() const
    {
        return QStringLiteral("Top I/O");
    }

    QColor SchematicTopIoBlockItem::frameColor() const
    {
        return colorProfile_.topIoBlockOutline;
    }

    QColor SchematicTopIoBlockItem::bodyColor() const
    {
        return colorProfile_.topIoBlockBackground;
    }

    QColor SchematicTopIoBlockItem::titleBandColor() const
    {
        return colorProfile_.topIoTitleBand;
    }

    QStringList SchematicTopIoBlockItem::initialPortNames() const
    {
        QStringList defaults;
        defaults << QStringLiteral("sys_clk")
            << QStringLiteral("sys_rst_n")
            << QStringLiteral("uart_rx")
            << QStringLiteral("uart_tx");

        return defaults;
    }

    bool SchematicTopIoBlockItem::reversePortOrientation() const
    {
        return true;
    }
}
