#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: RegisterEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 24.08.2012
//
// Description:
// Editor for editing the details of fields in a register.
//-----------------------------------------------------------------------------

#include "RegisterEditor.h"

#include "ExpressionProxyModel.h"
#include "RegisterTableModel.h"
#include "RegisterDelegate.h"
#include "RegisterColumns.h"






#include <UI/Views/EditableTableView/EditableTableView.h>

#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>




namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: registereditor::RegisterEditor()
    //-----------------------------------------------------------------------------
    RegisterEditor::RegisterEditor(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Field>>> fields,
        QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, AL_KactusAPI::FieldInterface* fieldInterface, QWidget* parent):
    QGroupBox(tr("Fields summary"), parent),
    // Changed: 02.09.2026 — Construct AL_UI_BASE::EditableTableView (class moved out of AL_UI).
    view_(new AL_UI_BASE::EditableTableView(this)),
    model_(0),
    interface_(fieldInterface),
    fields_(fields)
    {
        interface_->setFields(fields_);

        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> expressionParser(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder));
        view_->verticalHeader()->show();
        view_->verticalHeader()->setMaximumWidth(300);
    #if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))	
        view_->verticalHeader()->setMinimumWidth(view_->horizontalHeader()->fontMetrics().horizontalAdvance(tr("Name"))*2);
    #else	
        // Changed: 02.09.2026 — Keep #endif on its own line; it was glued after // and Linux
        // treated the #if as unterminated (g++ skipped the rest of the translation unit).
        view_->verticalHeader()->setMinimumWidth(view_->horizontalHeader()->fontMetrics().width(tr("Name"))*2);
    #endif
        view_->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);

        model_ = new RegisterTableModel(fieldInterface, expressionParser, parameterFinder, this);

        ComponentParameterModel* componentParametersModel = new ComponentParameterModel(parameterFinder, this);
        componentParametersModel->setExpressionParser(expressionParser);

        ParameterCompleter* parameterCompleter = new ParameterCompleter(this);
        parameterCompleter->setModel(componentParametersModel);

	    QVBoxLayout* layout = new QVBoxLayout(this);
	    layout->addWidget(view_);

        ExpressionProxyModel* proxy = new ExpressionProxyModel(expressionParser, this);
        proxy->setColumnToAcceptExpressions(RegisterColumns::OFFSET_COLUMN);
        proxy->setColumnToAcceptExpressions(RegisterColumns::WIDTH_COLUMN);
        proxy->setColumnToAcceptExpressions(RegisterColumns::IS_PRESENT_COLUMN);

	    proxy->setSourceModel(model_);
	    view_->setModel(proxy);

	    //! \brief Enable import/export csv file
        const QString compPath = handler->getDirectoryPath(component->getVlnv());
	    QString defPath = QString("%1/fieldListing.csv").arg(compPath);
        view_->SetDefaultCsvExportPath(defPath);
	
        view_->setAllowImportExport(true);
	    view_->setItemsDraggable(false);
	    view_->setSortingEnabled(true);
        view_->setAllowElementCopying(true);

        view_->setItemDelegate(new RegisterDelegate(parameterCompleter, parameterFinder, this));

        view_->sortByColumn(RegisterColumns::OFFSET_COLUMN, Qt::AscendingOrder);

        connect(model_, SIGNAL(graphicsChanged(int)), this, SIGNAL(graphicsChanged(int)), Qt::UniqueConnection);
        connect(model_, SIGNAL(addressingChanged(int)), this, SIGNAL(addressingChanged(int)), Qt::UniqueConnection);
	    connect(model_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
	    connect(model_, SIGNAL(fieldAdded(int)), this, SIGNAL(childAdded(int)), Qt::UniqueConnection);
	    connect(model_, SIGNAL(fieldRemoved(int)), this, SIGNAL(childRemoved(int)), Qt::UniqueConnection);

        connect(model_, SIGNAL(fieldNameChanged(QString const&, QString const&)),
            this, SIGNAL(fieldNameChanged(QString const&, QString const&)), Qt::UniqueConnection);

        connect(model_, SIGNAL(dataChanged(const QModelIndex&, const QModelIndex&)),
            this, SIGNAL(contentChanged()), Qt::UniqueConnection);

        connect(view_->itemDelegate(), SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(view_->itemDelegate(), SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalAddItem, model_, &RegisterTableModel::onAddItem, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, model_, &RegisterTableModel::onRemoveItem, Qt::UniqueConnection);

        connect(model_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
        connect(model_, SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);

        connect(view_, SIGNAL(copyRows(QModelIndexList)),
            model_, SLOT(onCopyRows(QModelIndexList)), Qt::UniqueConnection);
        connect(view_, SIGNAL(pasteRows()), model_, SLOT(onPasteRows()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: registereditor::refresh()
    //-----------------------------------------------------------------------------
    void RegisterEditor::refresh()
    {
	    view_->update();

        interface_->setFields(fields_);
    }

}; // end of 'namespace AL_UI'