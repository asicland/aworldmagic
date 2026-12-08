#pragma once

#define LINUX_PLATFORM_NAME "ubuntu22"

#ifdef _DEBUG
// Debug macro: prints filename, function name, line number, and message
#define ALOGD(msg) qDebug() << "[ALOGD]" << QFileInfo(__FILE__).fileName() << "|" << __FUNCTION__ << "|" << __LINE__ << "|" << msg
#else
#define ALOGD(...) 
#endif
