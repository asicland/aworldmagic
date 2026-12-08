//-----------------------------------------------------------------------------
// File: AbsDefParameterReferenceTree.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Description:
// Tree widget for parameter references in an abstraction definition (compile-only Ex2).
//-----------------------------------------------------------------------------

#pragma once

// Changed: 04.09.2026 — moc units do not use PCH; pull Qt/AWM types before base headers.
#include <UI/BuildOptionsH.h>

#include <UI/Editor/ComponentEditor/parameterReferenceTree/ParameterReferenceTree.h>
#include <UI/Editor/ComponentEditor/referenceCounter/ParameterReferenceCounter.h>

#include "AbsDefParameterReferenceCounter.h"

namespace AL_UI_ABSDEF_EDITOR
{

//-----------------------------------------------------------------------------
//! Tree widget for displaying references to a parameter within an abstraction definition.
//-----------------------------------------------------------------------------
// Changed: 11.09.2026 — AL_UI_EXPORT so Linux CONFIG+=plugin exports Q_OBJECT vtable.
class AL_UI_EXPORT AbsDefParameterReferenceTree : public AL_UI::ParameterReferenceTree
{
    Q_OBJECT

public:

    /*!
     * The constructor.
     * Added: 04.09.2026
     *
     * @param [in] absDef               The abstraction definition.
     * @param [in] expressionFormatter  Formatter for expressions.
     * @param [in] referenceCounter     Calculator for parameter references.
     * @param [in] parent               The parent widget.
     */
    AbsDefParameterReferenceTree(
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        QSharedPointer<AbsDefParameterReferenceCounter> referenceCounter,
        QWidget* parent = nullptr);

    virtual ~AbsDefParameterReferenceTree() = default;

    AbsDefParameterReferenceTree(AbsDefParameterReferenceTree const& other) = delete;
    AbsDefParameterReferenceTree& operator=(AbsDefParameterReferenceTree const& other) = delete;

    /*!
     * Set a new abstraction definition.
     * Added: 04.09.2026
     */
    void setAbsDef(QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef);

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
    QSharedPointer<AbsDefParameterReferenceCounter> referenceCounter_;

    //! The abstraction definition containing the referenced parameter. Added: 04.09.2026
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef_;
};

} // namespace AL_UI_ABSDEF_EDITOR

