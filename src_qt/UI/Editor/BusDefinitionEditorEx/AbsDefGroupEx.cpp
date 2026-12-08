#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AbsDefGroupEx.cpp
//-----------------------------------------------------------------------------
// Project: AWM
// Author: P.H.G
// Date: 19.06.2024
//
// Description:
// Editor for the logical ports of an abstraction definition.
//-----------------------------------------------------------------------------

#include "AbstractionDefinitionPortsSortFilterEx.h"
#include "AbstractionPortsModelEx.h"
#include "LogicalPortColumns.h"

#include "AbsDefGroupEx.h"

namespace AL_UI
{


    //-----------------------------------------------------------------------------
    // Function: AbsDefGroupEx::AbsDefGroupEx()
    //-----------------------------------------------------------------------------
    AbsDefGroupEx::AbsDefGroupEx(AL_KactusAPI::LibraryInterface* libraryHandler,
                                 AL_KactusAPI::PortAbstractionInterface* portInterface,
                                 AL_KactusAPI::PortAbstractionInterface* extendInterface,
                                 QWidget *parent):
        QWidget(parent),
        portTabs_(this),
        portInterface_(portInterface),
        extendInterface_(extendInterface),
        portModel_(new AbstractionPortsModelEx(libraryHandler, portInterface, extendInterface, this)),
        wirePortsEditor_(new AbstractionPortsEditorEx(libraryHandler, portInterface, portModel_, LogicalPortColumns::AbstractionType::WIRE, &portTabs_)),
        libraryHandler_(libraryHandler)
    {
        portTabs_.addTab(wirePortsEditor_, QStringLiteral("Wire ports"));

        connect(wirePortsEditor_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
        connect(wirePortsEditor_, SIGNAL(noticeMessage(const QString&)),
            this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);
        connect(wirePortsEditor_, SIGNAL(errorMessage(const QString&)),
            this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);
        connect(wirePortsEditor_, SIGNAL(portRemoved(const QString&, const General::InterfaceMode)),
            this, SIGNAL(portRemoved(const QString&, const General::InterfaceMode)), Qt::UniqueConnection);

	    setupLayout();
    }

    //-----------------------------------------------------------------------------
    // Function: AbsDefGroupEx::save()
    //-----------------------------------------------------------------------------
    void AbsDefGroupEx::save()
    {
        wirePortsEditor_->commitOpenEditors();
        portInterface_->save();
    }

    //-----------------------------------------------------------------------------
    // Function: AbsDefGroupEx::setAbsDef()
    //-----------------------------------------------------------------------------
    void AbsDefGroupEx::setAbsDef(QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef)
    {
        abstraction_ = absDef;

        portInterface_->setAbsDef(abstraction_);

        if (absDef->getExtends().isValid())
        {
            extendInterface_->setAbsDef(getExtendedAbstraction());
        }
        else
        {
            extendInterface_->setAbsDef(QSharedPointer<const AL_IPXACTModels::AbstractionDefinition>());
        }

        wirePortsEditor_->resetPortModel();

        auto busDefinition = libraryHandler_->getModel<AL_IPXACTModels::BusDefinition>(absDef->getBusType());

        wirePortsEditor_->setBusDef(busDefinition);

        portTabs_.setCurrentWidget(wirePortsEditor_);

        if (absDef->getExtends().isValid())
        {
            setupExtendedAbstraction();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbsDefGroupEx::setBusDef()
    //-----------------------------------------------------------------------------
    void AbsDefGroupEx::setBusDef(QSharedPointer<AL_IPXACTModels::BusDefinition> busDefinition)
    {
        wirePortsEditor_->setBusDef(busDefinition);
    }

    //-----------------------------------------------------------------------------
    // Function: AbsDefGroupEx::FocusLogicalPort()
    // Date: 05.06.2026
    //-----------------------------------------------------------------------------
    void AbsDefGroupEx::FocusLogicalPort(QString const& logicalPortName)
    {
#ifdef __AL_AWM_MODIFY__
        portTabs_.setCurrentWidget(wirePortsEditor_);
        wirePortsEditor_->FocusLogicalPort(logicalPortName);
#endif
    }

    //-----------------------------------------------------------------------------
    // Function: AbsDefGroupEx::setupExtendedAbstraction()
    //-----------------------------------------------------------------------------
    void AbsDefGroupEx::setupExtendedAbstraction()
    {
        QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> extendedAbstraction = getExtendedAbstraction();
        extendInterface_->setAbsDef(extendedAbstraction);

        if (extendedAbstraction &&
            extendedAbstraction->getLogicalPorts() &&
            !extendedAbstraction->getLogicalPorts()->isEmpty())
        {
            extendSignals(extendedAbstraction);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbsDefGroupEx::getExtendedAbstraction()
    //-----------------------------------------------------------------------------
    QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> AbsDefGroupEx::getExtendedAbstraction() const
    {
        VLNV extendedVLNV = abstraction_->getExtends();
        if (extendedVLNV.isValid() && extendedVLNV.getType() == VLNV::ABSTRACTIONDEFINITION)
        {
            QSharedPointer<const AL_IPXACTModels::Document> extendedDocument = libraryHandler_->getModelReadOnly(extendedVLNV);
            if (extendedDocument)
            {
                QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> extendAbstraction =
                    extendedDocument.dynamicCast<const AL_IPXACTModels::AbstractionDefinition>();
                if (extendAbstraction)
                {
                    return extendAbstraction;
                }
            }
        }

        return QSharedPointer<const AL_IPXACTModels::AbstractionDefinition>();
    }

    //-----------------------------------------------------------------------------
    // Function: AbsDefGroupEx::extendSignals()
    //-----------------------------------------------------------------------------
    void AbsDefGroupEx::extendSignals(QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> /*extendAbstraction*/)
    {
        portModel_->setExtendedPorts();
    }

    //-----------------------------------------------------------------------------
    // Function: AbsDefGroupEx::setupLayout()
    //-----------------------------------------------------------------------------
    void AbsDefGroupEx::setupLayout()
    {
        QGridLayout* topLayout = new QGridLayout(this);
        topLayout->addWidget(&portTabs_, 0, 0, 1, 1);

        topLayout->setColumnStretch(0, 1);

        topLayout->setRowStretch(0, 1);
    }

}; // end of 'namespace AL_UI'