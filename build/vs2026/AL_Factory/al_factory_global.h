#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(AL_FACTORY_LIB)
#  define AL_FACTORY_EXPORT Q_DECL_EXPORT
# else
#  define AL_FACTORY_EXPORT Q_DECL_IMPORT
# endif
#else
# define AL_FACTORY_EXPORT
#endif
