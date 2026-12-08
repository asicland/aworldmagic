//-----------------------------------------------------------------------------
// File: BusDefinitionParameterReferenceTree.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (BusDefinitionEditorEx2)
// Description:
// Tree widget for displaying references to a parameter within a bus definition.
//-----------------------------------------------------------------------------

#pragma once

// Changed: 04.09.2026 — moc units do not use PCH; pull Qt/AWM types before base headers.
#include <UI/BuildOptionsH.h>

#include <UI/Editor/ComponentEditor/parameterReferenceTree/ParameterReferenceTree.h>
#include <UI/Editor/ComponentEditor/referenceCounter/ParameterReferenceCounter.h>

namespace AL_UI_BUSDEF_EDITOR
{

//-----------------------------------------------------------------------------
//! Tree widget for displaying references to a parameter within a bus definition.
//-----------------------------------------------------------------------------
// Changed: 11.09.2026 — AL_UI_EXPORT so Linux CONFIG+=plugin exports Q_OBJECT vtable.
class AL_UI_EXPORT BusDefinitionParameterReferenceTree : public AL_UI::ParameterReferenceTree
{
    Q_OBJECT

public:

    /*!
     * The constructor.
     * Added: 04.09.2026
     *
     * @param [in] busDef               The bus definition whose references to display.
     * @param [in] expressionFormatter  Formatter for expressions.
     * @param [in] referenceCounter     Calculator for parameter references.
     * @param [in] parent               The parent widget.
     */
    BusDefinitionParameterReferenceTree(
        QSharedPointer<AL_IPXACTModels::BusDefinition> busDef,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        QSharedPointer<AL_UI::ParameterReferenceCounter> referenceCounter,
        QWidget* parent = nullptr);

    virtual ~BusDefinitionParameterReferenceTree() = default;

    BusDefinitionParameterReferenceTree(BusDefinitionParameterReferenceTree& other) = delete;
    BusDefinitionParameterReferenceTree& operator=(BusDefinitionParameterReferenceTree& other) = delete;

private:

    /*!
     * Setup the reference tree.
     * Added: 04.09.2026
     */
    void setupTree() override;

    /*!
     * Get the parameter reference calculator.
     * Added: 04.09.2026
     */
    QSharedPointer<AL_UI::ParameterReferenceCounter> getReferenceCounter() const override;

    //! The parameter reference counter to use. Added: 04.09.2026
    QSharedPointer<AL_UI::ParameterReferenceCounter> referenceCounter_;

    //! The bus definition containing the referenced parameter. Added: 04.09.2026
    QSharedPointer<AL_IPXACTModels::BusDefinition> busDef_;
};

} // namespace AL_UI_BUSDEF_EDITOR

