#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(AL_VIEWMODEL_LIB)
#  define AL_VIEWMODEL_EXPORT Q_DECL_EXPORT
# else
#  define AL_VIEWMODEL_EXPORT Q_DECL_IMPORT
# endif
#else
# define AL_VIEWMODEL_EXPORT
#endif
