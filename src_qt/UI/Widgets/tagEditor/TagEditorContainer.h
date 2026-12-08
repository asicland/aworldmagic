//-----------------------------------------------------------------------------
// File: TagEditorContainer.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 03.09.2019
//
// Description:
// Container for editable tags.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/Widgets/tagEditor/TagContainer.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
//! Container for editable tags.
//-----------------------------------------------------------------------------
class TagEditorContainer : public TagContainer
{
    Q_OBJECT

public:

    /*!
     *  The constructor.
     *
     *      @param [in] parent   The parent widget.
     */
    TagEditorContainer(QWidget* parent);

    /*!
     *  The destructor.
     */
    virtual ~TagEditorContainer() = default;

private:
    // Disable copying.
    TagEditorContainer(TagEditorContainer const& rhs);
    TagEditorContainer& operator=(TagEditorContainer const& rhs);

    /*!
     *  Construct a tag editor for the selected tag label.
     *
     *      @param [in] editedLabel     The selected tag label.
     *
     *      @return The created tag editor.
     */
    virtual TagDisplay* constructTagEditor(TagLabel* editedLabel) final;
};

}; // end of 'namespace AL_UI'

//-----------------------------------------------------------------------------

