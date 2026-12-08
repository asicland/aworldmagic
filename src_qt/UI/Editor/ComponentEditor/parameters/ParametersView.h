//-----------------------------------------------------------------------------
// File: ParametersView.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 04.10.2017
//
// Description:
// View used to display parameters.
//-----------------------------------------------------------------------------
#pragma once
#include <UI/Views/EditableTableView/EditableTableView.h>

namespace QXlsx
{
    class Document;
}

namespace AL_UI
{
    //-----------------------------------------------------------------------------
    //! View used to display parameters.
    //-----------------------------------------------------------------------------
    class ParametersView : public AL_UI_BASE::EditableTableView
    {
	    Q_OBJECT

    public:

	    /*!
         *  The constructor.
	     *
         *      @param [in] parent  Pointer to the owner of this view.
	     */
	    ParametersView(QWidget* parent);

	    /*!
         *  The destructor.
         */
        virtual ~ParametersView();

    signals:

        /*!
         *  Recalculate references made to the parameters contained in the selected indexes.
         *
         *      @param [in] selectedIndexes     The selected indexes.
         */
        void recalculateReferenceToIndexes(QModelIndexList selectedIndexes);

    protected:

	    /*!
         *  Handler for context menu events
         */
	    virtual void contextMenuEvent(QContextMenuEvent* event);

        /*!
         *  Set up the actions for the context menu
         */
        virtual void setupActions();

        /*!
         *  Import parameters from a loaded Excel document (13 export columns).
         *  Added: 02.09.2026
         *  Changed: 03.09.2026 — Optional progress; clear after validate with determinate %.
         *
         *  @param [in,out] xlsx Loaded QXlsx document (row 1 header, data from row 2).
         *  @param [in] progress Optional import progress controller (may be nullptr).
         */
        void ImportModelFromExcel(QXlsx::Document& xlsx,
            MetroProgressController* progress = nullptr) override;

        /*!
         *  Export parameters into an Excel document (excludes Usage count / Parameter id).
         *  Added: 02.09.2026
         *  Changed: 03.09.2026 — Optional progress; report determinate % per data row.
         *
         *  @param [in,out] xlsx Document to populate before saveAs.
         *  @param [in] progress Optional export progress controller (may be nullptr).
         */
        void ExportModelToExcel(QXlsx::Document& xlsx,
            MetroProgressController* progress = nullptr) override;

        /*!
         *  Import parameters from a CSV stream (same 13 columns as Excel export).
         *  Added: 03.09.2026
         *  Changed: 03.09.2026 — Optional progress; clear after validate with determinate %.
         *
         *  @param [in,out] stream Open CSV text stream (header + data).
         *  @param [in] progress Optional import progress controller (may be nullptr).
         */
        void ImportModelFromCsv(QTextStream& stream,
            MetroProgressController* progress = nullptr) override;

        /*!
         *  Export parameters into a CSV stream (excludes Usage count / Parameter id).
         *  Added: 03.09.2026
         *  Changed: 03.09.2026 — Optional progress; report determinate % per data row.
         *
         *  @param [in,out] stream Open text stream for writing.
         *  @param [in] progress Optional export progress controller (may be nullptr).
         */
        void ExportModelToCsv(QTextStream& stream,
            MetroProgressController* progress = nullptr) override;

    private slots:

        /*!
         *  Handles the action for recalculating the parameter references.
         */
        void onRecalculateReferencesAction();

    private:

	    //! No copying. No assignment.
	    ParametersView(const ParametersView& other);
	    ParametersView& operator=(const ParametersView& other);

        /*!
         *  Add the recalculate references action to the context menu.
         *
         *      @param [in] menu    The context menu for the actions.
         */
        void addRecalculateReferencesActionForContextMenu(QMenu& menu);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Action for recalculating references made to the selected parameter.
        QAction recalculateReferencesAction_;
    };

}; // end of 'namespace AL_UI'
