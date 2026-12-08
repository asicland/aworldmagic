#include <UI/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>

//-----------------------------------------------------------------------------
// File: BusInterfaceEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 05.04.2011
//
// Description:
// Container for editors to edit a bus interface.
//-----------------------------------------------------------------------------

#include "BusInterfaceEditor.h"









namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEditor::BusInterfaceEditor()
    //-----------------------------------------------------------------------------
    BusInterfaceEditor::BusInterfaceEditor(AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::BusInterface> busif, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter, QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        QSharedPointer<AL_KactusAPI::Validator::BusInterfaceValidator> busInterfaceValidator, AL_KactusAPI::BusInterfaceInterface* busInterface,
        AL_KactusAPI::PortMapInterface* portMapInterface, QWidget* parent, QWidget* parentWnd):
    ParameterItemEditor(component, libHandler, parent),
    tabs_(this), 
    generalEditor_(libHandler, busif, component, parameterFinder, expressionFormatter, expressionParser, busInterface,
        busif->name().toStdString(), &tabs_, parentWnd),
    portmapsEditor_(libHandler, component, busInterface, busif->name().toStdString(), expressionParser,
        parameterFinder, portMapInterface, &tabs_)
    {
	    Q_ASSERT(component);
	    Q_ASSERT(libHandler);

	    QHBoxLayout* layout = new QHBoxLayout(this);
	    layout->addWidget(&tabs_);
	    layout->setContentsMargins(0, 0, 0, 0);

	    tabs_.addTab(&generalEditor_, tr("General"));
	    tabs_.addTab(&portmapsEditor_, tr("Port maps"));

#ifdef __AL_AWM_MODIFY__
        int savedIndex = AwmProperties::Inst()->PROP_Get_CompEditBusIfPortMap_Tab_LastIndex();
        if (savedIndex < 0 || savedIndex >= tabs_.count()) {
            savedIndex = 0;                      // safety: default to "General"
        }
        tabs_.setCurrentIndex(savedIndex);
        if (savedIndex == 1) {
            portmapsEditor_.setAbstractionDefinitions();
        }
#endif

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&portmapsEditor_, &BusInterfacePortMapTab::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
	    connect(&portmapsEditor_, SIGNAL(errorMessage(QString const&)),
            this, SIGNAL(errorMessage(QString const&)), Qt::UniqueConnection);
	    connect(&portmapsEditor_, SIGNAL(noticeMessage(QString const&)),
            this, SIGNAL(noticeMessage(QString const&)), Qt::UniqueConnection);
        
        connect(&portmapsEditor_, SIGNAL(increaseReferences(QString)), this,
            SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(&portmapsEditor_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&generalEditor_, &BusIfGeneralTab::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
	    connect(&generalEditor_, SIGNAL(errorMessage(QString const&)),
		    this, SIGNAL(errorMessage(QString const&)), Qt::UniqueConnection);
	    connect(&generalEditor_, SIGNAL(noticeMessage(QString const&)),
		    this, SIGNAL(noticeMessage(QString const&)), Qt::UniqueConnection);
	    
        connect(&generalEditor_, SIGNAL(nameChanged(std::string const&)),
            &portmapsEditor_, SLOT(changeBusName(std::string const&)), Qt::UniqueConnection);

        connect(&generalEditor_, SIGNAL(increaseReferences(QString)), this,
            SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(&generalEditor_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
        connect(&generalEditor_, SIGNAL(openReferenceTree(QString const&, QString const&)),
            this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);

        connect(&generalEditor_,
            SIGNAL(recalculateReferencesToParameters(QVector<QString> const&, AL_KactusAPI::AbstractParameterInterface*)),
            this,
            SIGNAL(recalculateReferencesToParameters(QVector<QString> const&, AL_KactusAPI::AbstractParameterInterface*)),
            Qt::UniqueConnection);

	    connect(&tabs_, SIGNAL(currentChanged(int)), this, SLOT(onTabChange(int)), Qt::UniqueConnection);

	    refresh();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEditor::~BusInterfaceEditor()
    //-----------------------------------------------------------------------------
    BusInterfaceEditor::~BusInterfaceEditor()
    {
	    tabs_.disconnect();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEditor::onTabChange()
    //-----------------------------------------------------------------------------
    void BusInterfaceEditor::onTabChange(int index)
    {
        AwmProperties::Inst()->PROP_Set_CompEditBusIfPortMap_Tab_LastIndex(index);  // store it

	    // if port maps tab is selected
	    if (index == 1)
        {
            portmapsEditor_.setAbstractionDefinitions();
	    }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEditor::refresh()
    //-----------------------------------------------------------------------------
    void BusInterfaceEditor::refresh()
    {
	    generalEditor_.refresh();
	    portmapsEditor_.refresh();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEditor::setProtection()
    //-----------------------------------------------------------------------------
    void BusInterfaceEditor::setProtection(bool locked)
    {
        generalEditor_.setDisabled(locked);
        portmapsEditor_.setDisabled(locked);
    }

#ifdef __AL_AWM_MODIFY__
    bool BusInterfaceEditor::IsPortMapsTabActive() const
    {
        return tabs_.currentIndex() == 1;
    }

    BusInterfacePortMapTab* BusInterfaceEditor::PortMapsEditor()
    {
        return &portmapsEditor_;
    }

    void BusInterfaceEditor::ShowPortMapsTab()
    {
        tabs_.setCurrentIndex(1);
        portmapsEditor_.setAbstractionDefinitions();
    }
#endif

}; // end of 'namespace AL_UI'