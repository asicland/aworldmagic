#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AbsDefParameterReferenceTree.cpp
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Description:
// Tree widget for parameter references in an abstraction definition (compile-only Ex2).
//-----------------------------------------------------------------------------

#include "AbsDefParameterReferenceTree.h"

namespace AL_UI_ABSDEF_EDITOR
{

//-----
// Function: AbsDefParameterReferenceTree::AbsDefParameterReferenceTree()
// Date: 04.09.2026
// AWM ParameterReferenceTree port; MASTER/SLAVE modes (no Std22 Revision).
//-----
AbsDefParameterReferenceTree::AbsDefParameterReferenceTree(
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef,
    QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
    QSharedPointer<AbsDefParameterReferenceCounter> referenceCounter,
    QWidget* parent):
AL_UI::ParameterReferenceTree(expressionFormatter, parent),
referenceCounter_(referenceCounter),
absDef_(absDef)
{
}

//-----
// Function: AbsDefParameterReferenceTree::setAbsDef()
// Date: 04.09.2026
//-----
void AbsDefParameterReferenceTree::setAbsDef(QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef)
{
    absDef_ = absDef;
}

//-----
// Function: AbsDefParameterReferenceTree::setupTree()
// Date: 04.09.2026
//-----
void AbsDefParameterReferenceTree::setupTree()
{
    if (!absDef_)
    {
        createTopItem("Abstraction definition does not exist.");
        return;
    }

    QString const& targetId = getTargetID();

    if (referenceCounter_->countReferencesInParameters(targetId, absDef_->getParameters()) > 0)
    {
        QTreeWidgetItem* topParametersItem = createTopItem("Parameters");
        createParameterReferences(absDef_->getParameters(), topParametersItem);
    }

    int referencesInWirePorts = referenceCounter_->countReferencesInWirePorts(targetId);
    int referencesInTransactionalPorts = referenceCounter_->countReferencesInTransactionalPorts(targetId);

    if (referencesInWirePorts + referencesInTransactionalPorts > 0 && absDef_->getLogicalPorts())
    {
        auto topPortsItem = createTopItem("Ports");

        if (referencesInWirePorts > 0)
        {
            auto wirePortsItem = createMiddleItem(QStringLiteral("Wires"), topPortsItem);

            for (auto const& portWithWire : *absDef_->getLogicalPorts())
            {
                if (!portWithWire || !portWithWire->hasWire() || !portWithWire->getWire())
                {
                    continue;
                }

                auto wireAbstraction = portWithWire->getWire();
                QTreeWidgetItem* singleWirePortItem = nullptr;

                if (portWithWire->getDefaultValue().contains(targetId))
                {
                    singleWirePortItem = createMiddleItem(portWithWire->getLogicalName(), wirePortsItem);
                    createItem(QStringLiteral("Default value"), portWithWire->getDefaultValue(), singleWirePortItem);
                }

                if (wireAbstraction->hasMode(General::MASTER, QString()) &&
                    wireAbstraction->getMasterPort() &&
                    wireAbstraction->getMasterPort()->getWidth().contains(targetId))
                {
                    if (!singleWirePortItem)
                    {
                        singleWirePortItem = createMiddleItem(portWithWire->getLogicalName(), wirePortsItem);
                    }

                    auto masterItem = createMiddleItem(QStringLiteral("Master"), singleWirePortItem);
                    createItem(QStringLiteral("Width"), wireAbstraction->getMasterPort()->getWidth(), masterItem);
                }

                if (wireAbstraction->hasMode(General::SLAVE, QString()) &&
                    wireAbstraction->getSlavePort() &&
                    wireAbstraction->getSlavePort()->getWidth().contains(targetId))
                {
                    if (!singleWirePortItem)
                    {
                        singleWirePortItem = createMiddleItem(portWithWire->getLogicalName(), wirePortsItem);
                    }

                    auto slaveItem = createMiddleItem(QStringLiteral("Slave"), singleWirePortItem);
                    createItem(QStringLiteral("Width"), wireAbstraction->getSlavePort()->getWidth(), slaveItem);
                }

                if (wireAbstraction->getSystemPorts())
                {
                    for (auto const& systemPort : *wireAbstraction->getSystemPorts())
                    {
                        if (systemPort && systemPort->getWidth().contains(targetId))
                        {
                            if (!singleWirePortItem)
                            {
                                singleWirePortItem = createMiddleItem(portWithWire->getLogicalName(), wirePortsItem);
                            }

                            auto systemItem = createMiddleItem(
                                tr("System (%1)").arg(systemPort->getSystemGroup()), singleWirePortItem);
                            createItem(QStringLiteral("Width"), systemPort->getWidth(), systemItem);
                        }
                    }
                }
            }
        }

        if (referencesInTransactionalPorts > 0)
        {
            auto transactionalPortsItem = createMiddleItem(QStringLiteral("Transactionals"), topPortsItem);

            for (auto const& portWithTransactional : *absDef_->getLogicalPorts())
            {
                if (!portWithTransactional || !portWithTransactional->hasTransactional() ||
                    !portWithTransactional->getTransactional())
                {
                    continue;
                }

                auto transactionalAbstraction = portWithTransactional->getTransactional();
                QTreeWidgetItem* singleTransactionalPortItem = nullptr;

                if (transactionalAbstraction->hasMode(General::MASTER, QString()) &&
                    transactionalAbstraction->getMasterPort() &&
                    transactionalAbstraction->getMasterPort()->getBusWidth().contains(targetId))
                {
                    singleTransactionalPortItem =
                        createMiddleItem(portWithTransactional->getLogicalName(), transactionalPortsItem);

                    auto masterItem = createMiddleItem(QStringLiteral("Master"), singleTransactionalPortItem);
                    createItem(QStringLiteral("Bus width"),
                        transactionalAbstraction->getMasterPort()->getBusWidth(), masterItem);
                }

                if (transactionalAbstraction->hasMode(General::SLAVE, QString()) &&
                    transactionalAbstraction->getSlavePort() &&
                    transactionalAbstraction->getSlavePort()->getBusWidth().contains(targetId))
                {
                    if (!singleTransactionalPortItem)
                    {
                        singleTransactionalPortItem =
                            createMiddleItem(portWithTransactional->getLogicalName(), transactionalPortsItem);
                    }

                    auto slaveItem = createMiddleItem(QStringLiteral("Slave"), singleTransactionalPortItem);
                    createItem(QStringLiteral("Bus width"),
                        transactionalAbstraction->getSlavePort()->getBusWidth(), slaveItem);
                }

                if (transactionalAbstraction->getSystemPorts())
                {
                    for (auto const& systemPort : *transactionalAbstraction->getSystemPorts())
                    {
                        if (systemPort && systemPort->getBusWidth().contains(targetId))
                        {
                            if (!singleTransactionalPortItem)
                            {
                                singleTransactionalPortItem =
                                    createMiddleItem(portWithTransactional->getLogicalName(), transactionalPortsItem);
                            }

                            auto systemItem = createMiddleItem(
                                tr("System (%1)").arg(systemPort->getSystemGroup()), singleTransactionalPortItem);
                            createItem(QStringLiteral("Bus width"), systemPort->getBusWidth(), systemItem);
                        }
                    }
                }
            }
        }
    }

    if (topLevelItemCount() == 0)
    {
        createTopItem("No references found.");
    }
}

//-----
// Function: AbsDefParameterReferenceTree::getReferenceCounter()
// Date: 04.09.2026
//-----
QSharedPointer<AL_UI::ParameterReferenceCounter> AbsDefParameterReferenceTree::getReferenceCounter() const
{
    return referenceCounter_;
}

} // namespace AL_UI_ABSDEF_EDITOR
