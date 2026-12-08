#pragma once


#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Project/Create/Base_prjcr.h>

namespace AL_Behavior
{
    namespace Project
    {
        namespace Create
        {
        class Create : public Base
        {
        private:

        public:
            explicit Create(const QString& prjName, const QString& vendor, const QString& version, ECpuType cpuType, const QString& parentDir = QString());

        protected:
        };
        } // end of 'namespace Create'
    }
}
