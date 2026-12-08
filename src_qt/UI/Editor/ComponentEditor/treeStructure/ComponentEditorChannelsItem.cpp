#include <Global/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorChannelsItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 09.05.2012
//
// Description:
// The channels-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorChannelsItem.h"

#include <IPXACTModels/Component/Component.h>

#include <IPXACTModels/Component/validators/ChannelValidator.h>

#include <UI/Editor/ComponentEditor/channels/channelseditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorChannelsItem::ComponentEditorChannelsItem()
    //-----------------------------------------------------------------------------
    ComponentEditorChannelsItem::ComponentEditorChannelsItem(ComponentEditorTreeModel* model,
    LibraryInterface* libHandler,
    QSharedPointer<Component> component,
    QSharedPointer<ExpressionParser> expressionParser,
    ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
    channels_(component->getChannels()),
    validator_(new ChannelValidator(expressionParser, component->getBusInterfaces()))
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorChannelsItem::~ComponentEditorChannelsItem()
    //-----------------------------------------------------------------------------
    ComponentEditorChannelsItem::~ComponentEditorChannelsItem()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorChannelsItem::getFont()
    //-----------------------------------------------------------------------------
    QFont ComponentEditorChannelsItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(!channels_->isEmpty());
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorChannelsItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorChannelsItem::text() const
    {
        return tr("Channels");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorChannelsItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorChannelsItem::editor()
    {
        if (!editor_)
        {
            editor_ = new ChannelsEditor(component_, libHandler_, validator_);
            editor_->setProtection(locked_);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM slot.
            connect(editor_, &ChannelsEditor::contentChanged, this, &ComponentEditorItem::slotEditorChanged, Qt::UniqueConnection);
        }

        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorChannelsItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorChannelsItem::getTooltip() const
    {
        return tr("Contains the channels specified for the component");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorChannelsItem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorChannelsItem::isValid() const 
    {
        if (!channels_->isEmpty())
        {
            QVector<QString> channelNames;
            QVector<QString> interfaceNames;
            foreach (QSharedPointer<Channel> channel, *channels_)
            {
                if (channelNames.contains(channel->name()) || !validator_->validate(channel))
                {
                    return false;
                }
                else
                {
                    channelNames.append(channel->name());
                    foreach (QString const& busInterface, channel->getInterfaces())
                    {
                        if (interfaceNames.contains(busInterface))
                        {
                            return false;
                        }

                        interfaceNames.append(busInterface);
                    }
                }
            }
        }

        return true;
    }

}; // end of 'namespace AL_UI'
