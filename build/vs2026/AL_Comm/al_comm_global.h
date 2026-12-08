#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(AL_COMM_LIB)
#  define AL_COMM_EXPORT Q_DECL_EXPORT
# else
#  define AL_COMM_EXPORT Q_DECL_IMPORT
# endif
#else
# define AL_COMM_EXPORT
#endif
