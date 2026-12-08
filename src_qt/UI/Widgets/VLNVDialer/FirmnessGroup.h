//-----------------------------------------------------------------------------
// File: FirmnessGroup.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 11.07.2011
//
// Description:
// Contains the check boxes to set the re-usability options for VLNVDialer.
//-----------------------------------------------------------------------------

#pragma once

#include "FilterGroup.h"






namespace AL_UI
{

//-----------------------------------------------------------------------------
//! Contains the check boxes to set the re-usability options for VLNVDialer.
//-----------------------------------------------------------------------------
class FirmnessGroup : public FilterGroup
{
	Q_OBJECT

public:

	/*!
     *  The constructor
	 *
	 *      @param [in] parent The owner of this widget.
     */
	FirmnessGroup(QWidget *parent);
	
	/*!
     *  The destructor
     */
	virtual ~FirmnessGroup() = default;

    //! No copying. No assignment.
    FirmnessGroup(const FirmnessGroup& other) = delete;
    FirmnessGroup& operator=(const FirmnessGroup& other) = delete;

    /*!
     *  Sets new firmness options.
     *
     *      @param [in] options   The options to set.
     */
    void setFirmness(AL_KactusAPI::Utils::FirmnessOptions options);

    /*!
     *  Gets the selected firmness options.
     *
     *      @return Selected firmness options.
     */
    AL_KactusAPI::Utils::FirmnessOptions getFirmness() const;

    /*!
     *  Select/clear all filters.
     *
     *      @param [in] select     If true, all filters are set, otherwise all filters are cleared.
     */
	void selectAll(bool select) override final;

signals:

	/*!
     *  Emitted when one of the check boxes changes state.
     */
	void optionsChanged(const AL_KactusAPI::Utils::FirmnessOptions& options);

private slots:

	/*!
     *  Handler for template check box state changes.
     */
	void onTemplateChanged(bool checked);

	/*!
     *  Handler for mutable check box state changes.
     */
	void onMutableChanged(bool checked);

	/*!
     *  Handler for configuration check box state changes.
     */
	void onConfigurationChanged(bool checked);

private:

	//! Check box to select templates in/out of search results.
	QPushButton templateBox_;

	//! Check box to select mutable in/out of search results.
	QPushButton mutableBox_;

	//! Check box to select fixed in/out of search results.
	QPushButton fixedBox_;

	//! Contains the current re-usability settings.
	AL_KactusAPI::Utils::FirmnessOptions options_;
};

}; // end of 'namespace AL_UI'

