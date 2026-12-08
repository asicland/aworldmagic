//-----------------------------------------------------------------------------
// File: ResetsEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 11.01.2019
//
// Description:
// Editor for editing the resets of a field.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

// Changed: 02.09.2026 — Forward-declare EditableTableView in AL_UI_BASE (Linux incomplete-type error).
namespace AL_UI_BASE
{
    class EditableTableView;
}

namespace AL_UI
{
    class ResetsModel;

    //-----------------------------------------------------------------------------
    //! Editor for editing the resets of a field.
    //-----------------------------------------------------------------------------
    class ResetsEditor : public QGroupBox
    {
	    Q_OBJECT

    public:

	    /*!
	     *  The constructor.
	     *
         *      @param [in] resetInterface      Interface for resets.
         *      @param [in] resetTypes          List of reset types within the containing component.
         *      @param [in] expressionParser    The expression parser.
         *      @param [in] parameterFinder     Component parameter finder.
         *      @param [in] containingField     Field containing the resets.
	     *      @param [in] parent              Pointer to the parent of this editor.
	     */
        ResetsEditor(AL_KactusAPI::ResetInterface* resetInterface, QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ResetType> > > resetTypes,
            QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_IPXACTModels::Field> containingField, QWidget* parent = 0);

	    /*!
	     *  The destructor.
	     */
        virtual ~ResetsEditor();

	    /*!
	     *  Reload the information from the model to the editor.
	     */
	    virtual void refresh();

    signals:

        /*!
         *  Informs of changes to the component editor tree.
         */
        void contentChanged();

        /*!
         *  Increase the number of references made to the selected parameter.
         *
         *      @param [in] id  ID of the selected parameter.
         */
        void increaseReferences(QString const& id);

        /*!
         *  Decrease the number of references made to the selected parameter.
         *
         *      @param [in] id  ID of the selected parameter.
         */
        void decreaseReferences(QString const& id);

    private:
	
	    //! No copying. No assignment.
	    ResetsEditor(const ResetsEditor& other);
        ResetsEditor& operator=(const ResetsEditor& other);

	    // Changed: 02.09.2026 — EditableTableView lives in AL_UI_BASE (Linux incomplete-type error).
	    //! The view to display the resets.
	    AL_UI_BASE::EditableTableView* resetsView_;

	    //! The proxy that does the sorting of resets.
	    QSortFilterProxyModel* resetsProxy_;

	    //! The model that manages the resets.
        ResetsModel* resetsModel_;

        //! Field containing the resets.
        QSharedPointer<AL_IPXACTModels::Field> containingField_;

        //! Interface for accessing resets.
        AL_KactusAPI::ResetInterface* interface_;
    };

}; // end of 'namespace AL_UI'

