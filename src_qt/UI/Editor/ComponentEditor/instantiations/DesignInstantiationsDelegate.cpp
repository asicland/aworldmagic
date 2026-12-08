#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: DesignInstantiationsDelegate.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 29.01.2016
//
// Description:
// The delegate that provides editors to edit the design instantiations summary.
//-----------------------------------------------------------------------------

#include "DesignInstantiationsDelegate.h"
#include "DesignInstantiationColumns.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationsDelegate::DesignInstantiationsDelegate()
    //-----------------------------------------------------------------------------
    DesignInstantiationsDelegate::DesignInstantiationsDelegate(QObject* parent): MultilineDescriptionDelegate(parent)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationsDelegate::~DesignInstantiationsDelegate()
    //-----------------------------------------------------------------------------
    DesignInstantiationsDelegate::~DesignInstantiationsDelegate()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationsDelegate::descriptionColumn()
    //-----------------------------------------------------------------------------
    int DesignInstantiationsDelegate::descriptionColumn() const
    {
        return DesignInstantiationsColumns::DESCRIPTION;
    }

}; // end of 'namespace AL_UI'