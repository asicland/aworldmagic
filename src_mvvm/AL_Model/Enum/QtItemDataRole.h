#pragma once

#include <AL_Model/BuildOptionsH.h>

namespace AL_Model
{
    namespace Enum
    {
        class AL_MODEL_EXPORT QtItemDataRole : public QObject
        {
            Q_OBJECT

        public:
            explicit QtItemDataRole(QObject* parent = nullptr);

            // Expose enum values as properties for easy access in QML
            Q_PROPERTY(int DisplayRole READ getDisplayRole CONSTANT)
            Q_PROPERTY(int DecorationRole READ getDecorationRole CONSTANT)
            Q_PROPERTY(int EditRole READ getEditRole CONSTANT)
            Q_PROPERTY(int ToolTipRole READ getToolTipRole CONSTANT)
            Q_PROPERTY(int StatusTipRole READ getStatusTipRole CONSTANT)
            Q_PROPERTY(int WhatsThisRole READ getWhatsThisRole CONSTANT)
            Q_PROPERTY(int FontRole READ getFontRole CONSTANT)
            Q_PROPERTY(int TextAlignmentRole READ getTextAlignmentRole CONSTANT)
            Q_PROPERTY(int BackgroundRole READ getBackgroundRole CONSTANT)
            Q_PROPERTY(int ForegroundRole READ getForegroundRole CONSTANT)
            Q_PROPERTY(int CheckStateRole READ getCheckStateRole CONSTANT)
            Q_PROPERTY(int AccessibleTextRole READ getAccessibleTextRole CONSTANT)
            Q_PROPERTY(int AccessibleDescriptionRole READ getAccessibleDescriptionRole CONSTANT)
            Q_PROPERTY(int SizeHintRole READ getSizeHintRole CONSTANT)
            Q_PROPERTY(int InitialSortOrderRole READ getInitialSortOrderRole CONSTANT)
            Q_PROPERTY(int DisplayPropertyRole READ getDisplayPropertyRole CONSTANT)
            Q_PROPERTY(int DecorationPropertyRole READ getDecorationPropertyRole CONSTANT)
            Q_PROPERTY(int ToolTipPropertyRole READ getToolTipPropertyRole CONSTANT)
            Q_PROPERTY(int StatusTipPropertyRole READ getStatusTipPropertyRole CONSTANT)
            Q_PROPERTY(int WhatsThisPropertyRole READ getWhatsThisPropertyRole CONSTANT)
            Q_PROPERTY(int UserRole READ getUserRole CONSTANT)

            int getDisplayRole() const { return static_cast<int>(Qt::DisplayRole); }
            int getDecorationRole() const { return static_cast<int>(Qt::DecorationRole); }
            int getEditRole() const { return static_cast<int>(Qt::EditRole); }
            int getToolTipRole() const { return static_cast<int>(Qt::ToolTipRole); }
            int getStatusTipRole() const { return static_cast<int>(Qt::StatusTipRole); }
            int getWhatsThisRole() const { return static_cast<int>(Qt::WhatsThisRole); }
            int getFontRole() const { return static_cast<int>(Qt::FontRole); }
            int getTextAlignmentRole() const { return static_cast<int>(Qt::TextAlignmentRole); }
            int getBackgroundRole() const { return static_cast<int>(Qt::BackgroundRole); }
            int getForegroundRole() const { return static_cast<int>(Qt::ForegroundRole); }
            int getCheckStateRole() const { return static_cast<int>(Qt::CheckStateRole); }
            int getAccessibleTextRole() const { return static_cast<int>(Qt::AccessibleTextRole); }
            int getAccessibleDescriptionRole() const { return static_cast<int>(Qt::AccessibleDescriptionRole); }
            int getSizeHintRole() const { return static_cast<int>(Qt::SizeHintRole); }
            int getInitialSortOrderRole() const { return static_cast<int>(Qt::InitialSortOrderRole); }
            int getDisplayPropertyRole() const { return static_cast<int>(Qt::DisplayPropertyRole); }
            int getDecorationPropertyRole() const { return static_cast<int>(Qt::DecorationPropertyRole); }
            int getToolTipPropertyRole() const { return static_cast<int>(Qt::ToolTipPropertyRole); }
            int getStatusTipPropertyRole() const { return static_cast<int>(Qt::StatusTipPropertyRole); }
            int getWhatsThisPropertyRole() const { return static_cast<int>(Qt::WhatsThisPropertyRole); }
            int getUserRole() const { return static_cast<int>(Qt::UserRole); }
        };
    }
}