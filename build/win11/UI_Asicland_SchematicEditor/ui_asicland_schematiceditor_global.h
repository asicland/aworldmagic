#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(UI_ASICLAND_SCHEMATICEDITOR_LIB)
#  define UI_ASICLAND_SCHEMATICEDITOR_EXPORT Q_DECL_EXPORT
# else
#  define UI_ASICLAND_SCHEMATICEDITOR_EXPORT Q_DECL_IMPORT
# endif
#else
# define UI_ASICLAND_SCHEMATICEDITOR_EXPORT
#endif
