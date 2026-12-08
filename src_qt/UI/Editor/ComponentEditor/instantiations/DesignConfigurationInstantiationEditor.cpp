#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

//-----------------------------------------------------------------------------
// File: AL_IPXACTModels::DesignConfigurationInstantiationEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 26.01.2016
//
// Description:
// Editor for design configuration instantiations.
//-----------------------------------------------------------------------------

#include "DesignConfigurationInstantiationEditor.h"










#include <UI/Widgets/nameGroupEditor/NameGroupEditor.h>
#include <UI/Widgets/vlnvEditor/VLNVEditor.h>

#include <UI/Editor/ComponentEditor/common/ConfigurableElementFinder.h>
#include <UI/Editor/ComponentEditor/common/InstantiationConfigurableElementEditor.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationEditor::DesignConfigurationInstantiationEditor()
    //-----------------------------------------------------------------------------
    DesignConfigurationInstantiationEditor::DesignConfigurationInstantiationEditor(QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> instantiation,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        AL_KactusAPI::LibraryInterface* libHandler, QWidget* parent):
    ParameterItemEditor(component, libHandler, parent), 
    instantiation_(instantiation),
    nameGroupEditor_(new NameGroupEditor(instantiation, this,
        tr("Design configuration instance name and description"))),
    designConfigurationEditor_(0),
    parameters_(instantiation->getParameters(), component->getChoices(), parameterFinder, expressionFormatter, this),
    elementEditor_(0),
    designConfigurationParameterFinder_(new AL_KactusAPI::ListParameterFinder())
    {
        // find the main window for VLNV editor
        QWidget* parentWindow = nullptr;
        foreach(QWidget * widget, QApplication::topLevelWidgets())
        {
            QMainWindow* mainWnd = dynamic_cast<QMainWindow*>(widget);
            if (mainWnd)
            {
                parentWindow = mainWnd;
                break;
            }
        }

        createConfigurableElementEditor(parameterFinder);

        designConfigurationEditor_ = new VLNVEditor(VLNV::DESIGNCONFIGURATION, libHandler, parentWindow, this);
        designConfigurationEditor_->setTitle(tr("Design configuration reference"));
        designConfigurationEditor_->setMandatory(true);
        designConfigurationEditor_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        connect(&parameters_, SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(&parameters_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
        connect(&parameters_, SIGNAL(openReferenceTree(QString const&, QString const&)),
            this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);

        connect(&parameters_,
            SIGNAL(recalculateReferencesToParameters(QVector<QString> const&, AL_KactusAPI::AbstractParameterInterface*)),
            this,
            SIGNAL(recalculateReferencesToParameters(QVector<QString> const&, AL_KactusAPI::AbstractParameterInterface*)),
            Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&parameters_, &ParameterGroupBox::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(nameGroupEditor_, &NameGroupEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        connect(designConfigurationEditor_, SIGNAL(vlnvEdited()), this, SLOT(onHierRefChange()), Qt::UniqueConnection);
   
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(elementEditor_, &InstantiationConfigurableElementEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        connect(elementEditor_, SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(elementEditor_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        refresh();

        setupLayout();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationEditor::createConfigurableElementEditor()
    //-----------------------------------------------------------------------------
    void DesignConfigurationInstantiationEditor::createConfigurableElementEditor(
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder)
    {
        QSharedPointer<ConfigurableElementFinder> elementFinder(new ConfigurableElementFinder());

        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> multiFinder(new AL_KactusAPI::MultipleParameterFinder());
        multiFinder->addFinder(elementFinder);
        multiFinder->addFinder(parameterFinder);

        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> multiParser(new AL_KactusAPI::IPXactSystemVerilogParser(multiFinder));
        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> configurationParameterParser(
            new AL_KactusAPI::IPXactSystemVerilogParser(designConfigurationParameterFinder_));

        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> referenceParser(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder));
        ComponentParameterModel* completionModel = new ComponentParameterModel(parameterFinder, this);
        completionModel->setExpressionParser(referenceParser);

        elementEditor_ = new InstantiationConfigurableElementEditor(elementFinder, multiFinder,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter>(new AL_KactusAPI::ExpressionFormatter(multiFinder)),
            QSharedPointer<AL_KactusAPI::ExpressionFormatter>(new AL_KactusAPI::ExpressionFormatter(designConfigurationParameterFinder_)),
            multiParser, configurationParameterParser, completionModel, this);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationEditor::refresh()
    //-----------------------------------------------------------------------------
    void DesignConfigurationInstantiationEditor::refresh()
    {
	    nameGroupEditor_->refresh();
        designConfigurationEditor_->setVLNV(*instantiation_->getDesignConfigurationReference());
        parameters_.refresh();

        setupParametersAsConfigurableElements();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationEditor::onHierRefChange()
    //-----------------------------------------------------------------------------
    void DesignConfigurationInstantiationEditor::onHierRefChange()
    {
	    instantiation_->getDesignConfigurationReference()->setVLNV(designConfigurationEditor_->getVLNV());
        setupParametersAsConfigurableElements();

	    // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
	    emit signalContentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationEditor::setupParametersAsConfigurableElements()
    //-----------------------------------------------------------------------------
    void DesignConfigurationInstantiationEditor::setupParametersAsConfigurableElements()
    {
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > newParameters;
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > > newElements;

        QSharedPointer<const AL_IPXACTModels::Document> configurationDocument = handler()->getModelReadOnly(
            designConfigurationEditor_->getVLNV());
        QSharedPointer<const AL_IPXACTModels::DesignConfiguration> designConfiguration(0);
        if (configurationDocument)
        {
            designConfiguration = configurationDocument.staticCast<const AL_IPXACTModels::DesignConfiguration>();
            if (designConfiguration)
            {
                newParameters = designConfiguration->getParameters();
            }
        }

        if (instantiation_->getDesignConfigurationReference())
        {
            newElements = instantiation_->getDesignConfigurationReference()->getConfigurableElementValues();
        }

        designConfigurationParameterFinder_->setParameterList(newParameters);

        if (designConfiguration && instantiation_->getDesignConfigurationReference())
        {
            elementEditor_->setParameters(designConfiguration->getVlnv().toString(), newParameters, newElements);
        }
        else
        {
            elementEditor_->clear();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationEditor::showEvent()
    //-----------------------------------------------------------------------------
    void DesignConfigurationInstantiationEditor::showEvent(QShowEvent* event)
    {
	    QWidget::showEvent(event);
	    emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/designConfigurationInstantiation.html");
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationEditor::setupLayout()
    //-----------------------------------------------------------------------------
    void DesignConfigurationInstantiationEditor::setupLayout()
    {
        QScrollArea* scrollArea = new QScrollArea(this);
        scrollArea->setWidgetResizable(true);
        scrollArea->setFrameShape(QFrame::NoFrame);

        QHBoxLayout* scrollLayout = new QHBoxLayout(this);
        scrollLayout->addWidget(scrollArea);
        scrollLayout->setContentsMargins(0, 0, 0, 0);

        QWidget* topWidget = new QWidget(scrollArea);
        topWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        scrollArea->setWidget(topWidget);

        QGridLayout* topLayout = new QGridLayout(topWidget);
        topLayout->setContentsMargins(0, 0, 0, 0);
        topLayout->addWidget(nameGroupEditor_, 0, 0, 1, 1, Qt::AlignTop);
        topLayout->addWidget(designConfigurationEditor_, 0, 1, 1, 1, Qt::AlignTop);
        topLayout->addWidget(elementEditor_, 1, 0, 1, 1);
        topLayout->addWidget(&parameters_, 2, 0, 2, 2);
        topLayout->setRowStretch(2, 3);
    }

}; // end of 'namespace AL_UI'