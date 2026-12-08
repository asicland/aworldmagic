#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Project/Create/Create.h>

#include "CommonDef.h"

#define _eWorkType EWorkType::Project_Create

#ifndef _DEBUG
#define ALOGD_REL(msg) qInfo() << "[ALOGD]" << QFileInfo(__FILE__).fileName() << "|" << __FUNCTION__ << "|" << __LINE__ << "|" << msg
#endif

namespace AL_Behavior
{
    namespace Project
    {
        namespace Create
        {
        //-----
        // Function: Create::Create()
        // Changed: 04.09.2026 — Forward optional parentDir from New Project dialog.
        //-----
        Create::Create(const QString& prjName, const QString& vendor, const QString& version, ECpuType cpuType, const QString& parentDir)
            : Base(prjName, vendor, version, cpuType, 
                /*projectVersion*/EProjectVersionType::Ver_0,
                QStringList(),
                QStringList(),
                QString(),
                parentDir
            )
        {
            
        }

        } // end of 'namespace Create'

    } // end of 'namespace Project'
} // end of 'namespace AL_Behavior'
