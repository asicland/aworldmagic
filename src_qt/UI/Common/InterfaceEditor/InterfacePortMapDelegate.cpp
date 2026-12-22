//-----------------------------------------------------------------------------
// File: InterfacePortMapDelegate.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 16.05.2016
//
// Description:
// Delegate for the visualizing port maps of a bus interface.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>

#include "InterfacePortMapDelegate.h"

#include "InterfacePortMapColumns.h"
#include "InterfacePortMapModel.h"







namespace AL_UI
{
    namespace
    {
        namespace Local
        {
            AL_IPXACTModels::ComponentInstance* DesignComponentInstance(QAbstractItemModel* model)
            {
                QAbstractItemModel* sourceModel = model;
                if (auto* proxy = qobject_cast<QSortFilterProxyModel*>(model))
                {
                    sourceModel = proxy->sourceModel();
                }

                if (auto* portMapModel = qobject_cast<InterfacePortMapModel*>(sourceModel))
                {
                    return portMapModel->DesignComponentInstance();
                }

                return nullptr;
            }

            //-----
            // Function: Local::Design()
            // Date: 10.12.2026
            // Returns the diagram design stored by the port-map model.
            //-----
            QSharedPointer<AL_IPXACTModels::Design> Design(QAbstractItemModel* model)
            {
                QAbstractItemModel* sourceModel = model;
                if (auto* proxy = qobject_cast<QSortFilterProxyModel*>(model))
                {
                    sourceModel = proxy->sourceModel();
                }

                if (auto* portMapModel = qobject_cast<InterfacePortMapModel*>(sourceModel))
                {
                    return portMapModel->Design();
                }

                return QSharedPointer<AL_IPXACTModels::Design>();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: InterfacePortMapDelegate::InterfacePortMapDelegate()
    //-----------------------------------------------------------------------------
    InterfacePortMapDelegate::InterfacePortMapDelegate(QObject* parent) :
        QStyledItemDelegate(parent),
        portMapGroupModify_(false),
        portMapGroupState_(Qt::Unchecked)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: InterfacePortMapDelegate::~InterfacePortMapDelegate()
    //-----------------------------------------------------------------------------
    InterfacePortMapDelegate::~InterfacePortMapDelegate()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: InterfacePortMapDelegate::paint()
    //-----------------------------------------------------------------------------
    void InterfacePortMapDelegate::paint(QPainter* painter, QStyleOptionViewItem const& option,
        QModelIndex const& index) const
    {
        // Changed: 10.12.2026 — Draw an sdc push button in the Property column and skip
        // the default text paint for that cell.
        if (index.column() == InterfacePortMapColumns::INTERFACE_PROPERTY)
        {
            QStyleOptionButton buttonOption;
            buttonOption.rect = option.rect.adjusted(2, 2, -2, -2);
            buttonOption.text = QStringLiteral("sdc");
            buttonOption.state = QStyle::State_Enabled | QStyle::State_Raised;
            QApplication::style()->drawControl(QStyle::CE_PushButton, &buttonOption, painter);
            return;
        }

        QStyleOptionViewItem viewItemOption(option);

        if (index.column() == InterfacePortMapColumns::INTERFACE_EXCLUDE)
        {
            QVariant colourVariant = index.data(Qt::BackgroundRole);
            QColor backGroudColor = colourVariant.value<QColor>();

            painter->fillRect(option.rect, backGroudColor);

            const int textMargin = QApplication::style()->pixelMetric(QStyle::PM_FocusFrameHMargin) + 1;

            QRect newRect = QStyle::alignedRect(option.direction, Qt::AlignCenter,
                QSize(option.decorationSize.width() + 5, option.decorationSize.height()),
                QRect(option.rect.x() + textMargin, option.rect.y(),
                    option.rect.width() - (2 * textMargin), option.rect.height()));

            viewItemOption.rect = newRect;
        }

        QStyledItemDelegate::paint(painter, viewItemOption, index);
    }

    //-----------------------------------------------------------------------------
    // Function: InterfacePortMapDelegate::editorEvent()
    //-----------------------------------------------------------------------------
    bool InterfacePortMapDelegate::editorEvent(QEvent* event, QAbstractItemModel* model,
        QStyleOptionViewItem const& option, QModelIndex const& index)
    {
        Q_ASSERT(event);
        Q_ASSERT(model);

        // Changed: 10.12.2026 — Property column sdc button logs the component instance,
        // logical port, and physical port. Handle it before the Exclude check-state path.
        if (index.isValid() && index.column() == InterfacePortMapColumns::INTERFACE_PROPERTY)
        {
            if (event->type() != QEvent::MouseButtonPress && event->type() != QEvent::MouseButtonRelease)
            {
                return false;
            }

            QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() != Qt::LeftButton || !option.rect.contains(mouseEvent->pos()))
            {
                return false;
            }

            if (event->type() == QEvent::MouseButtonRelease)
            {
                const QString instanceName = index.data(Qt::UserRole).toString();
                const QString logicalPort = index.sibling(
                    index.row(),
                    InterfacePortMapColumns::INTERFACE_LOGICAL_NAME).data(Qt::DisplayRole).toString();
                const QString physicalPort = index.sibling(
                    index.row(),
                    InterfacePortMapColumns::INTERFACE_PHYSICAL_NAME).data(Qt::DisplayRole).toString();

                ALOGD(QStringLiteral("instance=%1 logical=%2 physical=%3")
                    .arg(instanceName, logicalPort, physicalPort));

                // Changed: 10.12.2026 — Ask Window to open the SDC port-map dialog.
                // The click ALOGD line above stays unchanged.
                // Changed: 10.12.2026 — Pass the diagram design so Window does not search for it.
                emit AwmSignal2::GetInst()->signalWindowDialogSdcPortMap(
                    Local::DesignComponentInstance(model),
                    logicalPort,
                    physicalPort,
                    Local::Design(model));
            }

            return true;
        }

        // Always reset the ad-hoc group modify flag.
        if (event->type() == QEvent::MouseButtonRelease)
        {
            portMapGroupModify_ = false;
        }

        // Make sure that the item is checkable.
        Qt::ItemFlags flags = model->flags(index);

        if (!(flags & Qt::ItemIsUserCheckable) || !(flags & Qt::ItemIsEnabled))
        {
            return false;
        }

        // Make sure that we have a check state.
        QVariant value = index.data(Qt::CheckStateRole);

        if (!value.isValid())
        {
            return false;
        }

        Qt::CheckState newState = static_cast<Qt::CheckState>(value.toInt());

        // Handle the mouse button events.
        if (event->type() == QEvent::MouseButtonPress)
        {
            const int textMargin = QApplication::style()->pixelMetric(QStyle::PM_FocusFrameHMargin) + 1;

            QRect checkRect = QStyle::alignedRect(option.direction, Qt::AlignCenter,
                option.decorationSize,
                QRect(option.rect.x() + (2 * textMargin), option.rect.y(),
                    option.rect.width() - (2 * textMargin),
                    option.rect.height()));

            if (!checkRect.contains(static_cast<QMouseEvent*>(event)->pos()))
            {
                return false;
            }

            newState = (static_cast<Qt::CheckState>(value.toInt()) == Qt::Checked ? Qt::Unchecked : Qt::Checked);
            portMapGroupModify_ = true;
            portMapGroupState_ = newState;
        }
        else if (event->type() == QEvent::MouseMove)
        {
            if (!portMapGroupModify_ || static_cast<Qt::CheckState>(value.toInt()) == portMapGroupState_)
            {
                return false;
            }

            const int textMargin = QApplication::style()->pixelMetric(QStyle::PM_FocusFrameHMargin) + 1;

            QRect checkRect = QStyle::alignedRect(option.direction, Qt::AlignCenter,
                option.decorationSize,
                QRect(option.rect.x() + (2 * textMargin), option.rect.y(),
                    option.rect.width() - (2 * textMargin),
                    option.rect.height()));

            if (!checkRect.contains(static_cast<QMouseEvent*>(event)->pos()))
            {
                return false;
            }

            newState = portMapGroupState_;
        }
        else if (event->type() == QEvent::KeyPress)
        {
            if (static_cast<QKeyEvent*>(event)->key() != Qt::Key_Space &&
                static_cast<QKeyEvent*>(event)->key() != Qt::Key_Select)
            {
                return false;
            }
        }
        else
        {
            return false;
        }

        return model->setData(index, newState, Qt::CheckStateRole);
    }
};