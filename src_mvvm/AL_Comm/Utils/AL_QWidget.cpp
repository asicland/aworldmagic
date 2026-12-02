#include <AL_Comm/BuildOptions.h>
#include "AL_QWidget.h"


namespace AL_Comm
{
    namespace Utils
    {

        bool AL_QWidget::IsGlobalPosIn(const QWidget* widget, const QPoint& pos)
        {
            Q_ASSERT(widget!=nullptr);

            const QRect tabAreaRect = widget->rect();
            const QPoint topLeft = widget->mapToGlobal(tabAreaRect.topLeft());
            const QRect rect(topLeft, tabAreaRect.size());
            return rect.contains(pos);
        }

        bool AL_QWidget::MoveTabByIndex(QTabWidget* from, int index, QTabWidget* to)
        {
            if (from == nullptr || to == nullptr || from == to) {
                return false;
            }

            if (index < 0 || index >= from->count()) {
                return false;
            }

            QWidget* tabPage = from->widget(index);
            const QString label = from->tabText(index);

            const bool fromSignalsBlocked = from->blockSignals(true);
            from->removeTab(index);
            from->blockSignals(fromSignalsBlocked);

            const int newIndex = to->addTab(tabPage, label);
            to->setCurrentIndex(newIndex);
            
            return true;
        }

        
    } // end of 'namespace Utils'
} // end of 'namespace AL_Comm'