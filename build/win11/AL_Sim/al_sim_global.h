#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(AL_SIM_LIB)
#  define AL_SIM_EXPORT Q_DECL_EXPORT
# else
#  define AL_SIM_EXPORT Q_DECL_IMPORT
# endif
#else
# define AL_SIM_EXPORT
#endif
