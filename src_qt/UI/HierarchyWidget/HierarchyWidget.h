//-----------------------------------------------------------------------------
// File: HierarchyWidget.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 01.07.2011
//
// Description:
// The container for hierarchy view and hierarchy filter.
//-----------------------------------------------------------------------------

#pragma once

#include "HierarchyView.h"
#include "HierarchyFilter.h"




namespace AL_UI
{

	//-----------------------------------------------------------------------------
	//! The container for hierarchy view and hierarchy filter.
	//-----------------------------------------------------------------------------
	class HierarchyWidget : public QWidget
	{
		Q_OBJECT

	public:

		/*! The constructor
		 * 
		 *      @param [in] parent      The owner of this widget.
		 *      @param [in] handler     The instance that manages library.
		 *      @param [in] dataModel   The model that provides data to view and filter.
		 */
		HierarchyWidget(AL_KactusAPI::LibraryInterface* handler, AL_KactusAPI::HierarchyModel* dataModel, QWidget* parent);
	
		//! The destructor
		virtual ~HierarchyWidget();

		/*! Select the library items that represent the given vlnv.
		 *
		 *      @param [in] vlnv Identifies the objects to select.
		 */
		void selectItems(const VLNV& vlnv);
    	
		/*!
		 *  Gets the filter for the tree model.
		 *
		 *      @return The filter in use.
		 */
		AL_AwmApi::LibraryFilter* getFilter() const;

	signals:

		//! Send a notification to be printed to user.
		void inputMessage(const QString& msg);

		//! Send a notification to be printed to user.
		void noticeMessage(const QString& msg);

		//! Send an error message to be printed to user.
		void errorMessage(const QString& msg);

		//! The specified component has been selected in the view.
		void componentSelected(const VLNV& vlnv);

	private:
		//! No copying
		HierarchyWidget(const HierarchyWidget& other);

		//! No assignment
		HierarchyWidget& operator=(const HierarchyWidget& other);

		//! Set up the connections between child widgets
		void setupConnections(AL_KactusAPI::HierarchyModel* dataModel);

		//-----------------------------------------------------------------------------
		// Data.
		//-----------------------------------------------------------------------------

		//! The filter to sort and filter the components.
		HierarchyFilter* filter_;

		//! The view to display the library components.
		HierarchyView view_;

		//! The model that contains the items to display.
		AL_KactusAPI::HierarchyModel* model_;
	};

}; // end of 'namespace AL_UI'

