//-----------------------------------------------------------------------------
// File: newbuspage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 20.06.2011
//
// Description:
// New bus page.
//-----------------------------------------------------------------------------

#pragma once

#include "NewPage.h"



namespace AL_UI2
{

	//-----------------------------------------------------------------------------
	//! New bus page.
	//-----------------------------------------------------------------------------
	class AL_UI2_EXPORT NewBusDefinitionPage : public NewPage
	{
		Q_OBJECT

	public:

		NewBusDefinitionPage(AL_KactusAPI::LibraryInterface* libHandler, QWidget *parent);
	
		//! The destructor.
		virtual ~NewBusDefinitionPage();
	
		/*!
		 *  Validates the contents of the page thoroughly.
		 *
		 *      @return True, if the contents are valid. False, if they are invalid.
		 *
		 *      @remarks Showing message boxes for errors is allowed.
		 */
		virtual bool validate();

		/*!
		 *  Applies the changes that were done in the page.
		 */
		virtual void apply();


	signals:

		//! Signaled when new bus should be created.
		void createBus(VLNV const& vlnv, QString const& directory);

	private:
		//! No copying.
		NewBusDefinitionPage(const NewBusDefinitionPage& other);

		//! No assignment.
		NewBusDefinitionPage& operator=(const NewBusDefinitionPage& other);	    

	};

}; // end of 'namespace AL_UI'

