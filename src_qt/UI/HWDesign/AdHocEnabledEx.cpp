//-----------------------------------------------------------------------------
// File: AdHocEnabledEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 27.2.2012
//
// Description:
// Base class for adding ad-hoc support to a derived class.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/AdHocEnabledEx.h>

#include <UI/HWDesign/AdHocItemEx.h>

#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Component/Port.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: AdHocEnabledEx::AdHocEnabledEx()
    //-----------------------------------------------------------------------------
    AdHocEnabledEx::AdHocEnabledEx() :
        component_(),
        portAdHocVisibilities_()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocEnabledEx::setAdHocData()
    //-----------------------------------------------------------------------------
    void AdHocEnabledEx::setAdHocData(QSharedPointer<AL_IPXACTModels::Component> component, QMap<QString, bool> const& portAdHocVisibilities)
    {
        component_ = component;
        portAdHocVisibilities_.clear();

        // Parse port ad-hoc visibilities.
        if (component->hasPorts())
        {
            foreach(QSharedPointer<AL_IPXACTModels::Port> adhocPort, *component->getPorts())
            {
                bool visible = adhocPort->isAdHocVisible();

                if (portAdHocVisibilities.contains(adhocPort->name()))
                {
                    visible = portAdHocVisibilities.value(adhocPort->name());
                }

                portAdHocVisibilities_.insert(adhocPort->name(), visible);
            }
        }

        QMapIterator<QString, bool> visibilityIterator(portAdHocVisibilities);
        while (visibilityIterator.hasNext())
        {
            visibilityIterator.next();

            if (!portAdHocVisibilities_.contains(visibilityIterator.key()))
            {
                portAdHocVisibilities_.insert(visibilityIterator.key(), visibilityIterator.value());
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocEnabledEx::setPortAdHocVisible()
    //-----------------------------------------------------------------------------
    void AdHocEnabledEx::setPortAdHocVisible(QString const& portName, bool visible)
    {
        // Check if the visibility has changed.
        if (portAdHocVisibilities_.value(portName) != visible)
        {
            // Update the value and call onAdHocVisiblityChanged().
            portAdHocVisibilities_.insert(portName, visible);
            onAdHocVisibilityChanged(portName, visible);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocEnabledEx::isPortAdHocVisible()
    //-----------------------------------------------------------------------------
    bool AdHocEnabledEx::isPortAdHocVisible(QString const& portName) const
    {
        return portAdHocVisibilities_.value(portName, false);
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocEnabledEx::onAdHocVisibilityChanged()
    //-----------------------------------------------------------------------------
    void AdHocEnabledEx::onAdHocVisibilityChanged(QString const&, bool)
    {
        // Default implementation is empty.
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocEnabledEx::getPortAdHocVisibilities()
    //-----------------------------------------------------------------------------
    QMap<QString, bool> AdHocEnabledEx::getPortAdHocVisibilities() const
    {
        return portAdHocVisibilities_;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocEnabledEx::getPorts()
    //-----------------------------------------------------------------------------
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > AdHocEnabledEx::getPorts() const
    {
        Q_ASSERT(component_ != 0);
        return component_->getPorts();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocEnabledEx::getDiagramAdHocPort()
    //-----------------------------------------------------------------------------
    HWConnectionEndPointEx* AdHocEnabledEx::getDiagramAdHocPort(QString const&)
    {
        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocEnabledEx::createAdhocItem()
    //-----------------------------------------------------------------------------
    AdHocItemEx* AdHocEnabledEx::createAdhocItem(QString const&)
    {
        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocEnabledEx::changeAdhocVisibility()
    //-----------------------------------------------------------------------------
    void AdHocEnabledEx::changeAdhocVisibility(AdHocItemEx* portItem, bool newVisibility)
    {
        // Check if the visibility has changed.
        if (portAdHocVisibilities_.value(portItem->name()) != newVisibility || portItem->getPort()->isAdHocVisible())
        {
            if (!portAdHocVisibilities_.contains(portItem->name()) || !portItem->getPort()->isAdHocVisible())
            {
                // Update the value and call onAdHocVisiblityChanged().
                portAdHocVisibilities_.insert(portItem->name(), newVisibility);
            }

            if (newVisibility == true)
            {
                showAdhocPort(portItem);
            }
            else
            {
                hideAdhocPort(portItem);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocEnabledEx::showAdhocPort()
    //-----------------------------------------------------------------------------
    void AdHocEnabledEx::showAdhocPort(AdHocItemEx*)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AdHocEnabledEx::hideAdhocPort()
    //-----------------------------------------------------------------------------
    void AdHocEnabledEx::hideAdhocPort(AdHocItemEx*)
    {

    }
}
