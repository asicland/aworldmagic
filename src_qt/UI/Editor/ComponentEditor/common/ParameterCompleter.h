//-----------------------------------------------------------------------------
// File: ParameterCompleter.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 07.01.2015
//
// Description:
// Completer for selecting parameter references.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Completer for selecting parameter references.
    //-----------------------------------------------------------------------------
    class ParameterCompleter : public QCompleter
    {
        Q_OBJECT
    public:

	    //! The constructor.
	    ParameterCompleter(QObject* parent);

	    //! The destructor.
	    virtual ~ParameterCompleter();

        /*!
         *  Sets the model for the completer and initializes the popup view.
         *
         *      @param [in] model   The model to set.
         */
        void setModel(QAbstractItemModel* model); 


    private:

	    // Disable copying.
	    ParameterCompleter(ParameterCompleter const& rhs);
	    ParameterCompleter& operator=(ParameterCompleter const& rhs);

        //! Sets up the pop up view.
        void setupPopup();
    };

}; // end of 'namespace AL_UI'

