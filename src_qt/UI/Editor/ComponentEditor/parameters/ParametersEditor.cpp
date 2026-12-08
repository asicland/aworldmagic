#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
//-----------------------------------------------------------------------------
// File: ParametersEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 04.04.2011
//
// Description:
// The editor to add/remove/edit parameters.
//-----------------------------------------------------------------------------

#include "ParametersEditor.h"

#include "ParameterColumns.h"
#include "ParameterDelegate.h"
#include "ParameterEditorHeaderView.h"








#include <UI/Widgets/summaryLabel/SummaryLabel.h>

#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>
#include <UI/Editor/ComponentEditor/parameters/ParametersView.h>



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ParametersEditor::ParametersEditor()
    //-----------------------------------------------------------------------------
    ParametersEditor::ParametersEditor(QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
        QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> validator, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        AL_KactusAPI::ParametersInterface* parameterInterface, QWidget *parent):
    ParameterItemEditor(component, handler, parent),
    view_(new ParametersView(this)),
    model_(0),
    parameterInterface_(parameterInterface)
    {
        view_->verticalHeader()->show();
        view_->verticalHeader()->setMaximumWidth(300);
    #if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))	
        view_->verticalHeader()->setMinimumWidth(view_->horizontalHeader()->fontMetrics().horizontalAdvance(tr("Name"))*2);
    #else	
        view_->verticalHeader()->setMinimumWidth(view_->horizontalHeader()->fontMetrics().width(tr("Name"))*2);     //. not surported Qt5.11. 부터 지원
    #endif
        view_->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);

        model_ = new ParametersModel(parameterInterface, expressionParser, parameterFinder, this);

        ComponentParameterModel* componentParametersModel = new ComponentParameterModel(parameterFinder, this);
        componentParametersModel->setExpressionParser(expressionParser);

        ParameterCompleter* parameterCompleter = new ParameterCompleter(this);
        parameterCompleter->setModel(componentParametersModel);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(model_, &ParametersModel::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(model_, &ParametersModel::dataChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
	    connect(model_, SIGNAL(errorMessage(const QString&)),
            this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);
	    connect(model_, SIGNAL(noticeMessage(const QString&)),
		    this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalAddItem, model_, &ParametersModel::onAddItem, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, model_, &ParametersModel::onRemoveItem, Qt::UniqueConnection);
        // Changed: 10.09.2026 — Bulk Remove all rows / Import clear via removeAllItems.
        // Changed: 10.09.2026 — Functor connect so moc inheritance cannot miss the slot.
        connect(view_, &AL_UI_BASE::EditableTableView::removeAllItems,
            model_, &ParametersModel::onRemoveAllItems, Qt::UniqueConnection);

	    const QString compPath = ItemEditor::handler()->getDirectoryPath(ItemEditor::component()->getVlnv());

        ParameterEditorHeaderView* parameterHorizontalHeader = new ParameterEditorHeaderView(Qt::Horizontal, this);
        view_->setHorizontalHeader(parameterHorizontalHeader);

        view_->horizontalHeader()->setSectionsClickable(true);
        view_->horizontalHeader()->setStretchLastSection(true);

        // Changed: 03.09.2026 — Default filenames Parameters.csv / Parameters.xlsx; CSV setter renamed.
        // Changed: 09.09.2026 — Shared Export.xlsx + Parameters sheet for CompEditor multi-sheet Excel.
        view_->SetDefaultCsvExportPath(compPath + QStringLiteral("/Parameters.csv"));
        view_->SetDefaultExcelExportPath(compPath + QStringLiteral("/Export.xlsx"));
        view_->SetExcelSheetName(QStringLiteral("Parameters"));
        // Changed: 09.09.2026 — VLNV for shared Excel export success Metro Message.
        view_->SetComponentVlnv(ItemEditor::component()->getVlnv().toString());

        view_->setAllowImportExport(true);

        view_->setSortingEnabled(true);
        view_->setItemsDraggable(false);

        view_->setItemDelegate(new ParameterDelegate(component->getChoices(), parameterCompleter, parameterFinder,
            expressionFormatter, this));

        connect(view_->itemDelegate(), SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(view_->itemDelegate(), SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        connect(model_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        connect(view_->itemDelegate(), SIGNAL(openReferenceTree(QString const&, QString const&)),
            this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);

	    // set proxy to do the sorting automatically
	    QSortFilterProxyModel* sortingProxy = new QSortFilterProxyModel(this);

	    // set source model for proxy
	    sortingProxy->setSourceModel(model_);
	    // set proxy to be the source for the view
        view_->setModel(sortingProxy);

        view_->resizeColumnsToContents();

        sortingProxy->setSortCaseSensitivity(Qt::CaseInsensitive);

        view_->sortByColumn(0, Qt::AscendingOrder);

        // display a label on top the table
	    SummaryLabel* summaryLabel = new SummaryLabel(tr("Parameters"), this);

	    // create the layout, add widgets to it
	    QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(summaryLabel, 0, Qt::AlignCenter);
        layout->addWidget(view_);
	    layout->setContentsMargins(0, 0, 0, 0);

        connect(view_, SIGNAL(recalculateReferenceToIndexes(QModelIndexList)),
            model_, SLOT(onGetParametersMachingIndexes(QModelIndexList)), Qt::UniqueConnection);
        connect(model_,
            SIGNAL(recalculateReferencesToParameters(QVector<QString> const&, AL_KactusAPI::AbstractParameterInterface*)),
            this,
            SIGNAL(recalculateReferencesToParameters(QVector<QString> const&, AL_KactusAPI::AbstractParameterInterface*)),
            Qt::UniqueConnection);

        parameterInterface_->setParameters(component->getParameters());

	    refresh();
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersEditor::refresh()
    //-----------------------------------------------------------------------------
    void ParametersEditor::refresh()
    {
        view_->update();

        if (!view_->isColumnHidden(ParameterColumns::ID))
        {
            view_->setColumnHidden(ParameterColumns::ID, true);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ParametersEditor::showEvent()
    //-----------------------------------------------------------------------------
    void ParametersEditor::showEvent( QShowEvent* event )
    {
	    QWidget::showEvent(event);
	    emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/params.html");
    }

}; // end of 'namespace AL_UI'