//-----------------------------------------------------------------------------
// File: FileBuildersEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 31.05.2012
//
// Description:
// Editor to edit file builders.
//-----------------------------------------------------------------------------

#pragma once

#include "FileBuildersModel.h"

#include <UI/Views/EditableTableView/EditableTableView.h>






class FileBuilder;





namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Editor to edit file builders.
    //-----------------------------------------------------------------------------
    class FileBuildersEditor : public QGroupBox
    {
	    Q_OBJECT

    public:

	    /*!
         *  The constructor.
	     *
         *      @param [in] fileBuilderInterface    Interface for accessing file builders.
         *      @param [in] parameterFinder         Finder used to identify parameters.
         *      @param [in] expressionParser        Parser used to calculate expressions.
         *      @param [in] expressionFormatter     Formatter used to format expressions.
         *      @param [in] availableFileBuilders   List of editable file builders.
         *      @param [in] parent                  Pointer to the owner of this editor.
	     */
        FileBuildersEditor(AL_KactusAPI::FileBuilderInterface* fileBuilderInterface,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileBuilder> > > availableFileBuilders,
            QWidget* parent);

	    /*!
         *  The destructor.
         */
	    virtual ~FileBuildersEditor();

	    /*!
         *  Check for the validity of the edited file builders.
	     *
	     *      @return True if all file builders are in valid state.
	     */
	    virtual bool isValid() const;

    public slots:

	    //! Refresh the contents to display.
	    void refresh();

    signals:

	    //! Emit an error message to user.
	    void errorMessage(const QString& msg);

	    //! Emit a notice to user.
	    void noticeMessage(const QString& msg);

	    //! Inform that contents of this editor have changed.
	    void contentChanged();

        /*!
         *  Increase the number of references in the selected parameter.
         *
         *      @param [in] id  Id of the selected parameter.
         */
        void increaseReferences(QString id) const;
    
        /*!
         *  Decrease the number of references in the selected parameter.
         *
         *      @param [in] id  Id of the selected parameter.
         */
        void decreaseReferences(QString id) const;

    private:

	    //! No copying. No assignment.
	    FileBuildersEditor(const FileBuildersEditor& other);
	    FileBuildersEditor& operator=(const FileBuildersEditor& other);

	    //! The view that displays the parameters.
        AL_UI_BASE::EditableTableView view_;

	    //! The model that holds the data to be displayed to the user.
        FileBuildersModel* model_;

	    //! \brief Pointer to the proxy that is used to sort the view.
	    QSortFilterProxyModel proxy_;

        //! List of editable file builders.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileBuilder> > > availableFileBuilders_;

        //! Interface for accsessing file builders.
        AL_KactusAPI::FileBuilderInterface* fileBuilderInterface_;
    };

}; // end of 'namespace AL_UI'

