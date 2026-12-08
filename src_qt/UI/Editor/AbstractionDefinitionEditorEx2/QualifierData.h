//-----------------------------------------------------------------------------
// File: QualifierData.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Description:
// Data structure containing Abstraction Definition qualifier data (compile-only Ex2).
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI_ABSDEF_EDITOR
{

//-----------------------------------------------------------------------------
//! Data structure containing Abstraction Definition qualifier data.
//-----------------------------------------------------------------------------
struct QualifierData
{
    //! The currently set qualifiers. Added: 04.09.2026
    QStringList activeQualifiers_;

    //! The set qualifier attributes. Added: 04.09.2026
    QMap<QString, QString> attributes_;
};

} // namespace AL_UI_ABSDEF_EDITOR

Q_DECLARE_METATYPE(AL_UI_ABSDEF_EDITOR::QualifierData)

