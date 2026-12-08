#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
    namespace Project
    {
        namespace Create
        {
        class Base : public AL_Interface::BehaviorProject
        {
            Q_OBJECT

        private:
            bool _IsFinish;
            int _ExpectedThreadCount;
            int _ThreadFinishedCount;

        private:
            QString _PrjName;
            QString _Vendor;
            QString _Version;
            ECpuType _CpuType;
            EProjectVersionType _eProjectVersionType;
            //! V1 top-level folder prefix ({socName}_awm, ...). Empty for Ver0. Added: 25.08.2026
            QString _SocName;
            //! Parent folder for the new project; empty uses getDir_AMagic_project(). Added: 04.09.2026
            QString _ParentDir;
            QString _DesignTop;
            EWorkType _eWorkType;
            int _ErrorCount;
            QStringList _CopyExcludeRelativeDirList;
            QStringList _CopyExcludeRelativeFileList;

        protected:
            explicit Base(const QString& prjName, const QString& vendor, const QString& version, 
                         ECpuType cpuType, 
                         EProjectVersionType eProjectVersionType, 
                         const QStringList& copyExcludeRelativeDirList,
                         const QStringList& copyExcludeRelativeFileList,
                         const QString& socName = QString(),
                         const QString& parentDir = QString());

        public:
            bool RunSync() override;
            bool RunAsync() override;
            bool IsFinish() override final;
            bool Break() override;

        protected:
            virtual void ServicePrepare();
            virtual bool ServiceRun(int threadIndex);
            virtual void ServiceFinished();

            virtual int GetThreadCount();

        protected:
            const QString& PrjName();
            const QString& Vendor();
            //! Returns SOC name used as V1 layout folder prefix. Added: 25.08.2026
            const QString& SocName() const;
            ECpuType CpuType();
            void ErrorCountInc();

            /*!
             * Absolute destination project directory (parentDir/prjName or AMagic/project/prjName).
             * Added: 04.09.2026
             */
            QString DestinationProjectPath() const;

            /*!
             * Seed folder prefix under the template project root for V1 layouts
             * (e.g. template_cm3 or soc for Custom). Added: 25.08.2026
             */
            QString V1SeedLayoutPrefix() const;

            /*!
             * Destination V1 layout folder prefix ({socName}_awm). Added: 25.08.2026
             */
            QString V1LayoutPrefix() const;

        private:
            QString MapSrcFileToDstPath(const QString& srcPathFileName, const QString& srcPjrPath, const QString& dstPrjPath, const QString& srcProjectDesignPath) const;
            bool IsCopyExcludedSrcPath(const QString& srcPathFileName, const QString& srcPjrPath) const;

            void XmlPrcessing(const QString& xmlPathFileName);
            void XmlPrcessing1(const QString& xmlPathFileName);

            void Processing_system_rtf_f(const QString& xmlPathFileName);
            void Processing_config(const QString& xmlPathFileName);

        private:
            bool Service(int threadIndex);

        private slots:
            void slotThreadFinished();
        };
        } // end of 'namespace Create'
    } // end of 'namespace Project'
} // end of 'namespace AL_Behavior'

