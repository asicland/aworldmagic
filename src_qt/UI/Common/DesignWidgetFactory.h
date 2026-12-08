//-----------------------------------------------------------------------------
// File: DesignWidgetFactory.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 11.02.2015
//
// Description:
// Interface for design widget factory.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/Common/DesignWidget.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Interface for constructing design widgets.
    //-----------------------------------------------------------------------------
    class DesignWidgetFactory
    {
        //Q_OBJECT

    public:

        /*!
         *  Destructor.
         */
        virtual ~DesignWidgetFactory() {};

        virtual DesignWidget* makeHWDesignWidget(QWidget* parent = 0) = 0;
    };

}; // end of 'namespace AL_UI'

