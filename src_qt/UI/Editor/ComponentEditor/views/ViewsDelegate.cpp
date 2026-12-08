
//-----------------------------------------------------------------------------
// File: ViewsDelegate.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 27.07.2015
//
// Description:
// The delegate that provides editors to edit the views summary.
//-----------------------------------------------------------------------------
#include <UI/BuildOptions.h>

#include "ViewsDelegate.h"
#include "ViewColumns.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ViewsDelegate::ViewsDelegate()
    //-----------------------------------------------------------------------------
    ViewsDelegate::ViewsDelegate(QObject* parent): MultilineDescriptionDelegate(parent)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ViewsDelegate::~ViewsDelegate()
    //-----------------------------------------------------------------------------
    ViewsDelegate::~ViewsDelegate()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ViewsDelegate::descriptionColumn()
    //-----------------------------------------------------------------------------
    int ViewsDelegate::descriptionColumn() const
    {
        return ViewColumns::DESCRIPTION_COLUMN;
    }

}; // end of 'namespace AL_UI'