//-----------------------------------------------------------------------------
// File: HierarchyGroup.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 11.07.2011
//
// Description:
// Contains the check boxes to set the hierarchy options for VLNVDialer.
//-----------------------------------------------------------------------------

#pragma once

#include "FilterGroup.h"





namespace AL_UI
{

//-----------------------------------------------------------------------------
//! Contains the check boxes to set the hierarchy options for VLNVDialer.
//-----------------------------------------------------------------------------
class HierarchyGroup : public FilterGroup
{
	Q_OBJECT

public:

	/*!
     *  The constructor.
	 *
	 *      @param [in] parent The owner of this widget.
	 */
	HierarchyGroup(QWidget *parent);
	
	/*!
     *  The destructor.
     */
	virtual ~HierarchyGroup() = default;

    //! No copying. No assignment.
    HierarchyGroup(const HierarchyGroup& other) = delete;
    HierarchyGroup& operator=(const HierarchyGroup& other) = delete;

    /*!
     *  Sets new hierarchy options.
     *
     *      @param [in] options   The options to set.
     */
    void setHierarchy(AL_KactusAPI::Utils::HierarchyOptions options);

    /*!
     *  Gets the selected hierarchy options.
     *
     *      @return Selected hierarchy options.
     */
    AL_KactusAPI::Utils::HierarchyOptions getHierarchy() const;

	/*!
	 *  Select/clear all filters.
	 *
	 *      @param [in] select     If true, all filters are set, otherwise all filters are cleared.
	 */
	void selectAll(bool select) override final;

private:

	//! Check box to select global components in/out of search results.
	QPushButton flatBox_;

	//! Check box to select product components in/out of search results.
	QPushButton productBox_;

	//! Check box to select board components in/out of search results.
	QPushButton boardBox_;

	//! Check box to select chip components in/out of search results.
	QPushButton chipBox_;

	//! Check box to select SoC components in/out of search results.
	QPushButton socBox_;

	//! Check box to select IP components in/out of search results.
	QPushButton ipBox_;

	//! Check box to select System hierarchy components. Added: 26.11.2026
	QPushButton systemBox_;

	//! Check box to select Platform hierarchy components. Added: 26.11.2026
	QPushButton platformBox_;

	//! Contains the current search settings for hierarchy
	AL_KactusAPI::Utils::HierarchyOptions options_;

signals:

	/*!
     *  Emitted when hierarchy options change.
     */
	void optionsChanged(const AL_KactusAPI::Utils::HierarchyOptions& options);

private slots:

	/*!
     *  Handler for global box state changes.
     */
	void onFlatChange(bool checked);

	/*!
     *  Handler for product box state changes.
     */
	void onProductChange(bool checked);

	/*!
     *  Handler for board box state changes.
     */
	void onBoardChange(bool checked);

	/*!
     *  Handler for chip box state changes.
     */
	void onChipChange(bool checked);

	/*!
     *  Handler for soc box state changes.
     */
	void onSocChange(bool checked);

	/*!
     *  Handler for ip box state changes.
     */
	void onIpChange(bool checked);

	/*!
	 *  Handler for System hierarchy box state changes.
	 *  Added: 26.11.2026
	 *
	 *      @param [in] checked  True when System filter is enabled.
	 */
	void slotSystemChange(bool checked);

	/*!
	 *  Handler for Platform hierarchy box state changes.
	 *  Added: 26.11.2026
	 *
	 *      @param [in] checked  True when Platform filter is enabled.
	 */
	void slotPlatformChange(bool checked);
};

}; // end of 'namespace AL_UI'
