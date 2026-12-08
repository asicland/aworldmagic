//-----------------------------------------------------------------------------
// File: TagSelectorContainer.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 03.09.2019
//
// Description:
// Container for tag selectors.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/Widgets/tagEditor/TagContainer.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
//! Container for tag selectors.
//-----------------------------------------------------------------------------
class TagSelectorContainer : public TagContainer
{
    Q_OBJECT

public:

    /*!
     *  The constructor.
     *
     *      @param [in] parent   The parent widget.
     */
    TagSelectorContainer(QWidget* parent);

    /*!
     *  The destructor.
     */
    virtual ~TagSelectorContainer() = default;

private:
    // Disable copying.
    TagSelectorContainer(TagSelectorContainer const& rhs);
    TagSelectorContainer& operator=(TagSelectorContainer const& rhs);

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

