#pragma once

/*
   Platform Dfine
*/
#define AWM_PLATFORM_WIN11    1011
#define AWM_PLATFORM_CENTOS7  2007
#define AWM_PLATFORM_ROCKY8   2008
#define AWM_PLATFORM_UBUNTU22 2122

#if (AWM_OS==AWM_OS_WIN)
#define AWM_PLATFORM AWM_PLATFORM_WIN11

#elif (AWM_OS == AWM_OS_LINUX)

#ifdef LINUX_PLATFORM_CENTOS7
#define AWM_PLATFORM AWM_PLATFORM_CENTOS7

#elif defined(LINUX_PLATFORM_ROCKY8)
#define AWM_PLATFORM AWM_PLATFORM_ROCKY8

#elif defined(LINUX_PLATFORM_UBUNTU22)
#define AWM_PLATFORM AWM_PLATFORM_UBUNTU22

#else
#error "ERROR : not defined LINUX_PLATFORM_XXXX in BaseLayOut.pro"
#endif

#endif


#if (AWM_PLATFORM==AWM_PLATFORM_WIN11)
#include <Global/Platform/Win11/BuildOptions.h>
#elif (AWM_PLATFORM==AWM_PLATFORM_CENTOS7)
#include <Global/Platform/CentOS7/BuildOptions.h>
#elif (AWM_PLATFORM==AWM_PLATFORM_ROCKY8)
#include <Global/Platform/Rocky8/BuildOptions.h>
#elif (AWM_PLATFORM==AWM_PLATFORM_UBUNTU22)
#include <Global/Platform/Ubuntu22/BuildOptions.h>
#else
#error "AWM_PLATFORM is not defined"
#endif
