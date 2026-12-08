#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: HWColumnAddCommand.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 24.10.2017
//
// Description:
// Undo command for adding HW graphics columns.
//-----------------------------------------------------------------------------

#include "HWColumnAddCommand.h"

#include <UI/Common/graphicsItems/GraphicsColumn.h>
#include <UI/Common/graphicsItems/GraphicsColumnLayout.h>

#include <UI/Common/DesignDiagram.h>
#include <UI/HWDesign/HierarchicalPortItem.h>




namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: HWColumnAddCommand::HWColumnAddCommand()
    //-----------------------------------------------------------------------------
    HWColumnAddCommand::HWColumnAddCommand(GraphicsColumnLayout* layout, GraphicsColumn* column,
        DesignDiagram* diagram, QUndoCommand* parent):
    GraphicsColumnAddCommand(layout, column, diagram, parent),
    missingAdHocPortItems_(getMissingAdHocPortItems())
    {

    }

    //-----------------------------------------------------------------------------
    // Function: HWColumnAddCommand::getMissingAdHocPortItems()
    //-----------------------------------------------------------------------------
    QVector<HierarchicalPortItem*> HWColumnAddCommand::getMissingAdHocPortItems() const
    {
        QVector<HierarchicalPortItem*> missingAdHocInterfaces;

        QVector<QSharedPointer<AL_IPXACTModels::Port> > missingPorts = getMissingAdHocPorts();

        if (!missingPorts.isEmpty())
        {
            QSharedPointer<AL_IPXACTModels::VendorExtension> adhocExtension = getDiagram()->getDesign()->getAdHocPortPositions();
            QSharedPointer<AL_IPXACTModels::Kactus2Group> adhocGroup = adhocExtension.dynamicCast<AL_IPXACTModels::Kactus2Group>();
            if (!adhocGroup)
            {
                adhocGroup = QSharedPointer<AL_IPXACTModels::Kactus2Group>(new AL_IPXACTModels::Kactus2Group("kactus2:adHocVisibilities"));
                getDiagram()->getDesign()->getVendorExtensions()->append(adhocGroup);
            }

            foreach (QSharedPointer<AL_IPXACTModels::Port> port, missingPorts)
            {
                QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> newAdHocPosition = getAdHocPositionExtension(adhocGroup, port);

                HierarchicalPortItem* newAdHocItem =
                    new HierarchicalPortItem(getDiagram()->getEditedComponent(), port, newAdHocPosition);

                missingAdHocInterfaces.append(newAdHocItem);
            }
        }

        return missingAdHocInterfaces;
    }


    //-----------------------------------------------------------------------------
    // Function: HWColumnAddCommand::getMissingPorts()
    //-----------------------------------------------------------------------------
    QVector<QSharedPointer<AL_IPXACTModels::Port> > HWColumnAddCommand::getMissingAdHocPorts() const
    {
        QVector<QSharedPointer<AL_IPXACTModels::Port> > missingPorts;

        foreach (QSharedPointer<AL_IPXACTModels::Port> adhocPort, *getDiagram()->getEditedComponent()->getPorts())
        {
            if (adhocPort->isAdHocVisible() && !portExistsInDiagram(adhocPort))
            {
                missingPorts.append(adhocPort);
            }
        }

        return missingPorts;

    }

    //-----------------------------------------------------------------------------
    // Function: HWColumnAddCommand::portExistsInDiagram()
    //-----------------------------------------------------------------------------
    bool HWColumnAddCommand::portExistsInDiagram(QSharedPointer<AL_IPXACTModels::Port> adHocPort) const
    {
        QString portName = adHocPort->name();

        if (getDiagram()->getDiagramAdHocPort(portName))
        {
            return true;
        }

        return false;
    }
    //-----------------------------------------------------------------------------
    // Function: HWColumnAddCommand::getPositionExtension()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> HWColumnAddCommand::getAdHocPositionExtension(
        QSharedPointer<AL_IPXACTModels::Kactus2Group> positionGroup, QSharedPointer<AL_IPXACTModels::Port> adhocPort) const
    {
        foreach (QSharedPointer<AL_IPXACTModels::VendorExtension> extension, positionGroup->getByType("kactus2:adHocVisible"))
        {
            QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> adhocPosition = extension.dynamicCast<AL_IPXACTModels::Kactus2Placeholder>();
            if (adhocPosition && adhocPosition->getAttributeValue(QString("portName")) == adhocPort->name())
            {
                return adhocPosition;
            }
        }

        QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> newAdHocPosition(new AL_IPXACTModels::Kactus2Placeholder("kactus2:adHocVisible"));
        return newAdHocPosition;
    }

    //-----------------------------------------------------------------------------
    // Function: HWColumnAddCommand::~HWColumnAddCommand()
    //-----------------------------------------------------------------------------
    HWColumnAddCommand::~HWColumnAddCommand()
    {
        if (columnShouldBeDeleted())
        {
            while (!missingAdHocPortItems_.isEmpty())
            {
                HierarchicalPortItem* firstAdHoc = missingAdHocPortItems_.takeFirst();
                delete firstAdHoc;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWColumnAddCommand::undo()
    //-----------------------------------------------------------------------------
    void HWColumnAddCommand::undo()
    {
        if (getColumn()->getColumnDesc()->getAllowedItems() & AL_IPXACTModels::ColumnTypes::INTERFACE &&
            !missingAdHocPortItems_.isEmpty())
        {
            removeMissingPortsFromDesign();
        }

        GraphicsColumnAddCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: HWColumnAddCommand::removeMissingPortsFromDesign()
    //-----------------------------------------------------------------------------
    void HWColumnAddCommand::removeMissingPortsFromDesign()
    {
        QSharedPointer<AL_IPXACTModels::VendorExtension> adhocExtension = getDiagram()->getDesign()->getAdHocPortPositions();
        QSharedPointer<AL_IPXACTModels::Kactus2Group> adhocGroup = adhocExtension.dynamicCast<AL_IPXACTModels::Kactus2Group>();
    
        foreach (HierarchicalPortItem* adHocItem, missingAdHocPortItems_)
        {
            getColumn()->removeItem(adHocItem);

            foreach(QSharedPointer<AL_IPXACTModels::VendorExtension> extension, adhocGroup->getByType("kactus2:adHocVisible"))
            {
                QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> portExtension = extension.dynamicCast<AL_IPXACTModels::Kactus2Placeholder>();
                if (portExtension->getAttributeValue("portName") == adHocItem->name())
                {
                    adhocGroup->removeFromGroup(portExtension);
                }
            }
        }
    
        if (adhocGroup->getByType("kactus2:adHocVisible").isEmpty())
        {
            getDiagram()->getDesign()->getVendorExtensions()->removeAll(adhocExtension);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWColumnAddCommand::redo()
    //-----------------------------------------------------------------------------
    void HWColumnAddCommand::redo()
    {
        if (getColumn()->getColumnDesc()->getAllowedItems() & AL_IPXACTModels::ColumnTypes::INTERFACE &&
            !missingAdHocPortItems_.isEmpty())
        {
            addMissingPortsToNewColumn();
        }

        GraphicsColumnAddCommand::redo();
    }

    //-----------------------------------------------------------------------------
    // Function: HWColumnAddCommand::addMissingPortsToNewColumn()
    //-----------------------------------------------------------------------------
    void HWColumnAddCommand::addMissingPortsToNewColumn()
    {
        QSharedPointer<AL_IPXACTModels::VendorExtension> adHocPortPositions = getDiagram()->getDesign()->getAdHocPortPositions();
        QSharedPointer<AL_IPXACTModels::Kactus2Group> adhocGroup = adHocPortPositions.dynamicCast<AL_IPXACTModels::Kactus2Group>();
        if (!adhocGroup)
        {
            adhocGroup = QSharedPointer<AL_IPXACTModels::Kactus2Group>(new AL_IPXACTModels::Kactus2Group("kactus2:adHocVisibilities"));
            getDiagram()->getDesign()->getVendorExtensions()->append(adhocGroup);
        }

        foreach (HierarchicalPortItem* adhocItem, missingAdHocPortItems_)
        {
            getColumn()->addItem(adhocItem);

            QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> adhocPositionData = adhocItem->getDataGroup();
            adhocPositionData->setAttribute("x", QString::number(adhocItem->scenePos().x()));
            adhocPositionData->setAttribute("y", QString::number(adhocItem->scenePos().y()));
            adhocItem->setDataGroup(adhocPositionData);

            adhocGroup->addToGroup(adhocPositionData);
        }
    }

}; // end of 'namespace AL_UI'