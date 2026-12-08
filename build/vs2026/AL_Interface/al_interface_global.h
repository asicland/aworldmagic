#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(AL_INTERFACE_LIB)
#  define AL_INTERFACE_EXPORT Q_DECL_EXPORT
# else
#  define AL_INTERFACE_EXPORT Q_DECL_IMPORT
# endif
#else
# define AL_INTERFACE_EXPORT
#endif
