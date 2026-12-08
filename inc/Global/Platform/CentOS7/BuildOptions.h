#pragma once

#include <memory>

#define LINUX_PLATFORM_NAME "centos7"

#ifdef _DEBUG
// Debug macro: prints filename, function name, line number, and message
#define ALOGD(msg) qInfo() << "[ALOGD]" << QFileInfo(__FILE__).fileName() << "|" << __FUNCTION__ << "|" << __LINE__ << "|" << msg
#else
#define ALOGD(...) 
#endif

