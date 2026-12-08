#pragma once

#ifdef _DEBUG
/*
need not to define 'QT_NO_DEBUG'  because QT alreayd define this macro when Release-Mode
*/
//#define AWM_TEST_RELEASE_MODE_ON_DEBUG
#ifdef AWM_TEST_RELEASE_MODE_ON_DEBUG
#define QT_NO_DEBUG   //Q_ASSERT Disable,   
#endif
#endif

#include <stdexcept>
#include <memory>
#include <functional>
#include <algorithm>
#include <atomic>
#include <tcl.h>
#include <cassert>


#include <Global/OS/BuildOptions.h>
#include <Global/Platform/BuildOptions.h>

#include <AwmQT/BuildOptions.h>

#ifdef _WIN32
#include <QtZlib/zlib.h>
#else
#include <zlib.h>
#endif

#define __AL_AWM_MODIFY__

#define __AL_AWM_SIMULATION_TESTCASE_BUILD_MIN_VERSION       0x01020000
#define __AL_AWM_SIMULATION_MAKE_TESTBENCH_BUILD_MIN_VERSION __AL_AWM_SIMULATION_TESTCASE_BUILD_MIN_VERSION
#define __AL_AWM_SIMULATION_TESTCASE_REGRESSIOND_MIN_VERSION __AL_AWM_SIMULATION_TESTCASE_BUILD_MIN_VERSION




