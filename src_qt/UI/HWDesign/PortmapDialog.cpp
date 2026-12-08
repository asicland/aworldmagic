#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: PortmapDialog.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 10.6.2011
//
// Description:
// Port map dialog.
//-----------------------------------------------------------------------------

#include "PortmapDialog.h"















#include <UI/Editor/ComponentEditor/busInterfaces/portmaps/BusInterfacePortMapTab.h>








namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: PortmapDialog()
    //-----------------------------------------------------------------------------
    PortmapDialog::PortmapDialog(AL_KactusAPI::LibraryInterface* library, QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf, QSharedPointer<AL_IPXACTModels::BusInterface> otherBusIf, QWidget* parent) :
    QDialog(parent),
    busIf_(busIf),
    otherBusIf_(otherBusIf)
    {
        Q_ASSERT(library != 0);
        Q_ASSERT(component != 0);
        Q_ASSERT(busIf != 0);
        Q_ASSERT(otherBusIf != 0);

        setWindowTitle(tr("Define Port Maps"));

        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder(new AL_KactusAPI::ComponentParameterFinder(component));
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter(new AL_KactusAPI::ExpressionFormatter(parameterFinder));
        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> expressionParser(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder));


        AL_KactusAPI::BusInterfaceInterface* busInterface = AL_KactusAPI::BusInterfaceInterfaceFactory::createBusInterface(
            parameterFinder, expressionFormatter, expressionParser, component, library);

        AL_KactusAPI::AbstractionTypeInterface* absTypeInterface = busInterface->getAbstractionTypeInterface();
        AL_KactusAPI::PortMapInterface* portMapInterface = absTypeInterface->getPortMapInterface();
        if (portMapInterface)
        {
            // Create the port map widget.
            portmapWidget_ = new BusInterfacePortMapTab(library, component, busInterface, busIf->name().toStdString(),
                expressionParser, parameterFinder, portMapInterface, this);

            portmapWidget_->setAbstractionDefinitions();

            // Create a separator.
            QGroupBox* separator = new QGroupBox(this);
            separator->setFlat(true);

            // Create the buttons and their layout.
            QPushButton* btnOk = new QPushButton(tr("OK"), this);
            QPushButton* btnCancel = new QPushButton(tr("Cancel"), this);

            QHBoxLayout* buttonLayout = new QHBoxLayout();
            buttonLayout->addStretch(1);
            buttonLayout->addWidget(btnOk);
            buttonLayout->addWidget(btnCancel);

            // Create the main layout.
            QVBoxLayout* mainLayout = new QVBoxLayout(this);
            mainLayout->addWidget(portmapWidget_);
            mainLayout->addWidget(separator);
            mainLayout->addLayout(buttonLayout);

            connect(btnOk, SIGNAL(clicked()), this, SLOT(accept()));
            connect(btnCancel, SIGNAL(clicked()), this, SLOT(reject()));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ~PortmapDialog()
    //-----------------------------------------------------------------------------
    PortmapDialog::~PortmapDialog()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: accept()
    //-----------------------------------------------------------------------------
    void PortmapDialog::accept()
    {
        QDialog::accept();
    }

}; // end of 'namespace AL_UI'