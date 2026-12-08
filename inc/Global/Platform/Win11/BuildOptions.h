#pragma once

#define WIN_PLATFORM_NAME "win11"

//#define AWorldMagic_DATA_ROOT "C:/AsicLand/gitdev/al_sw_tools/AWorldMagic/data"

//extern int win_printk(const WCHAR* lpszFormat, ...);

#ifdef _DEBUG
// Debug macro: prints filename, function name, line number, and message
#define ALOGD(msg) qDebug() <<"[ALOGD " << QDateTime::currentDateTime().toString(QStringLiteral("yyyy/MM/dd HH:mm:ss.zzz] ")) << QFileInfo(__FILE__).fileName() << "|" << __FUNCTION__ << "|" << __LINE__ << "|" << msg
#else
#define ALOGD(...) 
#define ALOG_REL(msg) qDebug() <<"[ALOGD " << QDateTime::currentDateTime().toString(QStringLiteral("yyyy/MM/dd HH:mm:ss.zzz] ")) << QFileInfo(__FILE__).fileName() << "|" << __FUNCTION__ << "|" << __LINE__ << "|" << msg
#endif

//#ifdef _DEBUG
//#define al_debug_info(fmt, ...)                                             \
//	win_printk("[al,%s,%s,%d] " fmt "\n", __FILE__,       \
//	       __FUNCTION__, __LINE__, ##__VA_ARGS__)
//
//#else
//#define al_debug_info(fmt, ...)
//
//#endif
