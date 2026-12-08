//-----------------------------------------------------------------------------
// File: FilterWidget.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 11.07.2011
//
// Description:
// Contains the widgets to set the filter options for VLNVDialer.
//-----------------------------------------------------------------------------

#pragma once



#include "FirmnessGroup.h"
#include "ImplementationGroup.h"
#include "TypeGroup.h"
#include "HierarchyGroup.h"

namespace AL_UI
{

//-----------------------------------------------------------------------------
//! Contains the widgets to set the filter options for VLNVDialer.
//-----------------------------------------------------------------------------
class FilterWidget : public QWidget
{
	Q_OBJECT

public:

	/*!
     *  The constructor
	 *
	 *      @param [in] parent The owner of this widget.
	 */
	FilterWidget(QWidget *parent);
	
	/*!
     *  The destructor.
     */
	virtual ~FilterWidget();

    /*!
     *  Setup the filters.
     *
     *      @param [in] options     New filter options.
     */
    void setFilters(AL_KactusAPI::Utils::FilterOptions options);

    /*!
     *  Get the filters.
     *
     *      @return The current filter options.
     */
    AL_KactusAPI::Utils::FilterOptions getFilters() const;

    /*!
     *  Select/clear all filters.
     *
     *      @param [in] select     If true, all filters are set, otherwise all filters are cleared.
     */
	void selectAll(bool select);

signals:

	/*!
     *  Emitted when re-usability options change.
     */
	void firmnessChanged(const AL_KactusAPI::Utils::FirmnessOptions& options);

	/*!
     *  Emitted when firmness options change.
     */
	void implementationChanged(const AL_KactusAPI::Utils::ImplementationOptions& options);

	/*!
     *  Emitted when type options change.
     */
	void typeChanged(const AL_KactusAPI::Utils::TypeOptions& options);

	/*!
     *  Emitted when hierarchy options change.
     */
	void hierarchyChanged(const AL_KactusAPI::Utils::HierarchyOptions& options);

    /*!
     *  Emitted when all options change.
     */
    void optionsChanged(AL_KactusAPI::Utils::FilterOptions const& options);

private:
	//! No copying. No assignment.
	FilterWidget(const FilterWidget& other);
	FilterWidget& operator=(const FilterWidget& other);

	//! Contains items to select the re-usability options.
	FirmnessGroup firmness_;

	//! Contains items to select the firmness options.
	ImplementationGroup implementation_;

	//! Contains items to select the type options.
	TypeGroup type_;

	//! Contains items to select the hierarchy options.
	HierarchyGroup hierarchy_;
};

}; // end of 'namespace AL_UI'

