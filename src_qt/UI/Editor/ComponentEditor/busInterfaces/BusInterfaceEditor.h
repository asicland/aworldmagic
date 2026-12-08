//-----------------------------------------------------------------------------
// File: BusInterfaceEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 05.04.2011
//
// Description:
// Container for editors to edit a bus interface.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>





#include <UI/Editor/ComponentEditor/ParameterItemEditor.h>
#include <UI/Editor/ComponentEditor/busInterfaces/general/BusIfGeneralTab.h>
#include <UI/Editor/ComponentEditor/busInterfaces/portmaps/BusInterfacePortMapTab.h>





namespace AL_UI
{

	//-----------------------------------------------------------------------------
	//! Container for editors to edit a bus interface.
	//-----------------------------------------------------------------------------
	class BusInterfaceEditor : public ParameterItemEditor
	{
		Q_OBJECT

	public:

		/*!
		 *  The constructor.
		 *
		 *      @param [in] libHandler              The library handler instance.
		 *      @param [in] component               The component being edited.
		 *      @param [in] busif                   The bus interface being edited.
		 *      @param [in] parameterFinder         The parameter finder.
		 *      @param [in] expressionFormatter     The expression formatter.
		 *      @param [in] expressionParser        The expression parser.
		 *      @param [in] busInterfaceValidator   The validator for bus interfaces.
		 *      @param [in] busInterface            Interface for accessing bus interfaces.
		 *      @param [in] portMapInterface        Interface for accessing port maps.
		 *      @param [in] parent                  The owner of this container.
		 *      @param [in] parentWnd               The parent window.
		 */
		BusInterfaceEditor(AL_KactusAPI::LibraryInterface* libHandler,
			QSharedPointer<AL_IPXACTModels::Component> component,
			QSharedPointer<AL_IPXACTModels::BusInterface> busif,
			QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
			QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
			QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
			QSharedPointer<AL_KactusAPI::Validator::BusInterfaceValidator> busInterfaceValidator,
			AL_KactusAPI::BusInterfaceInterface* busInterface,
			AL_KactusAPI::PortMapInterface* portMapInterface,
			QWidget* parent,
			QWidget* parentWnd);

		//! The destructor
		virtual ~BusInterfaceEditor();

		/*! Reload the information from the model to the editor.
		*/
		virtual void refresh();

		/*!
		 *  Sets the protection state of the editor.
		 *
		 *      @param [in] locked  True for locked state; false for unlocked.
		 */
		virtual void setProtection(bool locked);

#ifdef __AL_AWM_MODIFY__
		bool IsPortMapsTabActive() const;
		BusInterfacePortMapTab* PortMapsEditor();
		void ShowPortMapsTab();
#endif

	private slots:
		//! When tab page changes
		void onTabChange(int index);

	private:
	
		//! No copying
		BusInterfaceEditor(const BusInterfaceEditor& other);

		//! No assignment
		BusInterfaceEditor& operator=(const BusInterfaceEditor& other);
   
		//! The widget that contains the editor for bus interface.
		QTabWidget tabs_;

		//! The tab for general settings of bus interface
		BusIfGeneralTab generalEditor_;

		//! The tab for port maps of bus interface
		BusInterfacePortMapTab portmapsEditor_;
	};

}; // end of 'namespace AL_UI'

