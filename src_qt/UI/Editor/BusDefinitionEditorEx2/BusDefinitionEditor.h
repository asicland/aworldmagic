//-----------------------------------------------------------------------------
// File: BusDefinitionEditor.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (BusDefinitionEditorEx2)
// Description:
// Editor for a Bus Definition document (Ex2 / AL_UI_BUSDEF_EDITOR).
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

#include <UI/Widgets/TabDocument/TabDocument.h>
#include <UI/Editor/BusDefinitionEditorEx2/BusDefGroup.h>

namespace AL_UI_BUSDEF_EDITOR
{

//-----------------------------------------------------------------------------
//! Tab document editor for a Bus Definition only (Ex2).
//-----------------------------------------------------------------------------
class AL_UI_EXPORT BusDefinitionEditor : public AL_UI::TabDocument
{
    Q_OBJECT

public:

    /*!
     * The constructor.
     * Added: 04.09.2026
     *
     * Stores LibraryInterface on this editor because AWM TabDocument has no
     * getLibHandler() / libHandler ctor argument.
     *
     * @param [in] parent     The owner of this widget.
     * @param [in] libHandler The instance that manages library.
     * @param [in] busDef     The bus definition to edit.
     */
    BusDefinitionEditor(QWidget* parent, AL_KactusAPI::LibraryInterface* libHandler,
        QSharedPointer<AL_IPXACTModels::BusDefinition> busDef);

    //! The destructor.
    ~BusDefinitionEditor() override = default;

    BusDefinitionEditor(const BusDefinitionEditor& other) = delete;
    BusDefinitionEditor& operator=(const BusDefinitionEditor& other) = delete;

    /*!
     * Get the VLNV that can be used to identify the Bus.
     * Added: 04.09.2026
     */
    VLNV getIdentifyingVLNV() const override;

    void refresh() override;
    void setProtection(bool locked) override;
    VLNV getDocumentVLNV() const override;

    /*!
     * Absolute path of this bus definition XML.
     * Added: 19.10.2026
     *
     * @return Library path of the identifying VLNV, or empty.
     */
    QString DocumentXmlPath() const override;

    /*!
     * Sets the edited bus definition.
     * Added: 04.09.2026
     *
     * @param [in] busDef The bus definition to set. Must not be NULL.
     */
    void setBusDef(QSharedPointer<AL_IPXACTModels::BusDefinition> busDef);

protected:

    virtual void showEvent(QShowEvent* event);

private:

    void setupLayout();

    //! The instance that handles the library. Added: 04.09.2026
    AL_KactusAPI::LibraryInterface* libHandler_ = nullptr;

    //! The original bus definition to use when saving. Added: 04.09.2026
    QSharedPointer<AL_IPXACTModels::BusDefinition> busDef_ = nullptr;

    //! Group containing elements to edit bus definition. Added: 04.09.2026
    BusDefGroup busDefGroup_;

    //! Parser for expressions in definitions. Added: 04.09.2026
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_ = nullptr;

    //! Validator for bus definition. Added: 04.09.2026
    QSharedPointer<AL_KactusAPI::Validator::BusDefinitionValidator> busDefinitionValidator_ = nullptr;

signals:

    void portRemoved(QString const& portName, General::InterfaceMode const mode);

public slots:

    virtual bool validate(QVector<QString>& errorList);
    virtual bool save();
    virtual bool saveAs();
};

} // namespace AL_UI_BUSDEF_EDITOR

