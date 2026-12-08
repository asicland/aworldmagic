#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: TagSelectorContainer.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 03.09.2019
//
// Description:
// Container for displayed tags.
//-----------------------------------------------------------------------------

#include "TagSelectorContainer.h"

#include <UI/Widgets/tagEditor/TagLabel.h>
#include <UI/Widgets/tagEditor/TagSelector.h>



namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: TagSelectorContainer::TagSelectorContainer()
//-----------------------------------------------------------------------------
TagSelectorContainer::TagSelectorContainer(QWidget* parent):
    TagContainer(parent)
{

    }

//-----------------------------------------------------------------------------
// Function: TagSelectorContainer::constructTagEditor()
//-----------------------------------------------------------------------------
TagDisplay* TagSelectorContainer::constructTagEditor(TagLabel* editedLabel)
{
        TagSelector* newTagEditor(new TagSelector(editedLabel, this));

        connect(newTagEditor, SIGNAL(acceptChanges(TagLabel*, TagDisplay*)),
            this, SLOT(itemChangesAccepted(TagLabel*, TagDisplay*)), Qt::UniqueConnection);
        connect(newTagEditor, SIGNAL(deleteItem(TagLabel*, TagDisplay*)),
            this, SLOT(itemDeleted(TagLabel*, TagDisplay*)), Qt::UniqueConnection);

        layout()->addWidget(newTagEditor);

        return newTagEditor;
    }

}; // end of 'namespace AL_UI'
