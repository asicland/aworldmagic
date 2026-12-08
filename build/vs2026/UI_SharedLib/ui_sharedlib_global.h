#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(UI_SHAREDLIB_LIB)
#  define UI_SHAREDLIB_EXPORT Q_DECL_EXPORT
# else
#  define UI_SHAREDLIB_EXPORT Q_DECL_IMPORT
# endif
#else
# define UI_SHAREDLIB_EXPORT
#endif
