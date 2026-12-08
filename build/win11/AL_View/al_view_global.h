#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(AL_VIEW_LIB)
#  define AL_VIEW_EXPORT Q_DECL_EXPORT
# else
#  define AL_VIEW_EXPORT Q_DECL_IMPORT
# endif
#else
# define AL_VIEW_EXPORT
#endif
