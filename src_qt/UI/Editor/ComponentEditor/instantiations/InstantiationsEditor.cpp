#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
//-----------------------------------------------------------------------------
// File: InstantiationsEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 29.01.2016
//
// Description:
// Editor for component, design and design configuration instantiations.
//-----------------------------------------------------------------------------

#include "InstantiationsEditor.h"

#include "ComponentInstantiationsEditor.h"
#include "DesignConfigurationInstantiationsEditor.h"
#include "DesignInstantiationsEditor.h"



#include <UI/Widgets/summaryLabel/SummaryLabel.h>
#include <UI/Delegates/LineEditDelegate/LineEditDelegate.h>



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: InstantiationsEditor::InstantiationsEditor()
    //-----------------------------------------------------------------------------
    InstantiationsEditor::InstantiationsEditor(QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, AL_KactusAPI::LibraryInterface* handler,
        QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator,
        AL_KactusAPI::ComponentInstantiationInterface* componentInstantiationInterface, QWidget* parent):
    ItemEditor(component, handler, parent),
    componentInstantiationsEditor_(new ComponentInstantiationsEditor(
        component, handler, parameterFinder, componentInstantiationInterface, this)),
    designConfigurationInstantiationsEditor_(new DesignConfigurationInstantiationsEditor(component, handler, validator,
                                                                                         this)),
    designInstantiationsEditor_(new DesignInstantiationsEditor(component, handler, validator, this))
    {
	    QVBoxLayout* layout = new QVBoxLayout(this);
	    layout->addWidget(componentInstantiationsEditor_);
        layout->addWidget(designConfigurationInstantiationsEditor_);
        layout->addWidget(designInstantiationsEditor_);
	    layout->setContentsMargins(0, 0, 0, 0);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(componentInstantiationsEditor_, &ItemEditor::signalContentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(componentInstantiationsEditor_, &ItemEditor::signalChildAdded, this, &InstantiationsEditor::componentInstanceAdded, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(componentInstantiationsEditor_, &ItemEditor::signalChildRemoved, this, &InstantiationsEditor::componentInstanceRemoved, Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(designConfigurationInstantiationsEditor_, &ItemEditor::signalContentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(designConfigurationInstantiationsEditor_, &ItemEditor::signalChildAdded, this, &InstantiationsEditor::designConfigurationInstanceAdded, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(designConfigurationInstantiationsEditor_, &ItemEditor::signalChildRemoved, this, &InstantiationsEditor::designConfigurationInstanceRemoved, Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(designInstantiationsEditor_, &ItemEditor::signalContentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(designInstantiationsEditor_, &ItemEditor::signalChildAdded, this, &InstantiationsEditor::designInstanceAdded, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(designInstantiationsEditor_, &ItemEditor::signalChildRemoved, this, &InstantiationsEditor::designInstanceRemoved, Qt::UniqueConnection);

        connect(componentInstantiationsEditor_, SIGNAL(decreaseReferences(QString)), this,
            SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: InstantiationsEditor::~InstantiationsEditor()
    //-----------------------------------------------------------------------------
    InstantiationsEditor::~InstantiationsEditor()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: InstantiationsEditor::refresh()
    //-----------------------------------------------------------------------------
    void InstantiationsEditor::refresh()
    {    
        componentInstantiationsEditor_->refresh();
        designConfigurationInstantiationsEditor_->refresh();
        designInstantiationsEditor_->refresh();
    }

    //-----------------------------------------------------------------------------
    // Function: InstantiationsEditor::showEvent()
    //-----------------------------------------------------------------------------
    void InstantiationsEditor::showEvent(QShowEvent* event)
    {
	    QWidget::showEvent(event);
	    emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/instantiations.html");
    }

}; // end of 'namespace AL_UI'