//-----------------------------------------------------------------------------
// File: AbstractionDefinitionEditor.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Description:
// Editor for an Abstraction Definition document (Ex2 / AL_UI_ABSDEF_EDITOR).
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

#include <UI/Widgets/TabDocument/TabDocument.h>
#include <UI/Editor/AbstractionDefinitionEditorEx2/AbsDefGroup.h>

namespace AL_UI_ABSDEF_EDITOR
{

//-----------------------------------------------------------------------------
//! Tab document editor for an Abstraction Definition only (Ex2).
//-----------------------------------------------------------------------------
class AL_UI_EXPORT AbstractionDefinitionEditor : public AL_UI::TabDocument
{
    Q_OBJECT

public:

    /*!
     * The constructor.
     * Added: 04.09.2026
     *
     * Stores LibraryInterface on this editor because AWM TabDocument has no
     * getLibHandler() / libHandler ctor argument. No Document::Revision parameter.
     *
     * @param [in] parent     The owner of this widget.
     * @param [in] libHandler The instance that manages library.
     * @param [in] absDef     The abstraction definition to edit.
     */
    AbstractionDefinitionEditor(QWidget* parent, AL_KactusAPI::LibraryInterface* libHandler,
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef);

    //! The destructor.
    ~AbstractionDefinitionEditor() override = default;

    AbstractionDefinitionEditor(const AbstractionDefinitionEditor& other) = delete;
    AbstractionDefinitionEditor& operator=(const AbstractionDefinitionEditor& other) = delete;

    /*!
     * Get the VLNV that can be used to identify the document.
     * Added: 04.09.2026
     */
    VLNV getIdentifyingVLNV() const override;

    void refresh() override;
    void setProtection(bool locked) override;
    VLNV getDocumentVLNV() const override;

    /*!
     * Absolute path of this abstraction definition XML.
     * Added: 19.10.2026
     *
     * @return Library path of the identifying VLNV, or empty.
     */
    QString DocumentXmlPath() const override;

    /*!
     * Sets the edited abstraction definition.
     * Added: 04.09.2026
     *
     * @param [in] absDef The abstraction definition to set. Must not be NULL.
     */
    void setAbsDef(QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef);

    /*!
     * Focus the logical port row in the wire ports table.
     * Added: 04.09.2026
     *
     * @param [in] logicalPortName Logical port name to select.
     */
    void FocusLogicalPort(QString const& logicalPortName);

protected:

    virtual void showEvent(QShowEvent* event);

private:

    void setupLayout();

    /*!
     * Create interface for accessing port abstractions.
     * Added: 04.09.2026
     */
    AL_KactusAPI::PortAbstractionInterface* createPortAbstractionInterface();

    //! The instance that handles the library. Added: 04.09.2026
    AL_KactusAPI::LibraryInterface* libHandler_ = nullptr;

    //! The original abstraction definition to use when saving. Added: 04.09.2026
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef_ = nullptr;

    //! Group containing elements to edit abstraction definition. Added: 04.09.2026
    AbsDefGroup absDefGroup_;

    //! Parser for expressions in definitions. Added: 04.09.2026
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_ = nullptr;

    //! Validator for abstraction definition. Added: 04.09.2026
    QSharedPointer<AL_KactusAPI::Validator::AbstractionDefinitionValidator> absDefinitionValidator_ = nullptr;

signals:

    void portRemoved(QString const& portName, General::InterfaceMode const mode);

public slots:

    virtual bool validate(QVector<QString>& errorList);
    virtual bool save();
    virtual bool saveAs();
};

} // namespace AL_UI_ABSDEF_EDITOR

