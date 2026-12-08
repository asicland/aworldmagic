#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(AL_MODEL_LIB)
#  define AL_MODEL_EXPORT Q_DECL_EXPORT
# else
#  define AL_MODEL_EXPORT Q_DECL_IMPORT
# endif
#else
# define AL_MODEL_EXPORT
#endif
