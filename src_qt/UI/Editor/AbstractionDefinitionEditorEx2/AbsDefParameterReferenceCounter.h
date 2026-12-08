//-----------------------------------------------------------------------------
// File: AbsDefParameterReferenceCounter.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Description:
// Calculates references to abstraction definition parameters (compile-only Ex2).
//-----------------------------------------------------------------------------

#pragma once

// Changed: 04.09.2026 — moc units do not use PCH; pull Qt/AWM types before base headers.
#include <UI/BuildOptionsH.h>

#include <UI/Editor/ComponentEditor/referenceCounter/ParameterReferenceCounter.h>

namespace AL_UI_ABSDEF_EDITOR
{

//-----------------------------------------------------------------------------
//! Calculates the amount of references made to abstraction definition parameters.
//-----------------------------------------------------------------------------
// Changed: 11.09.2026 — AL_UI_EXPORT so Linux CONFIG+=plugin exports Q_OBJECT vtable.
class AL_UI_EXPORT AbsDefParameterReferenceCounter : public AL_UI::ParameterReferenceCounter
{
    Q_OBJECT

public:

    /*!
     * The constructor.
     * Added: 04.09.2026
     *
     * @param [in] parameterFinder The parameter finder to use.
     * @param [in] absDef          The abstraction definition whose parameter usage is calculated.
     */
    AbsDefParameterReferenceCounter(QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef);

    AbsDefParameterReferenceCounter(AbsDefParameterReferenceCounter const& other) = delete;
    AbsDefParameterReferenceCounter& operator=(AbsDefParameterReferenceCounter const& other) = delete;

    virtual ~AbsDefParameterReferenceCounter() = default;

    /*!
     * Set a new abstraction definition.
     * Added: 04.09.2026
     */
    void setAbstractionDefinition(QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef);

    /*!
     * Count references to abs def parameters in wire ports.
     * Added: 04.09.2026
     */
    int countReferencesInWirePorts(QString const& parameterID);

    /*!
     * Count references to abs def parameters in transactional ports.
     * Added: 04.09.2026
     */
    int countReferencesInTransactionalPorts(QString const& parameterID);

    /*!
     * Count references in a single wire abstraction.
     * Added: 04.09.2026
     */
    int countReferencesInWirePort(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::WireAbstraction> wirePort);

    /*!
     * Count references in a single transactional abstraction.
     * Added: 04.09.2026
     */
    int countReferencesInTransactionalPort(QString const& parameterID,
        QSharedPointer<AL_IPXACTModels::TransactionalAbstraction> transactional);

public slots:

    /*!
     * Recalculate references made to the selected parameters.
     * Added: 04.09.2026
     */
    virtual void recalculateReferencesToParameters(QVector<QString> const& parameterList,
        AL_KactusAPI::AbstractParameterInterface* parameterInterface) override;

private:

    //! The current abstraction definition in use. Added: 04.09.2026
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef_;
};

} // namespace AL_UI_ABSDEF_EDITOR

