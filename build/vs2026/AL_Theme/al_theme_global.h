#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(AL_THEME_LIB)
#  define AL_THEME_EXPORT Q_DECL_EXPORT
# else
#  define AL_THEME_EXPORT Q_DECL_IMPORT
# endif
#else
# define AL_THEME_EXPORT
#endif
