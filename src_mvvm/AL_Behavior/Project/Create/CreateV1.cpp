#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/Project/Define.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Project/Create/CreateV1.h>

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
        namespace
        {
            // Max attempts for QDir::rename before absolute QFile::rename fallback. Added: 07.09.2026
            constexpr int kRenameMaxAttempts = 10;
            // Delay between rename retries (AV/indexer lock on Windows). Added: 07.09.2026
            constexpr unsigned long kRenameRetrySleepMs = 500;

            //-----
            // Function: RenameSeedFolder()
            // Date: 07.09.2026
            // Rename V1 seed layout folder with retry and absolute-path fallback.
            // Idempotent when dst already exists and src is gone. Logs exists flags on failure.
            //-----
            bool RenameSeedFolder(QDir& prjRoot, QString const& srcPathName, QString const& dstPathName)
            {
                QString const absSrc = QDir::cleanPath(prjRoot.absoluteFilePath(srcPathName));
                QString const absDst = QDir::cleanPath(prjRoot.absoluteFilePath(dstPathName));

                bool const srcExists = QDir(absSrc).exists();
                bool const dstExists = QDir(absDst).exists();

                // Changed: 07.09.2026 — If a prior attempt already renamed, treat as success.
                if (dstExists && !srcExists)
                {
                    return true;
                }

                if (dstExists && srcExists)
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        _eWorkType,
                        ELogType::Error,
                        QStringLiteral(
                            "Failed to rename %1 -> %2 (destination already exists; source still present). "
                            "absSrc=%3 absDst=%4")
                            .arg(srcPathName, dstPathName, absSrc, absDst));
                    return false;
                }

                for (int attempt = 1; attempt <= kRenameMaxAttempts; ++attempt)
                {
                    if (prjRoot.rename(srcPathName, dstPathName))
                    {
                        return true;
                    }

                    bool const srcStillThere = QDir(absSrc).exists();
                    bool const dstAppeared = QDir(absDst).exists();
                    emit AwmSignal::GetInst()->signalLogWork(
                        _eWorkType,
                        ELogType::Warning,
                        QStringLiteral(
                            "Rename attempt %1/%2 failed: %3 -> %4 "
                            "(srcExists=%5 dstExists=%6) absSrc=%7 absDst=%8")
                            .arg(attempt)
                            .arg(kRenameMaxAttempts)
                            .arg(srcPathName, dstPathName)
                            .arg(srcStillThere ? QStringLiteral("true") : QStringLiteral("false"))
                            .arg(dstAppeared ? QStringLiteral("true") : QStringLiteral("false"))
                            .arg(absSrc, absDst));

                    if (attempt < kRenameMaxAttempts)
                    {
                        QThread::msleep(kRenameRetrySleepMs);
                    }
                }

                // Changed: 07.09.2026 — Absolute-path QFile::rename as last resort (same volume).
                if (QFile::rename(absSrc, absDst))
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        _eWorkType,
                        ELogType::Info,
                        QStringLiteral("Rename fallback succeeded (QFile::rename): %1 -> %2")
                            .arg(srcPathName, dstPathName));
                    return true;
                }

                emit AwmSignal::GetInst()->signalLogWork(
                    _eWorkType,
                    ELogType::Error,
                    QStringLiteral(
                        "Failed to rename %1 -> %2 after %3 attempts and QFile::rename fallback. "
                        "srcExists=%4 dstExists=%5 absSrc=%6 absDst=%7")
                        .arg(srcPathName, dstPathName)
                        .arg(kRenameMaxAttempts)
                        .arg(QDir(absSrc).exists() ? QStringLiteral("true") : QStringLiteral("false"))
                        .arg(QDir(absDst).exists() ? QStringLiteral("true") : QStringLiteral("false"))
                        .arg(absSrc, absDst));
                return false;
            }
        } // namespace

        //-----------------------------------------------------------------------------
        // Function: CreateV1::CreateV1()
        // Changed: 25.08.2026 — Take socName and pass it to Base for V1 folder rename.
        // Changed: 04.09.2026 — Forward optional parentDir from New Project dialog.
        // Changed: 22.09.2026 — Drop template_ca53_awm exclude paths (CA53 removed).
        //-----------------------------------------------------------------------------
        CreateV1::CreateV1(const QString& prjName, const QString& vendor, const QString& version, ECpuType cpuType, const QString& socName, const QString& parentDir)
            : Base(prjName, vendor, version, cpuType, EProjectVersionType::Ver_1,
                
                /*const QStringList& copyExcludeRelativeDirList*/
                QStringList{
                    // Project-root-relative paths skipped when copying template, e.g. QStringLiteral("a/b/aa"),
                    ".cursor",
                    "doc",
                    "template_cm3_awm/filesync",
                    "template_cm3_awm/simulation/output",
                    "template_cm3_awm/synthesis/output",
                }, 
                
                /* const QStringList& copyExcludeRelativeFileList*/
                QStringList{
                    "design_hierarchy.xml",
                    "library_bus.xml",
                    "library_component.xml",
                    "Verdi-Hierarchy-AWM.txt",
                },
                socName,
                parentDir
                )
        {

        }

        //-----------------------------------------------------------------------------
        // Function: CreateV1::ServiceRun()
        // Changed: 25.08.2026 — Rename seed_* folders to {socName}_* (include testcase).
        // Changed: 04.09.2026 — Rename under DestinationProjectPath() (custom parent supported).
        // Changed: 07.09.2026 — Use RenameSeedFolder (retry + abs fallback) for intermittent
        // Windows QDir::rename failures after large template copy.
        //-----------------------------------------------------------------------------
        bool CreateV1::ServiceRun(int threadIndex)
        {
            bool bret;

            bret = Base::ServiceRun(threadIndex);
            if (bret) {

                QString prjPath = this->DestinationProjectPath();
                QDir prjRoot(prjPath);
                const QString seedPrefix = this->V1SeedLayoutPrefix();
                const QString socName = this->SocName();

                if (socName.isEmpty()) {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error,
                        QStringLiteral("SOC name is empty; cannot rename V1 layout folders"));
                    this->ErrorCountInc();
                    return false;
                }

                // Changed: 25.08.2026 — Rename by SOC name; include testcase for Custom/empty seed.
                const QStringList suffixes{
                    QStringLiteral(PROJECT_V1_SUBDIR_AWM),
                    QStringLiteral(PROJECT_V1_SUBDIR_DESIGN),
                    QStringLiteral(PROJECT_V1_SUBDIR_IMPL),
                    QStringLiteral(PROJECT_V1_SUBDIR_SIM),
                    QStringLiteral(PROJECT_V1_SUBDIR_TOOL),
                    QStringLiteral(PROJECT_V1_SUBDIR_TESTCASE),
                };

                for (const QString& suffix : suffixes) {
                    const QString srcPathName = QStringLiteral("%1_%2").arg(seedPrefix, suffix);
                    const QString dstPathName = QStringLiteral("%1_%2").arg(socName, suffix);

                    if (!prjRoot.exists(srcPathName)) {
                        // CM3 V1 seed has no testcase folder; Custom requires all suffixes.
                        if (suffix == QStringLiteral(PROJECT_V1_SUBDIR_TESTCASE)
                            && this->CpuType() != ECpuType::Custom) {
                            continue;
                        }

                        emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error,
                            QStringLiteral("Missing template folder: %1").arg(srcPathName));
                        this->ErrorCountInc();
                        // Changed: 28.08.2026 — Log and fail without Q_ASSERT; missing folder is a recoverable create error.
                        return false;
                    }

                    if (srcPathName == dstPathName) {
                        continue;
                    }

                    // Changed: 07.09.2026 — Retry/fallback rename instead of a single QDir::rename.
                    if (!RenameSeedFolder(prjRoot, srcPathName, dstPathName)) {
                        this->ErrorCountInc();
                        return false;
                    }
                }

            }

            return bret;
        }

        } // end of 'namespace Create'

    } // end of 'namespace Project'
} // end of 'namespace AL_Behavior'
