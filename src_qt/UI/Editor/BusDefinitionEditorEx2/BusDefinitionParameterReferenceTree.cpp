#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: BusDefinitionParameterReferenceTree.cpp
//-----------------------------------------------------------------------------
// Project: AWorldMagic (BusDefinitionEditorEx2)
// Description:
// Tree widget for displaying references to a parameter within a bus definition.
//-----------------------------------------------------------------------------

#include "BusDefinitionParameterReferenceTree.h"

namespace AL_UI_BUSDEF_EDITOR
{

//-----
// Function: BusDefinitionParameterReferenceTree::BusDefinitionParameterReferenceTree()
// Date: 04.09.2026
// AWM ParameterReferenceTree / ParameterReferenceCounter port for Ex2.
//-----
BusDefinitionParameterReferenceTree::BusDefinitionParameterReferenceTree(
    QSharedPointer<AL_IPXACTModels::BusDefinition> busDef,
    QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
    QSharedPointer<AL_UI::ParameterReferenceCounter> referenceCounter,
    QWidget* parent):
AL_UI::ParameterReferenceTree(expressionFormatter, parent),
busDef_(busDef),
referenceCounter_(referenceCounter)
{
}

//-----
// Function: BusDefinitionParameterReferenceTree::setupTree()
// Date: 04.09.2026
//-----
void BusDefinitionParameterReferenceTree::setupTree()
{
    if (!busDef_)
    {
        createTopItem("Bus definition does not exist.");
        return;
    }

    if (referenceCounter_->countReferencesInParameters(getTargetID(), busDef_->getParameters()) > 0)
    {
        QTreeWidgetItem* topParametersItem = createTopItem("Parameters");
        createParameterReferences(busDef_->getParameters(), topParametersItem);
    }

    if (topLevelItemCount() == 0)
    {
        createTopItem("No references found.");
    }
}

//-----
// Function: BusDefinitionParameterReferenceTree::getReferenceCounter()
// Date: 04.09.2026
//-----
QSharedPointer<AL_UI::ParameterReferenceCounter> BusDefinitionParameterReferenceTree::getReferenceCounter() const
{
    return referenceCounter_;
}

} // namespace AL_UI_BUSDEF_EDITOR
