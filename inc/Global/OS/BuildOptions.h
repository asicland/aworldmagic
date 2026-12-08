#pragma once

/*
   OS Dfine
*/
#define AWM_OS_WIN     1
#define AWM_OS_LINUX   2

#ifdef _WIN64
#define AWM_OS AWM_OS_WIN
#elif defined WIN32
#define AWM_OS AWM_OS_WIN
#else
#define AWM_OS AWM_OS_LINUX
#endif

#if (AWM_OS==AWM_OS_WIN)
#include <Global/OS/Win/BuildOptions.h>
#elif (AWM_OS==AWM_OS_LINUX)
#include <Global/OS/Linux/BuildOptions.h>
#else
#error "CommOS is not defined"
#endif
