//-----------------------------------------------------------------------------
// File: DesignWidgetFactoryImplementation.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 11.02.2015
//
// Description:
// Class for design widget factory.
//-----------------------------------------------------------------------------

#pragma once

#include "DesignWidgetFactory.h"



#include <UI/Common/DesignWidget.h>




namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Class for constructing design widgets.
    //-----------------------------------------------------------------------------
    class AL_UI_EXPORT DesignWidgetFactoryImplementation : public DesignWidgetFactory
    {

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] designInterface                        Enables access to the design.
         *      @param [in] libraryInterface                        Enables access to the library.
         *      @param [in] designAndInstanceParameterFinder    Parameter finder for design parameter reference tree.
         *      @param [in] designParameterFinder               Locates the design parameters.
         */
        DesignWidgetFactoryImplementation(AL_KactusAPI::LibraryInterface* designInterface,
                                          AL_KactusAPI::LibraryInterface* libraryInterface,
                                          QSharedPointer<AL_KactusAPI::MultipleParameterFinder> designAndInstanceParameterFinder,
                                          QSharedPointer<AL_KactusAPI::ListParameterFinder> designParameterFinder);

        /*!
         *  Destructor.
         */
        ~DesignWidgetFactoryImplementation();

        /*!
         *  Make the hardware design widget.
         */
        virtual DesignWidget* makeHWDesignWidget(QWidget* parent = 0);

    private:
        // Disable copying.
        DesignWidgetFactoryImplementation(DesignWidgetFactoryImplementation const& rhs);
        DesignWidgetFactoryImplementation& operator=(DesignWidgetFactoryImplementation const& rhs);

        AL_KactusAPI::LibraryInterface* designInterface_;
        AL_KactusAPI::LibraryInterface* libraryInterface_;

        //! Parameter finder for design parameter reference tree.
        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> designAndInstanceParameterFinder_;

        //! Locates the design parameters.
        QSharedPointer<AL_KactusAPI::ListParameterFinder> designParameterFinder_;
    };

}; // end of 'namespace AL_UI'

