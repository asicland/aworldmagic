#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AbstractionTypesEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 15.01.2018
//
// Description:
// Editor for the bus interface abstraction definitions.
//-----------------------------------------------------------------------------

#include "AbstractionTypesEditor.h"





#include <UI/Views/EditableTableView/EditableTableView.h>

#include <UI/Editor/ComponentEditor/busInterfaces/AbstractionTypesModel.h>
#include <UI/Editor/ComponentEditor/busInterfaces/AbstractionTypesDelegate.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypesEditor::AbstractionTypesEditor()
    //-----------------------------------------------------------------------------
    AbstractionTypesEditor::AbstractionTypesEditor(QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* library,
        AL_KactusAPI::AbstractionTypeInterface* abstractionTypeInterface, QWidget* parentWindow, QWidget* parent):
    QGroupBox(parent),
    abstractionTypeInterface_(abstractionTypeInterface),
    abstractionView_(new AL_UI_BASE::EditableTableView(this)),
    abstractionModel_(new AbstractionTypesModel(abstractionTypeInterface_, this)),
    abstractionDelegate_(new AbstractionTypesDelegate(component, library, parentWindow, this)),
    library_(library)
    {
        setTitle(QStringLiteral("Abstraction definition"));

        abstractionView_->setModel(abstractionModel_);
        abstractionView_->setItemDelegate(abstractionDelegate_);
        abstractionView_->setAlternatingRowColors(false);
        abstractionView_->setSortingEnabled(false);
        abstractionView_->horizontalHeader()->setStretchLastSection(true);
        abstractionView_->setItemsDraggable(false);
        abstractionView_->viewport()->setAcceptDrops(true); 
        abstractionView_->setDropIndicatorShown(true);   
        abstractionView_->setDragDropMode(QAbstractItemView::DropOnly);

        connectSignals();

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(abstractionView_);
        layout->setContentsMargins(3, 0, 3, 3);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypesEditor::~AbstractionTypesEditor()
    //-----------------------------------------------------------------------------
    AbstractionTypesEditor::~AbstractionTypesEditor()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypesEditor::connectSignals()
    //-----------------------------------------------------------------------------
    void AbstractionTypesEditor::connectSignals()
    {
        connect(abstractionModel_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
        connect(abstractionModel_, SIGNAL(dataChanged(QModelIndex const&, QModelIndex const&)),
            this, SIGNAL(contentChanged()), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(abstractionView_, &AL_UI_BASE::EditableTableView::signalAddItem, abstractionModel_, &AbstractionTypesModel::onAddItem, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(abstractionView_, &AL_UI_BASE::EditableTableView::signalRemoveItem, abstractionModel_, &AbstractionTypesModel::onRemoveItem, Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypesEditor::setComponent()
    //-----------------------------------------------------------------------------
    void AbstractionTypesEditor::setComponent(QSharedPointer<AL_IPXACTModels::Component> newComponent)
    {
        abstractionDelegate_->setComponent(newComponent);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypesEditor::setBusForModel()
    //-----------------------------------------------------------------------------
    void AbstractionTypesEditor::setBusForModel()
    {
        abstractionModel_->onChangeSelectedBusInterface();
        abstractionView_->resizeColumnsToContents();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionTypesEditor::addNewAbstraction()
    //-----------------------------------------------------------------------------
    void AbstractionTypesEditor::addNewAbstraction(VLNV const& newAbstraction)
    {
        abstractionModel_->addNewAbstractionTypeWithVLNV(newAbstraction);
    }

}; // end of 'namespace AL_UI'