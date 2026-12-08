//-----------------------------------------------------------------------------
// File: HWConnectionEndPointEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 18.3.2011
//
// Description:
// Interface class for the diagram connection end points.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/HWConnectionEndPointEx.h>

#include <IPXACTModels/generaldeclarations.h>

#include <KactusAPI/KactusColors.h>

#include <UI/Common/DesignDiagramEx.h>
#include <UI/Common/diagramgrid.h>
#include <UI/Common/GraphicsItemLabel.h>

#include <UI/HWDesign/HWComponentItemEx.h>
#include <UI/HWDesign/OffPageConnectorItemEx.h>

#include <QPen>
#include <QFont>
#include <QGraphicsDropShadowEffect>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndpont::HWConnectionEndPointEx()
    //-----------------------------------------------------------------------------
    HWConnectionEndPointEx::HWConnectionEndPointEx(QString const& name, QSharedPointer<AL_IPXACTModels::Component> containingComponent,
        QGraphicsItem* parent, QVector2D const& dir) :
        ConnectionEndpointEx(parent),
        containingComponent_(containingComponent),
        parentComponentItem_(0),
        nameLabel_(new GraphicsItemLabel(name, this)),
        offPageConnector_()
    {
        setDirection(dir);

        QFont font = nameLabel_->font();
        font.setPointSize(8);
        nameLabel_->setFont(font);
        nameLabel_->setFlag(ItemStacksBehindParent);

        setFlag(ItemIsMovable);
        setFlag(ItemIsSelectable);
        setFlag(ItemSendsGeometryChanges);
        setFlag(ItemSendsScenePositionChanges);

        offPageConnector_ = new OffPageConnectorItemEx(this);
        offPageConnector_->setPos(0.0, -GridSize * 3);
        offPageConnector_->setFlag(ItemStacksBehindParent);
        offPageConnector_->setVisible(false);

        if (parent)
        {
            HWComponentItemEx* parentHW = dynamic_cast<HWComponentItemEx*>(parent);
            if (parentHW)
            {
                parentComponentItem_ = parentHW;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndpont::~HWConnectionEndPointEx()
    //-----------------------------------------------------------------------------
    HWConnectionEndPointEx::~HWConnectionEndPointEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPointEx::HWConnectionEndPointEx()
    //-----------------------------------------------------------------------------
    ComponentItemEx* HWConnectionEndPointEx::encompassingComp() const
    {
        return parentComponentItem_;
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPointEx::updateInterface()
    //-----------------------------------------------------------------------------
    void HWConnectionEndPointEx::updateInterface()
    {
        ConnectionEndpointEx::updateInterface();

        General::InterfaceMode mode = getInterfaceMode();

        if (mode == General::MASTER)
        {
            setBrush(QBrush(KactusColors::MASTER_INTERFACE));
        }
        else if (mode == General::SLAVE)
        {
            setBrush(QBrush(KactusColors::SLAVE_INTERFACE));
        }
        else if (mode == General::MIRROREDMASTER)
        {
            setBrush(QBrush(KactusColors::MIRROREDMASTER_INTERFACE));
        }
        else if (mode == General::MIRROREDSLAVE)
        {
            setBrush(QBrush(KactusColors::MIRROREDSLAVE_INTERFACE));
        }
        else if (mode == General::SYSTEM)
        {
            setBrush(QBrush(KactusColors::SYSTEM_INTERFACE));
        }
        else if (mode == General::MIRROREDSYSTEM)
        {
            setBrush(QBrush(KactusColors::MIRROREDSYSTEM_INTERFACE));
        }
        else if (mode == General::MONITOR)
        {
            setBrush(QBrush(KactusColors::MONITOR_INTERFACE));
        }
        else // if undefined
        {
            setBrush(QBrush(KactusColors::INVALID_INTERFACE));
        }

        updateEndPointGraphics();

        nameLabel_->updateLabelGeometry();

        setLabelPosition();

        offPageConnector_->updateInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndpont::getNameLength()
    //-----------------------------------------------------------------------------
    qreal HWConnectionEndPointEx::getNameLength()
    {
        return name().length();
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPointEx::getNameLabel()
    //-----------------------------------------------------------------------------
    GraphicsItemLabel* HWConnectionEndPointEx::getNameLabel() const
    {
        return nameLabel_;
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPointEx::getOwnerComponent()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Component> HWConnectionEndPointEx::getOwnerComponent() const
    {
        return containingComponent_;
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPointEx::getOffPageConnector()
    //-----------------------------------------------------------------------------
    ConnectionEndpointEx* HWConnectionEndPointEx::getOffPageConnector()
    {
        return offPageConnector_;
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPointEx::sceneIsLocked()
    //-----------------------------------------------------------------------------
    bool HWConnectionEndPointEx::sceneIsLocked() const
    {
        DesignDiagramEx* diagram = dynamic_cast<DesignDiagramEx*>(scene());
        if (diagram != 0)
        {
            return true;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPointEx::mouseMoveEvent()
    //-----------------------------------------------------------------------------
    void HWConnectionEndPointEx::mouseMoveEvent(QGraphicsSceneMouseEvent* event)
    {
        if (!sceneIsLocked())
        {
            ConnectionEndpointEx::mouseMoveEvent(event);

            moveItemByMouse();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPointEx::setName()
    //-----------------------------------------------------------------------------
    void HWConnectionEndPointEx::setName(QString const& /*name*/)
    {

    }
}
