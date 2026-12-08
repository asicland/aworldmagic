#pragma once


#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Project/Create/Base_prjcr.h>

namespace AL_Behavior
{
    namespace Project
    {
        namespace Create
        {
        class CreateV1 : public Base
        {
        private:

        public:
            // Changed: 25.08.2026 — Accept socName for V1 top-level folder rename.
            // Changed: 04.09.2026 — Optional parentDir for New Project directory selection.
            explicit CreateV1(const QString& prjName, const QString& vendor, const QString& version, ECpuType cpuType, const QString& socName, const QString& parentDir = QString());

        protected:
            bool ServiceRun(int threadIndex) override final;
        };
        } // end of 'namespace Create'
    }
}
