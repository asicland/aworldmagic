//-----------------------------------------------------------------------------
// File: DesignCompletionModel.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 19.03.2015
//
// Description:
// Completion model for parameter names in a design.
//-----------------------------------------------------------------------------

#pragma once




#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>

namespace AL_UI
{

	//-----------------------------------------------------------------------------
	//! Completion model for parameter names in a design.
	//-----------------------------------------------------------------------------
	class DesignCompletionModel : public ComponentParameterModel
	{
		Q_OBJECT

	public:

		/*!
		 *  The constructor.
		 *
		 *      @param [in] topComponentFinder      Finder for top component parameters.
		 *      @param [in] parameterFinder         Finder for all available parameters.
		 *      @param [in] parent                  The parent object.
		 */
		DesignCompletionModel(QSharedPointer<AL_KactusAPI::ParameterFinder> topComponentFinder, 
			QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QObject *parent);

		//! The destructor.
		~DesignCompletionModel();

		/*!
		 *  Finds the data in the model for the given index.
		 *
		 *      @param [in] index   The index whose data to find.
		 *      @param [in] role    The role describing which aspect of the data to find.
		 *
		 *      @return The data in the given index.
		 */
		virtual QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

	private:

		// Disable copying.
		DesignCompletionModel(DesignCompletionModel const& rhs);
		DesignCompletionModel& operator=(DesignCompletionModel const& rhs);

		//! The finder for top component parameters.
		QSharedPointer<AL_KactusAPI::ParameterFinder> topFinder_;
	};

}; // end of 'namespace AL_UI'

