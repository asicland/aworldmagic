//-----------------------------------------------------------------------------
// File: ExpressionProxyModel.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 09.06.2015
//
// Description:
// Filter model for sorting items by expression value.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI
{

	//-----------------------------------------------------------------------------
	//! Filter model for sorting items by expression value.
	//-----------------------------------------------------------------------------
	class ExpressionProxyModel : public QSortFilterProxyModel
	{
		Q_OBJECT

	public:

		/*! The constructor
		 *
		 *      @param [in] parent  The parent object.
		*/
		ExpressionProxyModel(QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, QObject *parent);
	
		//! The destructor
		virtual ~ExpressionProxyModel();

		/*!
		 *  Sets a column to accept expressions and to be compared by the expression value.
		 *
		 *      @param [in] column   The column to set as expression column.
		 */
		void setColumnToAcceptExpressions(int column);

	protected:

		/*! Compares two items by value.
		 *
		 *      @param left [in]    Index identifying the left item.
		 *      @param right [in]   Index identifying the right item.
		 *
		 *      @return True, if left < right, otherwise false.
		*/
		virtual bool lessThan(QModelIndex const& left, QModelIndex const& right) const;

	private:
	
		//! No copying
		ExpressionProxyModel(const ExpressionProxyModel& other);
		ExpressionProxyModel& operator=(const ExpressionProxyModel& other);

		//! Parser for solving expressions.
		QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

		//! The columns accepting expressions.
		QList<int> expressionColumns_;
	};

}; // end of 'namespace AL_UI'

