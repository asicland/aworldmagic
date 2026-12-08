#include <UI/BuildOptions.h>

//-----------------------------------------------------------------------------
// File: PortMapAutoConnector.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 03.06.2016
//
// Description:
// Automatically forms port maps between logical and physical ports.
//-----------------------------------------------------------------------------
#include <KactusAPI/PortMapInterface.h>
#include "PortMapAutoConnector.h"
#include "JaroWinklerAlgorithm.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: PortMapAutoConnector::PortMapAutoConnector()
    //-----------------------------------------------------------------------------
    PortMapAutoConnector::PortMapAutoConnector(AL_KactusAPI::PortMapInterface* portMapInterface, QObject* parent):
    QObject(parent),
    physicalPrefix_(),
    portMapInterface_(portMapInterface)
    {
        Q_ASSERT(portMapInterface != nullptr);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapAutoConnector::~PortMapAutoConnector()
    //-----------------------------------------------------------------------------
    PortMapAutoConnector::~PortMapAutoConnector()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: PortMapAutoConnector::onAutoConnect()
    //-----------------------------------------------------------------------------
    void PortMapAutoConnector::onAutoConnect()
    {
        
        ALOGD(QStringLiteral("portMapInterface_->itemCount()=%1").arg(portMapInterface_->itemCount()));

        if (portMapInterface_->itemCount() > 0)
        {
            QStringList selectedPorts;
            for (int i = 0; i < portMapInterface_->itemCount(); ++i)
            {
                if (portMapInterface_->getPhysicalPortName(i).empty() &&
                    portMapInterface_->getLogicalTieOffValue(i).empty())
                {
                    selectedPorts.append(QString::fromStdString(portMapInterface_->getLogicalPortName(i)));
                }
            }

            connectSelectedLogicalPorts(selectedPorts);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapAutoConnector::onAutoConnectLogicalSignals()
    //-----------------------------------------------------------------------------
    void PortMapAutoConnector::onAutoConnectLogicalSignals(QStringList const& logicalSignals)
    {
        connectSelectedLogicalPorts(logicalSignals);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapAutoConnector::setPrefix()
    //-----------------------------------------------------------------------------
    void PortMapAutoConnector::setPrefix(QString const& prefix)
    {
        physicalPrefix_ = prefix;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapAutoConnector::connectSelectedLogicalPorts()
    //-----------------------------------------------------------------------------
    void PortMapAutoConnector::connectSelectedLogicalPorts(QStringList const& logicalPorts)
    {
        QList<PossiblePortMaps> possiblePairings;

        AL_KactusAPI::PortAbstractionInterface* logicalInterface = portMapInterface_->getLogicalPortInterface();
        for (auto logicalPort : logicalPorts)
        {
            std::string portName(logicalPort.toStdString());

            QString presenceString(QString::fromStdString(
                portMapInterface_->getLogicalPresenceWithLogicalPort(portName)));
            AL_IPXACTModels::PresenceTypes::Presence presence = AL_IPXACTModels::PresenceTypes::str2Presence(presenceString, AL_IPXACTModels::PresenceTypes::OPTIONAL);

            if (presence != AL_IPXACTModels::PresenceTypes::ILLEGAL)
            {
                QMultiMap<double, QString> physicalPorts = getWeightedPhysicalPorts(portName, logicalInterface);

                PossiblePortMaps newPairing;
                newPairing.logicalPort_ = logicalPort;
                newPairing.possiblePhysicals_ = physicalPorts;

                possiblePairings.append(newPairing);
            }
        }

        QVector<QString> connectedPhysicals;

        for (int i = 0; i < possiblePairings.size(); i++)
        {
            QString logicalPort(possiblePairings.at(i).logicalPort_);

            QString bestMatchingPhysicalPort = getBestMatchingPhysicalPort(i, possiblePairings);

            if (!bestMatchingPhysicalPort.isEmpty())
            {
                portMapInterface_->connectPorts(logicalPort.toStdString(), bestMatchingPhysicalPort.toStdString());
                connectedPhysicals.append(bestMatchingPhysicalPort);
            }
        }

        if (!connectedPhysicals.isEmpty())
        {
            emit portMapsAutoConnected(connectedPhysicals);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapAutoConnector::getWeightedPhysicalPorts()
    //-----------------------------------------------------------------------------
    QMultiMap<double, QString> PortMapAutoConnector::getWeightedPhysicalPorts(std::string const& logicalPort,
        AL_KactusAPI::PortAbstractionInterface* logicalInterface) const
    {
        QMultiMap<double, QString> weightedPhysicalPorts;

        General::InterfaceMode busMode = portMapInterface_->getInterfaceMode();
        std::string systemGroup = portMapInterface_->getSystemGroup();

        AL_IPXACTModels::DirectionTypes::Direction logicalDirection =
            logicalInterface->getDirection(logicalPort, busMode, systemGroup);

        QMap<QString, double> availablePorts = getPortsByDirection(logicalDirection);
        if (!availablePorts.isEmpty())
        {
            QMap<QString, double> availableWeightedPorts;

            bool isValidWidth = false;
            QString logicalWidth =
                QString::fromStdString(logicalInterface->getWidth(logicalPort, busMode, systemGroup));

            int logicalWidthInt = logicalWidth.toInt(&isValidWidth);

            if (isValidWidth)
            {
                availableWeightedPorts = getPortsByLogicalWidth(logicalWidthInt, availablePorts);
            }
            else
            {
                availableWeightedPorts = availablePorts;
            }

            if (!availableWeightedPorts.isEmpty())
            {
                availableWeightedPorts =
                    weightPortsByLogicalName(QString::fromStdString(logicalPort), availableWeightedPorts);
            }

            QMapIterator<QString, double> weightIterator(availableWeightedPorts);
            while (weightIterator.hasNext())
            {
                weightIterator.next();

                weightedPhysicalPorts.insert(weightIterator.value(), weightIterator.key());
            }
        }

        return weightedPhysicalPorts;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapAutoConnector::getBestMatchingPhysicalPort()
    //-----------------------------------------------------------------------------
    QString PortMapAutoConnector::getBestMatchingPhysicalPort(int logicalIndex,
        QList<PossiblePortMaps> const& possiblePairings) const
    {
        QMultiMapIterator<double, QString> physicalIterator(possiblePairings.at(logicalIndex).possiblePhysicals_);
        physicalIterator.toBack();
        while (physicalIterator.hasPrevious())
        {
            physicalIterator.previous();

            QString physicalPort = physicalIterator.value();
            double comparisonWeight = physicalIterator.key();

            bool physicalFound = true;

            for (int j = logicalIndex + 1; j < possiblePairings.size() && physicalFound; j++)
            {
                QString comparisonLogical = possiblePairings.at(j).logicalPort_;
                double comparisonValue = possiblePairings.at(j).possiblePhysicals_.key(physicalPort);
                if (comparisonValue > comparisonWeight)
                {
                    physicalFound = false;
                }
            }

            if (physicalFound)
            {
                return physicalPort;
            }
        }

        return QString();        
    }


    //-----------------------------------------------------------------------------
    // Function: PortMapAutoConnector::getPortsByDirection()
    //-----------------------------------------------------------------------------
    QMap<QString, double> PortMapAutoConnector::getPortsByDirection(AL_IPXACTModels::DirectionTypes::Direction logicalDirection) const
    {
        AL_KactusAPI::PortsInterface* portInterface = portMapInterface_->getPhysicalPortInterface();
        QMap<QString, double> availablePorts;

        for (auto portName : portInterface->getItemNames())
        {
            if (portInterface->getDirectionType(portName) == logicalDirection)
            {
                availablePorts.insert(QString::fromStdString(portName), 2);
            }
            else if ((logicalDirection == AL_IPXACTModels::DirectionTypes::IN || logicalDirection == AL_IPXACTModels::DirectionTypes::OUT) &&
                portInterface->getDirectionType(portName) == AL_IPXACTModels::DirectionTypes::INOUT)
            {
                availablePorts.insert(QString::fromStdString(portName), 0);
            }
        }

        return availablePorts;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapAutoConnector::getPortsByLogicalWidth()
    //-----------------------------------------------------------------------------
    QMap<QString, double> PortMapAutoConnector::getPortsByLogicalWidth(double logicalWidth,
        QMap<QString, double> portList) const
    {
        const double WIDTH_WEIGHT = 0.2;
        AL_KactusAPI::PortsInterface* portInterface = portMapInterface_->getPhysicalPortInterface();

        QMap<QString, double> widthMatchingPorts;

        QMapIterator<QString, double> portIterator(portList);
        while (portIterator.hasNext())
        {
            portIterator.next();

            std::string portName = portIterator.key().toStdString();

            int calculatedLeftBound = QString::fromStdString(portInterface->getLeftBoundValue(portName)).toInt();
            int calculatedRightBound = QString::fromStdString(portInterface->getRightBoundValue(portName)).toInt();
            double portWidth = abs(calculatedLeftBound - calculatedRightBound) + 1;
            double widthSimilarity = WIDTH_WEIGHT * (qMin(logicalWidth, portWidth)/(qMax(logicalWidth, portWidth)));

            widthMatchingPorts.insert(portIterator.key(), widthSimilarity + portIterator.value());
        }

        return widthMatchingPorts;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapAutoConnector::getPortsByLogicalName()
    //-----------------------------------------------------------------------------
    QMap<QString, double> PortMapAutoConnector::weightPortsByLogicalName(QString const& logicalName,
        QMap<QString, double> portList) const
    {
        const double JARO_WINKLER_THRESHOLD = 0.75;

        QMap<QString, double> jaroDistancedPorts;

        QMapIterator<QString, double> portIterator(portList);
        while (portIterator.hasNext())
        {
            portIterator.next();        
            QString physicalName = portIterator.key();

            double jaroDistance = JaroWinklerAlgorithm::calculateJaroWinklerDistance(physicalName, physicalPrefix_ + logicalName);

            if (jaroDistance >= JARO_WINKLER_THRESHOLD)
            {
                jaroDistancedPorts.insert(portIterator.key(), jaroDistance + portIterator.value());
            }
        }

        return jaroDistancedPorts;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapAutoConnector::reorderPortsToWeight()
    //-----------------------------------------------------------------------------
    QStringList PortMapAutoConnector::reorderPortsToWeight(QMap<QString, double> portList) const
    {
        int portCount = portList.count();

        QStringList reorderedPorts;

        for (int i = 0; i < portCount; ++i)
        {
            double bestWeight = portList.first();
            QString bestPort = portList.firstKey();

            QMapIterator<QString, double> portIterator(portList);
            while(portIterator.hasNext())
            {
                portIterator.next();

                if (portIterator.value() > bestWeight)
                {
                    bestWeight = portIterator.value();
                    bestPort = portIterator.key();
                }
            }

            reorderedPorts.append(bestPort);
            portList.remove(bestPort);
        }

        return reorderedPorts;
    }

}; // end of 'namespace AL_UI'