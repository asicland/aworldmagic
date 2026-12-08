//-----------------------------------------------------------------------------
// File: ParameterGroupBox.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 23.2.2012
//
// Description:
// Group box that can be used to edit list of parameters.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>



class Choice;





namespace AL_UI
{
    class ParametersModel;
    class ParametersView;

    //-----------------------------------------------------------------------------
    //! Group box that can be used to edit list of parameters.
    //-----------------------------------------------------------------------------
    class ParameterGroupBox : public QGroupBox 
    {
	    Q_OBJECT

    public:

	    /*!
	     *  The constructor.
	     *
	     *      @param [in]  parameters             The list containing the parameters.
	     *      @param [in]  choices                The available choices for the parameters.
	     *      @param [in]  parameterFinder        The parameter finder used to search the components parameters.
	     *      @param [in]  expressionFormatter    The expression formatter.
	     *      @param [in]  parent                 The owner of this editor.
	     */
	    ParameterGroupBox(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > parameters, 
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Choice> > > choices,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, 
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
            QWidget *parent);

	    /*!
         *  The destructor.
         */
	    virtual ~ParameterGroupBox();

	    /*!
         *  Restore the changes made in the editor back to ones in parameter models.
         */
	    virtual void refresh();

        /*!
         *  Setup a list of new parameters.
         *
         *      @param [in] newParameters   New parameter list.
         */
        void setNewParameters(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > newParameters);

    signals:

	    //! Emitted when contents of the editor change.
	    void contentChanged();

	    //! Prints an error message to the user.
	    void errorMessage(const QString& msg) const;

	    //! Prints a notification to user.
	    void noticeMessage(const QString& msg) const;

        /*!
         *  Increase the amount of references to the parameter corresponding to the id.
         *
         *      @param [in] id      The id of the parameter being searched for.
         */
        void increaseReferences(QString id);

        /*!
         *  Decrease the amount of references to the parameter corresponding to the id.
         *
         *      @param [in] id      The id of the parameter being searched for.
         */
        void decreaseReferences(QString id);

        /*!
         *  Open the reference tree of the parameter with the id.
         *
         *      @param [in] id              The id of the parameter.
         *      @param [in] parameterName   Name of the selected parameter.
         */
        void openReferenceTree(QString const& id, QString const& parameterName) const;

        /*!
         *  Recalculate references made to the selected parameters.
         *
         *      @param [in] parameterList       The selected parameters.
         *      @param [in] parameterInterface  Interface for accessing parameters.
         */
        void recalculateReferencesToParameters(QVector<QString> const& parameterList,
            AL_KactusAPI::AbstractParameterInterface* parameterInterface);

    private:
	    //! No copying. No assignment.
	    ParameterGroupBox(const ParameterGroupBox& other);
	    ParameterGroupBox& operator=(const ParameterGroupBox& other);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

	    //! The view that displays the parameters.
        ParametersView* view_;

        //! The proxy that is used to do the sorting of parameters.
        QSortFilterProxyModel* proxy_;

	    //! The model that holds the data to be displayed to the user
	    ParametersModel* model_;

        //! The parameter finder for locating the contained parameters.
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder_;

        //! Interface for accessing parameters.
        AL_KactusAPI::ParametersInterface* parameterInterface_;
    };

}; // end of 'namespace AL_UI'

