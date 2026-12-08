/* 
 *  	Created on: 9.12.2011
 *      Author: Antti Kamppi
 * 		filename: GroupManagerDelegate.h
 *		Project: Kactus2
 */

#pragma once

#include <UI/Delegates/ComboDelegate/ComboDelegate.h>

namespace AL_UI
{
	class BasicLineContentMatcher;

	/*! Provides editor to select a group for a file set.
	 *
	 */
	class GroupManagerDelegate : public QStyledItemDelegate {
		Q_OBJECT

	public:

		/*! The constructor
		 *
		 *      @param [in] parent The owner of the delegate.
		*/
		GroupManagerDelegate(QObject *parent);
	
		//! The destructor
		virtual ~GroupManagerDelegate();

		/*! Create a new editor for the given item
		 *
		 *      @param [in] parent  Owner for the editor.
		 *      @param [in] option  Contains options for the editor.
		 *      @param [in] index   Model index identifying the item.
		 *
		 *      @return The editor to be used to edit the item.
		*/
		virtual QWidget* createEditor(QWidget* parent, QStyleOptionViewItem const& option, 
			QModelIndex const& index) const;

		virtual void setEditorData(QWidget* editor, QModelIndex const& index) const;

		virtual void setModelData(QWidget* editor, QAbstractItemModel* model, QModelIndex const& index) const;

	private:
		//! No copying
		GroupManagerDelegate(const GroupManagerDelegate& other);
		GroupManagerDelegate& operator=(const GroupManagerDelegate& other);

		BasicLineContentMatcher* matcher_;
	};

}; // end of 'namespace AL_UI'

