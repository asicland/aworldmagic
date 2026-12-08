#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(AL_BEHAVIOR_LIB)
#  define AL_BEHAVIOR_EXPORT Q_DECL_EXPORT
# else
#  define AL_BEHAVIOR_EXPORT Q_DECL_IMPORT
# endif
#else
# define AL_BEHAVIOR_EXPORT
#endif
