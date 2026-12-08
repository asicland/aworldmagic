#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(AL_MAINWINDOW_LIB)
#  define AL_MAINWINDOW_EXPORT Q_DECL_EXPORT
# else
#  define AL_MAINWINDOW_EXPORT Q_DECL_IMPORT
# endif
#else
# define AL_MAINWINDOW_EXPORT
#endif
