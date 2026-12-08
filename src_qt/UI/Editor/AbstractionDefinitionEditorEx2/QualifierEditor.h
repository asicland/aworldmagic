//-----------------------------------------------------------------------------
// File: QualifierEditor.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Description:
// Compile-only stub editor for abstraction definition qualifiers (Ex2).
// Not wired into AbsDefGroup / AbstractionDefinitionEditor.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

#include "QualifierData.h"

namespace AL_UI_ABSDEF_EDITOR
{

//-----------------------------------------------------------------------------
//! Compile-only qualifier editor stub adapted to AWM Qualifier (no Std22 Attribute API).
//-----------------------------------------------------------------------------
// Changed: 11.09.2026 — AL_UI_EXPORT so Linux CONFIG+=plugin exports Q_OBJECT vtable.
class AL_UI_EXPORT QualifierEditor : public QFrame
{
    Q_OBJECT

public:

    /*!
     * The constructor.
     * Added: 04.09.2026
     *
     * AWM Document has no Revision enum; stub takes no standard revision argument.
     *
     * @param [in] parent The owner of this instance.
     */
    explicit QualifierEditor(QWidget* parent);

    virtual ~QualifierEditor() = default;

    QualifierEditor(const QualifierEditor& other) = delete;
    QualifierEditor& operator=(const QualifierEditor& other) = delete;

    /*!
     * Setup the qualifier editor checkboxes from option names.
     * Added: 04.09.2026
     *
     * @param [in] qualifierOptions List of all possible qualifier names.
     */
    void setupEditor(QStringList const& qualifierOptions);

    /*!
     * Set the editor data.
     * Added: 04.09.2026
     *
     * @param [in] activeQualifiers The qualifiers that should be checked.
     * @param [in] attributes       The qualifier attributes to set (stored only).
     */
    void setupEditorData(QStringList const& activeQualifiers, QMap<QString, QString> const& attributes);

    /*!
     * Hide attribute editors (no-op stub; AWM Qualifier has no Std22 attributes).
     * Added: 04.09.2026
     */
    void hideAllAttributes();

    /*!
     * Get the qualifier data from the editor.
     * Added: 04.09.2026
     */
    QualifierData getQualifierData() const;

signals:

    void finishEditing();
    void cancelEditing();

private:

    void setupLayout();

    //! Layout for qualifier checkboxes. Added: 04.09.2026
    QVBoxLayout* qualifierLayout_ = nullptr;

    //! Qualifier name to checkbox. Added: 04.09.2026
    QHash<QString, QCheckBox*> qualifierBoxes_;

    //! Stored attributes (pass-through). Added: 04.09.2026
    QMap<QString, QString> attributes_;
};

} // namespace AL_UI_ABSDEF_EDITOR

