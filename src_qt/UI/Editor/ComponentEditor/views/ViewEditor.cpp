//-----------------------------------------------------------------------------
// File: ViewEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 14.4.2011
//
// Description:
// Editor to edit a view within a component.
//-----------------------------------------------------------------------------

#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include "ViewEditor.h"
#include "EnvIdentifierEditor.h"

#include <AL_Comm/NameGenerationPolicy.h>

#include <UI/Widgets/nameGroupEditor/NameGroupEditor.h>
#include <UI/Widgets/vlnvDisplayer/VLNVDisplayer.h>
#include <UI/Editor/ComponentEditor/common/ReferenceSelector/ReferenceSelector.h>
#include <UI/Editor/ComponentEditor/instantiations/ComponentInstantiationDisplayer.h>
#include <UI/Editor/ComponentEditor/instantiations/ModuleParameterEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ViewEditor::ViewEditor()
    //-----------------------------------------------------------------------------
    ViewEditor::ViewEditor(QSharedPointer<AL_IPXACTModels::Component> component, QSharedPointer<AL_IPXACTModels::View> view,
        AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter, AL_KactusAPI::ModuleParameterInterface* parameterInterface,
        QWidget *parent) :
    ItemEditor(component, libHandler, parent),
    view_(view),
    nameEditor_(new NameGroupEditor(view, this, tr("View name and description"))),
    envIdentifier_(new EnvIdentifierEditor(view, this)),
    componentInstantiationSelector_(new ReferenceSelector(this)),
    designConfigurationInstantiationSelector_(new ReferenceSelector(this)),
    designInstantiationSelector_(new ReferenceSelector(this)),
    componentInstantiationDisplay_(new ComponentInstantiationDisplayer(this)),
    hierarchyGroup_(new QGroupBox(tr("Design and configuration"), this)),
    designConfigurationDisplay_(new VLNVDisplayer(this, VLNV())),
    designDisplay_(new VLNVDisplayer(this, VLNV())),
    moduleParameterEditor_(
        new ModuleParameterEditor(QSharedPointer<AL_IPXACTModels::ComponentInstantiation>(new AL_IPXACTModels::ComponentInstantiation()),
            component->getChoices(), parameterFinder, expressionFormatter, parameterInterface, this))
    {
        moduleParameterEditor_->disableEditing();

        designConfigurationDisplay_->setTitle(tr("Design configuration"));
        designDisplay_->setTitle(tr("Design"));

        setupLayout();

        refresh();

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(nameEditor_, &NameGroupEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(envIdentifier_, &EnvIdentifierEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);

        connect(componentInstantiationSelector_, SIGNAL(itemSelected(QString const&)),
            this, SLOT(onComponentInstanceChanged(QString const&)), Qt::UniqueConnection);
        connect(designConfigurationInstantiationSelector_, SIGNAL(itemSelected(QString const&)),
            this, SLOT(onDesignConfigurationInstanceChanged(QString const&)), Qt::UniqueConnection);
        connect(designInstantiationSelector_, SIGNAL(itemSelected(QString const&)),
            this, SLOT(onDesignInstanceChanged(QString const&)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ViewEditor::refresh()
    //-----------------------------------------------------------------------------
    void ViewEditor::refresh()
    {
	    nameEditor_->refresh();
	    envIdentifier_->refresh();

        QStringList componentInstantiationNames;
        foreach(QSharedPointer<AL_IPXACTModels::ComponentInstantiation> componentInstantiation, 
            *component()->getComponentInstantiations())
        {
            componentInstantiationNames.append(componentInstantiation->name());
        }
        componentInstantiationSelector_->refresh(componentInstantiationNames);
        componentInstantiationSelector_->selectItem(view_->getComponentInstantiationRef());
        onComponentInstanceChanged(view_->getComponentInstantiationRef());

        QStringList designConfigurationInstantiationNames;
        foreach(QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> designConfigurationInstantiation, 
            *component()->getDesignConfigurationInstantiations())
        {
            designConfigurationInstantiationNames.append(designConfigurationInstantiation->name());
            if (designConfigurationInstantiation->name() == view_->getDesignConfigurationInstantiationRef())
            {
                designConfigurationDisplay_->setVLNV(
                    *designConfigurationInstantiation->getDesignConfigurationReference());
            }
        }
        designConfigurationInstantiationSelector_->refresh(designConfigurationInstantiationNames);
        designConfigurationInstantiationSelector_->selectItem(view_->getDesignConfigurationInstantiationRef());
        onDesignConfigurationInstanceChanged(view_->getDesignConfigurationInstantiationRef());

        QStringList designInstantiationNames;
        foreach(QSharedPointer<AL_IPXACTModels::DesignInstantiation> designInstantiation, *component()->getDesignInstantiations())
        {
            designInstantiationNames.append(designInstantiation->name());
            if (designInstantiation->name() == view_->getDesignInstantiationRef())
            {
                designDisplay_->setVLNV(*designInstantiation->getDesignReference());
            }
        }
        designInstantiationSelector_->refresh(designInstantiationNames);
        designInstantiationSelector_->selectItem(view_->getDesignInstantiationRef());
        onDesignInstanceChanged(view_->getDesignInstantiationRef()); 
    }

    //-----------------------------------------------------------------------------
    // Function: ViewEditor::showEvent()
    //-----------------------------------------------------------------------------
    void ViewEditor::showEvent(QShowEvent* event)
    {
        QWidget::showEvent(event);
        emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/view.html");
        refresh();
    }

    //-----------------------------------------------------------------------------
    // Function: ViewEditor::onComponentInstanceChanged()
    //-----------------------------------------------------------------------------
    void ViewEditor::onComponentInstanceChanged(QString const& instanceName)
    {
        QString previousInstance = view_->getComponentInstantiationRef();

        view_->setComponentInstantiationRef(instanceName);

        QSharedPointer<AL_IPXACTModels::ComponentInstantiation> instantiation = 
            component()->getModel()->findComponentInstantiation(instanceName);
        componentInstantiationDisplay_->setInstantiation(instantiation);

        if (instantiation)
        {
            moduleParameterEditor_->setModuleParameters(instantiation);
        }
        moduleParameterEditor_->setVisible(instantiation.isNull() == false);

        if (previousInstance != instanceName)
        {
            // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
            emit signalContentChanged();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ViewEditor::onDesignConfigurationInstanceChanged()
    //-----------------------------------------------------------------------------
    void ViewEditor::onDesignConfigurationInstanceChanged(QString const& instanceName)
    {    
        QString previousInstance = view_->getDesignConfigurationInstantiationRef();

        view_->setDesignConfigurationInstantiationRef(instanceName);

        QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> selectedInstantiation;

        foreach(QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> configurationInstantiation, 
            *component()->getDesignConfigurationInstantiations())
        {
            if (configurationInstantiation->name() == instanceName)
            {
                selectedInstantiation = configurationInstantiation;
            }
        }

        VLNV selectedVLNV;
        if (selectedInstantiation)
        {
            selectedVLNV = *selectedInstantiation->getDesignConfigurationReference();
        }

        hierarchyGroup_->setVisible(!instanceName.isEmpty() || !designInstantiationSelector_->currentText().isEmpty());
        designConfigurationDisplay_->setVisible(selectedInstantiation.isNull() == false);
        designConfigurationDisplay_->setVLNV(selectedVLNV);

        if (previousInstance != instanceName)
        {
            // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
            emit signalContentChanged();
        }    
    }

    //-----------------------------------------------------------------------------
    // Function: ViewEditor::onDesignInstanceChanged()
    //-----------------------------------------------------------------------------
    void ViewEditor::onDesignInstanceChanged(QString const& instanceName)
    {    
        QString previousInstance = view_->getDesignInstantiationRef();

        view_->setDesignInstantiationRef(instanceName);

        QSharedPointer<AL_IPXACTModels::DesignInstantiation> selectedInstantiation;

        foreach(QSharedPointer<AL_IPXACTModels::DesignInstantiation> designInstantiation, *component()->getDesignInstantiations())
        {
            if (designInstantiation->name() == instanceName)
            {
                selectedInstantiation = designInstantiation;
            }
        }

        VLNV selectedVLNV;
        if (selectedInstantiation)
        {
            selectedVLNV = *selectedInstantiation->getDesignReference();
        }

        hierarchyGroup_->setVisible(!instanceName.isEmpty() || 
            !designConfigurationInstantiationSelector_->currentText().isEmpty());
        designDisplay_->setVisible(selectedInstantiation.isNull() == false);
        designDisplay_->setVLNV(selectedVLNV);

        if (previousInstance != instanceName)
        {
            // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
            emit signalContentChanged();
        }    
    }

    //-----------------------------------------------------------------------------
    // Function: ViewEditor::setupLayout()
    //-----------------------------------------------------------------------------
    void ViewEditor::setupLayout()
    {
        // create the scroll area
        QScrollArea* scrollArea = new QScrollArea(this);
        scrollArea->setWidgetResizable(true);
        scrollArea->setFrameShape(QFrame::NoFrame);

        QHBoxLayout* scrollLayout = new QHBoxLayout(this);
        scrollLayout->addWidget(scrollArea);
        scrollLayout->setContentsMargins(0, 0, 0, 0);

        QGroupBox* instantiationsGroup = new QGroupBox(tr("Instantiations"), this);
        QFormLayout* instancesLayout = new QFormLayout(instantiationsGroup);
        instancesLayout->addRow(tr("Component instantiation:"), componentInstantiationSelector_);
        instancesLayout->addRow(tr("Design configuration instantiation:"), designConfigurationInstantiationSelector_);
        instancesLayout->addRow(tr("Design instantiation:"), designInstantiationSelector_);

        QVBoxLayout* editorsLayout = new QVBoxLayout(hierarchyGroup_);
        editorsLayout->addWidget(designConfigurationDisplay_, 0);
        editorsLayout->addWidget(designDisplay_, 0);
        editorsLayout->addStretch();

        // create the top widget and set it under the scroll area
        QWidget* topWidget = new QWidget(scrollArea);

        // create the layout for the top widget
        QGridLayout* topLayout = new QGridLayout(topWidget);
        topLayout->addWidget(nameEditor_, 0, 0, 1, 1);
        topLayout->addWidget(componentInstantiationDisplay_, 0, 1, 1, 1); 
        topLayout->addWidget(instantiationsGroup, 1, 0, 1, 1);
        topLayout->addWidget(hierarchyGroup_, 1, 1, 2, 1);
    
        topLayout->addWidget(envIdentifier_, 2, 0, 1, 1);
        topLayout->addWidget(moduleParameterEditor_, 3, 0, 1, 2);
        topLayout->setRowStretch(0, 1);
        topLayout->setRowStretch(1, 1);
        topLayout->setRowStretch(2, 1);
        topLayout->setRowStretch(3, 5);
        topLayout->setColumnStretch(0, 1);
        topLayout->setColumnStretch(1, 1);
        topLayout->setContentsMargins(0, 0, 0, 0);

        scrollArea->setWidget(topWidget);
    }

}; // end of 'namespace AL_UI'