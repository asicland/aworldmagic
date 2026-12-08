#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

//-----------------------------------------------------------------------------
// File: BusIfGeneralTab.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 05.04.2011
//
// Description:
// Container for editor on the general tab of a bus interface editor.
//-----------------------------------------------------------------------------












#include <UI/Editor/ComponentEditor/busInterfaces/AbstractionTypesEditor.h>

#include "BusIfGeneralTab.h"


namespace AL_UI
{

    //-----
    // Function: BusIfGeneralTab::BusIfGeneralTab()
    // Changed: 18.10.2026 — Dropped bus definitions no longer add an abstraction definition.
    //-----
    BusIfGeneralTab::BusIfGeneralTab(AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::BusInterface> busif,
        QSharedPointer<AL_IPXACTModels::Component> component, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter, QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        AL_KactusAPI::BusInterfaceInterface* busInterface, std::string busName, QWidget* parent, QWidget* parentWnd):
    QWidget(parent),
    busInterface_(busInterface),
    nameEditor_(busif, this, tr("Name and description")),
    busType_(VLNV::BUSDEFINITION, libHandler, parentWnd, this),
    abstractionEditor_(new AbstractionTypesEditor(component, libHandler, busInterface_->getAbstractionTypeInterface(),
        parentWnd, this)),
    modeStack_(busInterface_, busName, component, parameterFinder, libHandler, expressionParser, this),
    details_(busInterface_, busName, this),
    parameters_(busif->getParameters(), component->getChoices(), parameterFinder, expressionFormatter, this),
    libHandler_(libHandler)
    {
	    Q_ASSERT_X(libHandler, "BusIfGeneralTab constructor", "Null AL_KactusAPI::LibraryInterface-pointer given as parameter");
        Q_ASSERT(busInterface_);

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

        connect(&modeStack_, SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(&modeStack_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

	    connect(&nameEditor_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
        connect(&nameEditor_, SIGNAL(nameChanged()), this, SLOT(onNameChanged()), Qt::UniqueConnection);

	    connect(&busType_, SIGNAL(vlnvEdited()), this, SLOT(onBusTypeChanged()), Qt::UniqueConnection);
	    connect(&details_, SIGNAL(modeSelected(General::InterfaceMode)),
		    this, SLOT(onModeChanged(General::InterfaceMode)), Qt::UniqueConnection);
	    connect(&modeStack_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
	    connect(&details_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
	    connect(&parameters_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);

        // Changed: 18.10.2026 — A dropped bus definition no longer adds an abstraction definition.
        connect(abstractionEditor_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);

	    busType_.setTitle(tr("Bus definition"));

        setupLayout();
    }

    //-----------------------------------------------------------------------------
    // Function: BusIfGeneralTab::~BusIfGeneralTab()
    //-----------------------------------------------------------------------------
    BusIfGeneralTab::~BusIfGeneralTab()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: busifgeneraltab::onNameChanged()
    //-----------------------------------------------------------------------------
    void BusIfGeneralTab::onNameChanged()
    {
        std::string newName = nameEditor_.name().toStdString();
        details_.changeName(newName);
        modeStack_.nameChanged(newName);

        emit nameChanged(newName);
    }

    //-----------------------------------------------------------------------------
    // Function: BusIfGeneralTab::refresh()
    //-----------------------------------------------------------------------------
    void BusIfGeneralTab::refresh()
    {
        onNameChanged();
        std::string currentName = nameEditor_.name().toStdString();

	    nameEditor_.refresh();
        busType_.setVLNV(busInterface_->getBusType(currentName));

        busInterface_->setupSubInterfaces(currentName);

	    modeStack_.refresh();
	    details_.refresh();
	    parameters_.refresh();
    }

    //-----------------------------------------------------------------------------
    // Function: BusIfGeneralTab::isValid()
    //-----------------------------------------------------------------------------
    VLNV BusIfGeneralTab::getBusType() const
    {
	    return busType_.getVLNV();
    }

    //-----------------------------------------------------------------------------
    // Function: BusIfGeneralTab::onBusTypeChanged()
    //-----------------------------------------------------------------------------
    void BusIfGeneralTab::onBusTypeChanged()
    {
        busInterface_->setBustype(nameEditor_.name().toStdString(), busType_.getVLNV());

        modeStack_.refresh();

	    emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: BusIfGeneralTab::setBusTypesLocked()
    //-----------------------------------------------------------------------------
    void BusIfGeneralTab::setBusTypesLock(bool locked)
    {
        busType_.setEnabled(!locked);
        abstractionEditor_->setEnabled(!locked);
    }

    //-----------------------------------------------------------------------------
    // Function: BusIfGeneralTab::onModeChanged()
    //-----------------------------------------------------------------------------
    void BusIfGeneralTab::onModeChanged(General::InterfaceMode mode)
    {
	    modeStack_.setMode(mode);
	    emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: BusIfGeneralTab::showEvent()
    //-----------------------------------------------------------------------------
    void BusIfGeneralTab::showEvent(QShowEvent* event)
    {
	    QWidget::showEvent(event);
	    emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/businterfacegeneral.html");
        
    }

    //-----------------------------------------------------------------------------
    // Function: BusIfGeneralTab::onSetBusType()
    //-----------------------------------------------------------------------------
    void BusIfGeneralTab::onSetBusType(VLNV const& busDefVLNV)
    {
        busInterface_->setBustype(nameEditor_.name().toStdString(), busType_.getVLNV());

	    busType_.setVLNV(busDefVLNV);
	    emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: BusIfGeneralTab::setupLayout()
    //-----------------------------------------------------------------------------
    void BusIfGeneralTab::setupLayout()
    {
        QScrollArea* scrollArea = new QScrollArea(this);
        scrollArea->setWidgetResizable(true);
        scrollArea->setFrameShape(QFrame::NoFrame);

        QHBoxLayout* scrollLayout = new QHBoxLayout(this);
        scrollLayout->addWidget(scrollArea);
        scrollLayout->setContentsMargins(0, 0, 0, 0);

        // create the top widget and set it under the scroll area
        QWidget* topWidget = new QWidget(scrollArea);
        topWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        QGridLayout* topLayout = new QGridLayout(topWidget);

        topLayout->addWidget(&nameEditor_, 0, 0, 1, 1);
        topLayout->addWidget(&busType_, 0, 1, 1, 1);
        topLayout->addWidget(&details_, 1, 0, 1, 1);
        topLayout->addWidget(abstractionEditor_, 1, 1, 2, 1);
        topLayout->addWidget(&modeStack_, 2, 0, 1, 1);
        topLayout->addWidget(&parameters_, 3, 0, 1, 2);

        topLayout->setRowStretch(0, 5);
        topLayout->setRowStretch(1, 5);
        topLayout->setRowStretch(2, 5);
        topLayout->setRowStretch(3, 10);

        scrollArea->setWidget(topWidget);
    }

}; // end of 'namespace AL_UI'