//-----------------------------------------------------------------------------
// File: DialerWidget.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 11.07.2011
//
// Description:
// Contains the combo boxes to set search settings for vlnv-fields.
//-----------------------------------------------------------------------------

#pragma once



namespace AL_UI
{

//-----------------------------------------------------------------------------
//! Contains the combo boxes to set search settings for vlnv-fields.
//-----------------------------------------------------------------------------
class DialerWidget : public QWidget
{
	Q_OBJECT

public:

	/*!
     *  The constructor.
	 *
	 *      @param [in] parent  The owner of this widget.
	 */
	DialerWidget(QWidget *parent);
	
	/*!
     *  The destructor.
     */
	virtual ~DialerWidget();

	/*!
     *  Set the root item used to create the suggestions for dialer.
	 *
	 *      @param [in] rootItem    The root item of the library.
	 */
	void setRootItem(const AL_KactusAPI::LibraryItem* rootItem);

signals:

	/*!
     *  Emitted when the text in vendor combobox is changed.
     */
	void vendorChanged(QString const& vendorText);

	/*!
     *  Emitted when the text in library combobox is changed.
     */
	void libraryChanged(QString const& libraryText);

	/*!
     *  Emitted when the text in name combobox is changed.
     */
	void nameChanged(QString const& nameText);

	/*!
     *  Emitted when the text in version combobox is changed.
     */
	void versionChanged(QString const& versionText);

public slots:

	/*!
     *  Refresh the vendor list
     */
	void refreshVendors();

private slots:

	/*!
     *  Handler when the text in vendor combobox is changed.
     */
	void onVendorChanged(QString const& vendorText);

	/*!
     *  Handler when the text in library combobox is changed.
     */
	void onLibraryChanged(QString const& libraryText);

	/*!
     *  Handler when the text in name combobox is changed.
     */
	void onNameChanged(QString const& nameText);

	/*!
     *  Handler when the text in version combobox is changed.
     */
	void onVersionChanged(QString const& versionText);

private:
	//! No copying.
	DialerWidget(const DialerWidget& other);
	DialerWidget& operator=(const DialerWidget& other);

    /*!
     *  Setup the layout.
     */
    void setupLayout();

	/*!
     *  Connect signals from combo boxes.
     */
	void connectBoxes();

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

	//! Box to set the vendor rules for search.
	QComboBox vendorBox_;

	//! Box to set the library rules for search.
	QComboBox libraryBox_;

	//! Box to set the name rules for search.
	QComboBox nameBox_;

	//! Box to set the version rules for search.
	QComboBox versionBox_;

	//! The root item of the library.
	const AL_KactusAPI::LibraryItem* root_;

	//! The library items that represent vendors.
	QVector<AL_KactusAPI::LibraryItem*> vendors_;

	//! The library items that represent libraries.
	QVector<AL_KactusAPI::LibraryItem*> libraries_;

	//! The library items that represent names.
	QVector<AL_KactusAPI::LibraryItem*> names_;

	//! The library items that represent versions.
	QVector<AL_KactusAPI::LibraryItem*> versions_;
};

}; // end of 'namespace AL_UI'

