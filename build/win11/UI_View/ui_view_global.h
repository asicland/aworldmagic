#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(UI_VIEW_LIB)
#  define UI_VIEW_EXPORT Q_DECL_EXPORT
# else
#  define UI_VIEW_EXPORT Q_DECL_IMPORT
# endif
#else
# define UI_VIEW_EXPORT
#endif
