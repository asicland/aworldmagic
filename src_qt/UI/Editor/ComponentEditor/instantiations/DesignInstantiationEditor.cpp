#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
//-----------------------------------------------------------------------------
// File: DesignInstantiationEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 26.01.2016
//
// Description:
// Editor for design configuration instantiation.
//-----------------------------------------------------------------------------

#include "DesignInstantiationEditor.h"









#include <UI/Widgets/nameGroupEditor/NameGroupEditor.h>

#include <UI/Editor/ComponentEditor/common/InstantiationConfigurableElementEditor.h>
#include <UI/Editor/ComponentEditor/common/ConfigurableElementFinder.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationEditor::DesignInstantiationEditor()
    //-----------------------------------------------------------------------------
    DesignInstantiationEditor::DesignInstantiationEditor(QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::DesignInstantiation> instantiation, AL_KactusAPI::LibraryInterface* libHandler,
        QSharedPointer<AL_KactusAPI::ParameterFinder> componentParameterFinder, QWidget* parent):
    ItemEditor(component, libHandler, parent),
    instantiation_(instantiation),
    nameGroupEditor_(new NameGroupEditor(instantiation, this, tr("Design instance name and description"))),
    designEditor_(0),
    elementEditor_(0),
    designParameterFinder_(new AL_KactusAPI::ListParameterFinder())
    {
#ifdef __AL_AWM_MODIFY__
        Q_ASSERT(false);

#else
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

        QSharedPointer<ConfigurableElementFinder> elementFinder(new ConfigurableElementFinder());

        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> multiFinder(new AL_KactusAPI::MultipleParameterFinder());
        multiFinder->addFinder(componentParameterFinder);
        multiFinder->addFinder(elementFinder);

        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> multiParser(new AL_KactusAPI::IPXactSystemVerilogParser(multiFinder));
        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> designParameterParser(
            new AL_KactusAPI::IPXactSystemVerilogParser(designParameterFinder_));

        ComponentParameterModel* designParametersModel = new ComponentParameterModel(componentParameterFinder, this);
        designParametersModel->setExpressionParser(designParameterParser);

        elementEditor_ = new InstantiationConfigurableElementEditor(elementFinder, multiFinder,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter>(new AL_KactusAPI::ExpressionFormatter(multiFinder)),
            QSharedPointer<AL_KactusAPI::ExpressionFormatter>(new AL_KactusAPI::ExpressionFormatter(designParameterFinder_)), multiParser,
            designParameterParser, designParametersModel, this);

        designEditor_ = new VLNVEditor(VLNV::DESIGN, libHandler, parentWindow, this);
        designEditor_->setTitle(tr("Design reference"));
        designEditor_->setMandatory(true);
        designEditor_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(nameGroupEditor_, &NameGroupEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        connect(designEditor_, SIGNAL(vlnvEdited()), this, SLOT(onHierRefChange()), Qt::UniqueConnection);
   
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(elementEditor_, &InstantiationConfigurableElementEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        connect(elementEditor_, SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(elementEditor_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        refresh();
        setupLayout();
#endif
    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationEditor::~DesignInstantiationEditor()
    //-----------------------------------------------------------------------------
    DesignInstantiationEditor::~DesignInstantiationEditor()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationEditor::refresh()
    //-----------------------------------------------------------------------------
    void DesignInstantiationEditor::refresh()
    {
	    nameGroupEditor_->refresh();
	    designEditor_->setVLNV(*instantiation_->getDesignReference());
        setupParametersAsConfigurableElements();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationEditor::onHierRefChange()
    //-----------------------------------------------------------------------------
    void DesignInstantiationEditor::onHierRefChange()
    {
	    instantiation_->getDesignReference()->setVLNV(designEditor_->getVLNV());
        setupParametersAsConfigurableElements();

        // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
        emit signalContentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationEditor::setupParametersAsConfigurableElements()
    //-----------------------------------------------------------------------------
    void DesignInstantiationEditor::setupParametersAsConfigurableElements()
    {
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > newParameters;
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > > newElements;

        QSharedPointer<const AL_IPXACTModels::Design> currentDesign;
        QSharedPointer<const AL_IPXACTModels::Document> designDocument = handler()->getModel(designEditor_->getVLNV());
        if (designDocument)
        {
            currentDesign = designDocument.staticCast<const AL_IPXACTModels::Design>();
            if (currentDesign)
            {
                newParameters = currentDesign->getParameters();
            }
        }
        if (instantiation_->getDesignReference())
        {
            newElements = instantiation_->getDesignReference()->getConfigurableElementValues();
        }

        designParameterFinder_->setParameterList(newParameters);

        if (currentDesign && instantiation_->getDesignReference())
        {
            elementEditor_->setParameters(currentDesign->getVlnv().toString(), newParameters, newElements);
        }
        else
        {
            elementEditor_->clear();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationEditor::showEvent()
    //-----------------------------------------------------------------------------
    void DesignInstantiationEditor::showEvent(QShowEvent* event)
    {
	    QWidget::showEvent(event);
	    emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/designInstantiation.html");
    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationEditor::setupLayout()
    //-----------------------------------------------------------------------------
    void DesignInstantiationEditor::setupLayout()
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
        topLayout->addWidget(designEditor_, 0, 1, 1, 1, Qt::AlignTop);
        topLayout->addWidget(elementEditor_, 1, 0, 2, 1);
        topLayout->setRowStretch(1, 3);
    }

}; // end of 'namespace AL_UI'