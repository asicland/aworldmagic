#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(UI_EDITOR_LIB)
#  define UI_EDITOR_EXPORT Q_DECL_EXPORT
# else
#  define UI_EDITOR_EXPORT Q_DECL_IMPORT
# endif
#else
# define UI_EDITOR_EXPORT
#endif
