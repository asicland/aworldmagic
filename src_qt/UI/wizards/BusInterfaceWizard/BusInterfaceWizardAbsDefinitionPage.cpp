#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: BusInterfaceWizardAbsDefinitionPage.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 25.11.2013
//
// Description:
// Bus interface wizard page for editing bus and abstraction definitions.
//-----------------------------------------------------------------------------

#include "BusInterfaceWizardAbsDefinitionPage.h"

#include "BusInterfaceWizard.h"





















#include <UI/Editor/ComponentEditor/ports/PortsDelegate.h>






namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardAbsDefinitionPage::BusInterfaceWizardAbsDefinitionPage()
    // Changed: 04.09.2026 — Embed Ex2 AbstractionDefinitionEditor; drop portRenamed (Ex2 has no signal).
    //-----------------------------------------------------------------------------
    BusInterfaceWizardAbsDefinitionPage::BusInterfaceWizardAbsDefinitionPage(QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf, AL_KactusAPI::LibraryInterface* lh, QStringList physicalPorts,
        BusInterfaceWizard* parent, VLNV& absDefVLNV, QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        SignalNamingPolicy namingPolicy /* = NAME */):
    QWizardPage(parent),
        handler_(lh),
        component_(component),
        busIf_(busIf),
        absDefVLNV_(absDefVLNV),
        physicalPorts_(physicalPorts),
        editor_(this, handler_, nullptr),
        portNamesPolicy_(namingPolicy),
        portMappings_(),
        hasChanged_(false),
        mappingMode_(NO_GENERATION),
        expressionParser_(expressionParser)
    {       
        setTitle(tr("Abstraction Definition"));
        setSubTitle(tr("Verify the logical signals in the abstraction definition."));
        setFinalPage(false);

        // Changed: 04.09.2026 — Keep portRemoved only; Ex2 has no portRenamed signal.
        connect(&editor_, SIGNAL(portRemoved(QString const&, const General::InterfaceMode)), 
            this, SLOT(portRemoved(QString const&, const General::InterfaceMode)), Qt::UniqueConnection);
        
        setupLayout();    
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardAbsDefinitionPage::nextId()
    //-----------------------------------------------------------------------------
    int BusInterfaceWizardAbsDefinitionPage::nextId() const
    {
        return BusInterfaceWizard::PAGE_PORTMAPS;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardAbsDefinitionPage::initializePage()
    //-----------------------------------------------------------------------------
    void BusInterfaceWizardAbsDefinitionPage::initializePage()
    {   
        VLNV abstractionReference;
        if (busIf_->getAbstractionTypes() && busIf_->getAbstractionTypes()->size() == 1 &&
            busIf_->getAbstractionTypes()->first()->getAbstractionRef())
        {
            abstractionReference = *busIf_->getAbstractionTypes()->first()->getAbstractionRef().data();
        }

        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef;
        bool newAbsDef = false;
        if (abstractionReference.isValid())
        {
            absDef = handler_->getModel<AL_IPXACTModels::AbstractionDefinition>(abstractionReference);

            newAbsDef = (absDefVLNV_.isValid() && abstractionReference == absDefVLNV_);
        }

        portMappings_.clear();
        
        if (newAbsDef && absDef)
        {
            mappingMode_ = GENERATE_ALL;
            createLogicalPortsAndMappings(physicalPorts_, absDef);
        }
        else if (absDef && absDef->getPortNames(busIf_->getInterfaceMode()).size() == 1)
        {
            mappingMode_ = GENERATE_SINGLE;
            QString logicalSignal = absDef->getPortNames(busIf_->getInterfaceMode()).first();
            createLogicalMappings(physicalPorts_, logicalSignal, 
                absDef->getPortDirection(logicalSignal, busIf_->getInterfaceMode(), busIf_->getSystem()));
        }
        else
        {
            mappingMode_ = NO_GENERATION;
        }

        editor_.setAbsDef(absDef);
        editor_.setProtection(!newAbsDef);   
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardAbsDefinitionPage::validatePage()
    //-----------------------------------------------------------------------------
    bool BusInterfaceWizardAbsDefinitionPage::validatePage()
    {    
        QVector<QString> errors;
        bool valid = editor_.validate(errors);

        if (!valid)
        {
            QMessageBox warningDialog(QMessageBox::Warning, tr("Warning"),
                tr("Bus definition has the following error(s):\n") + QStringList(errors.toList()).join("\n"),
                QMessageBox::Ok, this);        
            warningDialog.exec();
            return false;
        }
        
        if (busIf_->getAbstractionTypes() && busIf_->getAbstractionTypes()->size() == 1 &&
            busIf_->getAbstractionTypes()->first()->getAbstractionRef() && absDefVLNV_.isValid() &&
            *busIf_->getAbstractionTypes()->first()->getAbstractionRef().data() == absDefVLNV_)
        {
            editor_.save();
        }
        
        createPortMaps();

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardAbsDefinitionPage::portRenamed()
    //-----------------------------------------------------------------------------
    void BusInterfaceWizardAbsDefinitionPage::portRenamed(QString const& oldName, QString const& newName)
    {
        for (QMap<QString, QString>::iterator i = portMappings_.begin(); i != portMappings_.end(); i++)
        {
            if (QString::compare(i.value(), oldName) == 0)
            {
                portMappings_.insert(i.key(), newName);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardAbsDefinitionPage::portRemoved()
    //-----------------------------------------------------------------------------
    void BusInterfaceWizardAbsDefinitionPage::portRemoved(QString const& portName, const General::InterfaceMode mode)
    {
        if (mode == busIf_->getInterfaceMode() || mode == General::INTERFACE_MODE_COUNT)
        {
            QStringList removeable;
            for (QMap<QString, QString>::iterator i = portMappings_.begin(); i != portMappings_.end(); i++)
            {
                if (QString::compare(i.value(), portName) == 0 && !removeable.contains(i.key()))
                {
                    removeable.append(i.key());
                }
            }

            for (QString const& port : removeable)
            {
                portMappings_.remove(port);
            }
        }       
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardAbsDefinitionPage::setupLayout()
    //-----------------------------------------------------------------------------
    void BusInterfaceWizardAbsDefinitionPage::setupLayout()
    {
        QVBoxLayout* topLayout = new QVBoxLayout(this);
        topLayout->addWidget(&editor_);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardAbsDefinitionPage::createLogicalPortsAndMappings()
    //-----------------------------------------------------------------------------
    void BusInterfaceWizardAbsDefinitionPage::createLogicalPortsAndMappings(QStringList const& physPorts, 
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef)
    {
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortAbstraction> > > logicalPorts = absDef->getLogicalPorts(); 
        logicalPorts->clear();

        for (QString const& port : physPorts)
        {
            QSharedPointer<AL_IPXACTModels::Port> physPort = component_->getPort(port);
            AL_IPXACTModels::DirectionTypes::Direction portDirection = physPort->getDirection();
            int portWidth = getPortSize(physPort);

            QSharedPointer<AL_IPXACTModels::PortAbstraction> absPort(0);

            QRegularExpression indexExp("\\[(\\d+)\\]");
            QString absPortName = physPort->name().toUpper();        
            if (portNamesPolicy_ == DESCRIPTION)
            {
                absPortName = physPort->description().toUpper();
                absPortName.remove(indexExp);
                absPort = findPortByName(absPortName, logicalPorts);
            }

            if (!absPort.isNull())
            {
                int index = indexExp.match(absPortName).captured(1).toInt(); //!< On failed capture, index = 0.
                int masterPortWidth =
                    expressionParser_->parseExpression(absPort->getWire()->getMasterPort()->getWidth()).toInt();
                int physicalPortSize = index + getPortSize(physPort);
                int newSize = qMax(masterPortWidth, physicalPortSize);

                absPort->getWire()->getMasterPort()->setWidth(QString::number(newSize));
                absPort->getWire()->getSlavePort()->setWidth(QString::number(newSize));
            }
            else
            {
                absPort = createAbsPort(absPortName, portDirection, portWidth);
                logicalPorts->append(absPort);
            }               
            portMappings_.insert(port, absPortName);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardAbsDefinitionPage::createLogicalMappings()
    //-----------------------------------------------------------------------------
    void BusInterfaceWizardAbsDefinitionPage::createLogicalMappings(QStringList const& physPorts, 
        QString const& logicalPort, AL_IPXACTModels::DirectionTypes::Direction logicalDirection)
    {
        for (QString const& physPort : physPorts)
        {
            AL_IPXACTModels::DirectionTypes::Direction physDirection = component_->getPort(physPort)->getDirection();
            if (logicalDirection == AL_IPXACTModels::DirectionTypes::INOUT || physDirection == AL_IPXACTModels::DirectionTypes::INOUT ||
                logicalDirection == physDirection )
            {
                portMappings_.insert(physPort, logicalPort);
            }        
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardAbsDefinitionPage::createPortMaps()
    //-----------------------------------------------------------------------------
    void BusInterfaceWizardAbsDefinitionPage::createPortMaps()
    {
        QList<QSharedPointer<AL_IPXACTModels::PortMap> > portMaps;            
        if (mappingMode_ != NO_GENERATION && busIf_->getAbstractionTypes() &&
            busIf_->getAbstractionTypes()->size() == 1 && busIf_->getAbstractionTypes()->first()->getAbstractionRef())
        {
            QSharedPointer<AL_IPXACTModels::Document> libComp =  
                handler_->getModel(*busIf_->getAbstractionTypes()->first()->getAbstractionRef());
            QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef = libComp.dynamicCast<AL_IPXACTModels::AbstractionDefinition>();
            if (absDef)
            {
                int logicalMax = 0;
                for (QString const& port : physicalPorts_)
                {
                    QString logicalName = portMappings_.value(port);

                    // Map only to logical signals that are defined.
                    if (absDef->hasPort(logicalName, busIf_->getInterfaceMode()))
                    {
                        QSharedPointer<AL_IPXACTModels::Port> physPort = component_->getPort(port);
                        int portWidth = getPortSize(physPort);

                        if (portWidth < 1)
                        {
                            portWidth = 1;
                        }

                        // By default, map whole port aligned to logical bit 0.                                        
                        int lowerLogical = 0;
                        int higherLogical = portWidth - 1;

                        // Use bit index in description to map to logical signal, if logical signals
                        // are generated from the physical ports and index is found in description.
                        QRegularExpression indexExp("\\[(\\d+)\\]");                    
                        if ( (mappingMode_ == GENERATE_SINGLE || portNamesPolicy_ == DESCRIPTION) && 
                            physPort->description().contains(indexExp))
                        {
                            lowerLogical = indexExp.match(physPort->description()).captured(1).toInt();
                            higherLogical += lowerLogical;                       
                        }
                        // If all ports are mapped to a single logical port, map them in ascending bit order.
                        else if (mappingMode_ == GENERATE_SINGLE)
                        {
                            lowerLogical = logicalMax;
                            higherLogical = lowerLogical + portWidth - 1;
                            logicalMax = lowerLogical + portWidth;
                        }

                        QString absWidth = absDef->getPort(logicalName)->getWire()->getWidth(
                            busIf_->getInterfaceMode(), busIf_->getSystem());
                        if (absWidth.isEmpty() || higherLogical < absWidth.toInt())
                        {
                            QSharedPointer<AL_IPXACTModels::PortMap> portMap(new AL_IPXACTModels::PortMap());

                            QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort(new AL_IPXACTModels::PortMap::LogicalPort());
                            logicalPort->name_ = logicalName;
                            logicalPort->range_ = QSharedPointer<AL_IPXACTModels::Range>(new AL_IPXACTModels::Range(QString::number(higherLogical), 
                                QString::number(lowerLogical)));
                            portMap->setLogicalPort(logicalPort);

                            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physicalPort(new AL_IPXACTModels::PortMap::PhysicalPort(port));

                            physicalPort->partSelect_ = 
                                QSharedPointer<AL_IPXACTModels::PartSelect>(new AL_IPXACTModels::PartSelect(QString::number(portWidth - 1),
                                QStringLiteral("0")));
                            portMap->setPhysicalPort(physicalPort);
                            portMaps.append(portMap);
                        }
                    }
                }
            }
        }

        if (busIf_->getAbstractionTypes() && busIf_->getAbstractionTypes()->first()->getAbstractionRef())
        {
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap> > > busIfPortMaps = 
                busIf_->getAbstractionTypes()->first()->getPortMaps();
            busIfPortMaps->clear();
            busIfPortMaps->append(portMaps);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardAbsDefinitionPage::createAbsPort()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::PortAbstraction> BusInterfaceWizardAbsDefinitionPage::createAbsPort(QString const& portName, 
        AL_IPXACTModels::DirectionTypes::Direction portDirection, int portWidth)
    {
        QSharedPointer<AL_IPXACTModels::PortAbstraction> absPort(new AL_IPXACTModels::PortAbstraction());
        absPort->setLogicalName(portName);
        absPort->setWire(QSharedPointer<AL_IPXACTModels::WireAbstraction>(new AL_IPXACTModels::WireAbstraction()));

        if (busIf_->getInterfaceMode() == General::MASTER || busIf_->getInterfaceMode() == General::MIRROREDMASTER)
        {
            QSharedPointer<AL_IPXACTModels::WirePort> masterPort(new AL_IPXACTModels::WirePort());
            masterPort->setDirection(portDirection);

            QSharedPointer<AL_IPXACTModels::WirePort> slavePort(new AL_IPXACTModels::WirePort());
            slavePort->setDirection(AL_IPXACTModels::DirectionTypes::convert2Mirrored(portDirection));

            absPort->getWire()->setMasterPort(masterPort);
            absPort->getWire()->setSlavePort(slavePort);

            if (portWidth > 0)
            {    
                masterPort->setWidth(QString::number(portWidth));
                slavePort->setWidth(QString::number(portWidth));
            }
        } 
        else if (busIf_->getInterfaceMode() == General::SLAVE || busIf_->getInterfaceMode() == General::MIRROREDSLAVE)
        {
            QSharedPointer<AL_IPXACTModels::WirePort> slavePort(new AL_IPXACTModels::WirePort());
            slavePort->setDirection(portDirection);

            QSharedPointer<AL_IPXACTModels::WirePort> masterPort(new AL_IPXACTModels::WirePort());
            masterPort->setDirection(AL_IPXACTModels::DirectionTypes::convert2Mirrored(portDirection));

            absPort->getWire()->setSlavePort(slavePort);
            absPort->getWire()->setMasterPort(masterPort);

            if (portWidth > 0)
            {
                masterPort->setWidth(QString::number(portWidth));
                slavePort->setWidth(QString::number(portWidth));
            }
        }
        else //if(busIf_->getInterfaceMode() == General::SYSTEM || 
             //busIf_->getInterfaceMode() == General::MIRROREDSYSTEM)
        {
            QSharedPointer<AL_IPXACTModels::WirePort> systemPort(new AL_IPXACTModels::WirePort());
            systemPort->setDirection(portDirection);

            absPort->getWire()->addSystemPort(systemPort);

            if (portWidth > 0)
            {
                systemPort->setWidth(QString::number(portWidth));
            }
        }
        
        return absPort;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardAbsDefinitionPage::findPortByName()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::PortAbstraction> BusInterfaceWizardAbsDefinitionPage::findPortByName(QString const& portName, 
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortAbstraction> > > ports)
    {
        for (auto const& port : *ports)
        {
            if (QString::compare(portName, port->getLogicalName()) == 0)
            {
                return port;
            }
        }
        return QSharedPointer<AL_IPXACTModels::PortAbstraction>(0);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizardAbsDefinitionPage::getPortSize()
    //-----------------------------------------------------------------------------
    int BusInterfaceWizardAbsDefinitionPage::getPortSize(QSharedPointer<AL_IPXACTModels::Port> targetPort) const
    {
        int portLeftBound = expressionParser_->parseExpression(targetPort->getLeftBound()).toInt();
        int portRightBound = expressionParser_->parseExpression(targetPort->getRightBound()).toInt();

        return abs(portLeftBound - portRightBound) + 1;
    }

}; // end of 'namespace AL_UI'
