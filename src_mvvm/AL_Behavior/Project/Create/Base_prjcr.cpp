#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Props/Project/Origin.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Project/Create/Base_prjcr.h>

#include "CommonDef.h"

namespace AL_Behavior
{
    namespace Project
    {
        namespace Create
        {
        Base::Base(const QString& prjName, const QString& vendor, const QString& version, 
            ECpuType cpuType, EProjectVersionType eProjectVersionType, 
            const QStringList& copyExcludeRelativeDirList, 
            const QStringList& copyExcludeRelativeFileList,
            const QString& socName,
            const QString& parentDir) :
            _IsFinish(false)
            , _ExpectedThreadCount(0)
            , _ThreadFinishedCount(0)
            , _PrjName(prjName)
            , _Vendor(vendor)
            , _Version(version)
            , _CpuType(cpuType)
            , _eProjectVersionType(eProjectVersionType)
            // Added: 25.08.2026 — Store SOC name for V1 folder rename after copy.
            , _SocName(socName)
            // Added: 04.09.2026 — Optional parent folder from New Project dialog.
            , _ParentDir(parentDir.trimmed())
            , _eWorkType(EWorkType::Project_Create)
            , _ErrorCount(0)
        {
            _DesignTop = QStringLiteral("platform_for_%1").arg(_Vendor);

            for (const QString& rawPath : copyExcludeRelativeDirList) {
                QString normalized = QDir::fromNativeSeparators(rawPath);
                normalized = QDir::cleanPath(normalized);
                normalized.replace(QLatin1Char('\\'), QLatin1Char('/'));
                while (normalized.startsWith(QLatin1Char('/'))) {
                    normalized.remove(0, 1);
                }
                if (!normalized.isEmpty() && normalized != QLatin1String(".")) {
                    _CopyExcludeRelativeDirList.append(normalized);
                }
            }

            for (const QString& rawPath : copyExcludeRelativeFileList) {
                QString normalized = QDir::fromNativeSeparators(rawPath);
                normalized = QDir::cleanPath(normalized);
                normalized.replace(QLatin1Char('\\'), QLatin1Char('/'));
                while (normalized.startsWith(QLatin1Char('/'))) {
                    normalized.remove(0, 1);
                }
                if (!normalized.isEmpty() && normalized != QLatin1String(".")) {
                    _CopyExcludeRelativeFileList.append(normalized);
                }
            }
        }

        QString Base::MapSrcFileToDstPath(const QString& srcPathFileName, const QString& srcPjrPath, const QString& dstPrjPath, const QString& srcProjectDesignPath) const
        {
            QString dstPathFileName = srcPathFileName;
            dstPathFileName.replace(srcPjrPath, dstPrjPath);

            if (srcPathFileName.startsWith(srcProjectDesignPath)) {
                const QString srcVendor = AwmConst::Inst()->ConvertECpuTypeToTemplateVendor(_CpuType);
                const QString srcVersion = AwmConst::Inst()->ConvertECpuTypeToVersion(_CpuType);

                // Changed: 28.08.2026 — Replace vendor/version only under the awm/project-design
                // root, not in V1 layout folder names (e.g. template_cm3_awm). A global replace
                // renamed those folders during copy so CreateV1 could not find seed_* dirs.
                const QString cleanSrcDesignRoot = QDir::cleanPath(srcProjectDesignPath);
                QString relUnderDesignRoot = QDir::cleanPath(srcPathFileName).mid(cleanSrcDesignRoot.length());
                if (relUnderDesignRoot.startsWith(QLatin1Char('/'))) {
                    relUnderDesignRoot = relUnderDesignRoot.mid(1);
                }
                relUnderDesignRoot = QDir::fromNativeSeparators(relUnderDesignRoot);

                QString relDst = relUnderDesignRoot;
                relDst.replace(srcVendor, _Vendor);
                relDst.replace(srcVersion, _Version);

                // Changed: 09.09.2026 — Ver0 awm root equals project root; do not nest under
                // template folder name (was dst/template_cm0/...). Ver1 keeps {dst}/{seed}_awm.
                QString dstDesignRoot;
                if (QDir::cleanPath(srcPjrPath) == cleanSrcDesignRoot) {
                    dstDesignRoot = QDir::cleanPath(dstPrjPath);
                }
                else {
                    dstDesignRoot = QDir(QDir::cleanPath(dstPrjPath))
                        .filePath(QFileInfo(cleanSrcDesignRoot).fileName());
                }
                dstPathFileName = relDst.isEmpty()
                    ? dstDesignRoot
                    : QDir(dstDesignRoot).filePath(relDst);
            }

            return dstPathFileName;
        }

        bool Base::IsCopyExcludedSrcPath(const QString& srcPathFileName, const QString& srcPjrPath) const
        {
            if (_CopyExcludeRelativeDirList.isEmpty() && _CopyExcludeRelativeFileList.isEmpty()) {
                return false;
            }

            const QString srcRoot = QDir::cleanPath(srcPjrPath);
            const QString cleanSrc = QDir::cleanPath(srcPathFileName);

            QString rel = QDir(srcRoot).relativeFilePath(cleanSrc);
            rel = QDir::fromNativeSeparators(QDir::cleanPath(rel));
            rel.replace(QLatin1Char('\\'), QLatin1Char('/'));
            if (rel.isEmpty() || rel == QLatin1String(".") || rel.startsWith(QStringLiteral("../"))) {
                return false;
            }

            for (const QString& excludeFile : _CopyExcludeRelativeFileList) {
                if (rel == excludeFile) {
                    return true;
                }
            }

            for (const QString& exclude : _CopyExcludeRelativeDirList) {
                if (rel == exclude || rel.startsWith(exclude + QLatin1Char('/'))) {
                    return true;
                }
            }

            return false;
        }

        int Base::GetThreadCount()
        {
            return 1;
        }
        
        bool Base::RunSync()
        {
            return false;
        }
        
        bool Base::RunAsync()
        {
            this->ServicePrepare();

            _IsFinish = false;
            _ExpectedThreadCount = GetThreadCount();
            _ThreadFinishedCount = 0;

            for (int i = 0; i < _ExpectedThreadCount; ++i)
            {
                QThread* thread = new QThread();
                QObject* context = new QObject();
                context->moveToThread(thread);
                connect(thread, &QThread::started, context, [this, thread, i]() {
                    Service(i);
                    thread->quit();
                });
                connect(thread, &QThread::finished, context, &QObject::deleteLater);
                connect(thread, &QThread::finished, thread, &QObject::deleteLater);
                connect(thread, &QThread::finished, this, &Base::slotThreadFinished);
                thread->start();
            }
            return true;
        }

        bool Base::Break()
        {
            return false;
        }

        bool Base::Service(int threadIndex)
        {
            return this->ServiceRun(threadIndex);
        }
       
        bool Base::IsFinish()
        {
            return _IsFinish;
        }
        
        void Base::slotThreadFinished()
        {
            _ThreadFinishedCount++;
            if (_ThreadFinishedCount >= _ExpectedThreadCount) {
                _IsFinish = true;
                this->ServiceFinished();
            }
        }

        void Base::ServicePrepare()
        {
            QString cpuName = AwmConst::Inst()->GetECpuTypeToString(_CpuType);

            QStringList msgList;
            msgList.append(QStringLiteral(" "));
            msgList.append(QStringLiteral(" "));
            emit AwmSignal::GetInst()->signalLogWorkList(_eWorkType, ELogType::Seperator, msgList);

            msgList.clear();
            msgList.append(QStringLiteral("=================================================="));
            msgList.append(QStringLiteral("Project Create : %1 %2 %3 %4").arg(_PrjName).arg(_Vendor).arg(_Version).arg(cpuName));
            msgList.append(QStringLiteral("=================================================="));
            emit AwmSignal::GetInst()->signalLogWorkList(_eWorkType, ELogType::Info, msgList);
        }

        void Base::ServiceFinished()
        {
            QStringList msgList;
            msgList.append(QStringLiteral("======== Project Create Done ========"));
            msgList.append(QStringLiteral("  Summary: %2 error(s) in total.")
                .arg(_ErrorCount));
            emit AwmSignal::GetInst()->signalLogWorkList(_eWorkType, ELogType::Info, msgList);

            msgList.clear();
            msgList.append(QStringLiteral(" "));
            msgList.append(QStringLiteral(" "));
            emit AwmSignal::GetInst()->signalLogWorkList(_eWorkType, ELogType::Seperator, msgList);

            // Changed: 11.09.2026 — Persist awm.project.json before CreateDone so Open loads Origin.
            if (_ErrorCount == 0)
            {
                const QString dstPrjPath = DestinationProjectPath();
                const AL_Comm::Props::Project::Origin origin =
                    AL_Comm::Props::Project::Origin::MakeForNewFromSeed(
                        _PrjName, _Vendor, _Version, _eProjectVersionType, _CpuType, _SocName);
                if (!AL_Comm::Props::Project::Origin::Write(dstPrjPath, origin))
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        _eWorkType,
                        ELogType::Warning,
                        QStringLiteral("Failed to write awm.project.json under %1").arg(dstPrjPath));
                }
            }

            emit AwmSignal2::GetInst()->signalProjectCreateDone(
                (_ErrorCount == 0),
                _PrjName,
                _Vendor,
                _Version,
                _eProjectVersionType,
                _CpuType,
                DestinationProjectPath(),
                _SocName);
        }

        //-----
        // Function: Base::DestinationProjectPath()
        // Date: 04.09.2026
        // Resolve create destination: custom parentDir/prjName or AMagic/project/prjName.
        //-----
        QString Base::DestinationProjectPath() const
        {
            if (!_ParentDir.isEmpty())
            {
                return QDir::cleanPath(QDir(_ParentDir).absoluteFilePath(_PrjName));
            }
            return AwmProperties::Inst()->getDir_AMagic_project(_PrjName);
        }

        //-----
        // Function: Base::ServiceRun()
        // Changed: 31.08.2026 — Missing template logs the path and returns false (no Q_ASSERT abort).
        // Changed: 04.09.2026 — Use DestinationProjectPath() so New Project can pick parent folder.
        //-----
        bool Base::ServiceRun(int threadIndex)
        {
            QString srcPjrPath = AwmProperties::Inst()->getDir_AMagic_core_project(_CpuType, _eProjectVersionType);
            QString dstPrjPath = DestinationProjectPath();

            // Changed: 25.08.2026 — Custom seed uses soc_awm (not template_empty_awm).
            QString srcProjectDesignPath = AwmProperties::Inst()->Project_awm(
                _eProjectVersionType, V1SeedLayoutPrefix(), srcPjrPath)->Dir();

            QDir srcDir(srcPjrPath);
            // Changed: 31.08.2026 — Missing template is a recoverable error; do not Q_ASSERT
            // (Linux debug abort). Log the resolved path so the operator can fix data.
            if (srcPjrPath.isEmpty() || !srcDir.exists()) {
                _ErrorCount++;
                emit AwmSignal::GetInst()->signalLogWork(
                    _eWorkType,
                    ELogType::Error,
                    QStringLiteral("Cannot find source template: %1").arg(srcPjrPath));
                return false;
            }

            QDir dstDir(dstPrjPath);
            if (dstDir.exists()) {
                _ErrorCount++;
                emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, "Project name already exists");
                return false;
            }

            int totalFileCount = 0;
            QScopedPointer<QDirIterator> it(new QDirIterator(srcPjrPath, QDir::Files, QDirIterator::Subdirectories));
            while (it->hasNext()) {
                const QString srcPathFileName = it->next();
                if (IsCopyExcludedSrcPath(srcPathFileName, srcPjrPath)) {
                    continue;
                }

#ifdef _DEBUG
                ALOGD(QStringLiteral("%1. %2").arg(totalFileCount).arg(srcPathFileName));
#endif
                totalFileCount++;
            }

            int fileIdx = 0;
            int beforePercent = 0;
            it.reset(new QDirIterator(srcPjrPath, QDir::Files, QDirIterator::Subdirectories));
            while (it->hasNext()) {

                QString srcPathFileName = it->next();
                QString dstPathFileName = MapSrcFileToDstPath(srcPathFileName, srcPjrPath, dstPrjPath, srcProjectDesignPath);

                if (IsCopyExcludedSrcPath(srcPathFileName, srcPjrPath)) {
                    continue;
                }

                ALOGD(QStringLiteral("%1/%2. %3").arg(fileIdx).arg(totalFileCount).arg(srcPathFileName));
                ALOGD(QStringLiteral("%1/%2. %3").arg(fileIdx).arg(totalFileCount).arg(dstPathFileName));


                QString dstDir = QFileInfo(dstPathFileName).absolutePath();
                if (!QDir().mkpath(dstDir)) {
                    QString msg = QStringLiteral("mkdir failed: %1").arg(dstDir);
                    //ALOGD(QStringLiteral("mkdir failed: %1").arg(dstDir));
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, msg);
                    _ErrorCount++;
                }
                else {
                    bool ok = QFile::copy(srcPathFileName, dstPathFileName);
                    if (ok) {

                        if (QFileInfo(dstPathFileName).suffix() == QStringLiteral("xml")) {
                            this->XmlPrcessing1(dstPathFileName);
                        }
                        else if (QFileInfo(dstPathFileName).suffix() == QStringLiteral("v")) {
                            this->XmlPrcessing1(dstPathFileName);
                        }
                        else if (QFileInfo(dstPathFileName).suffix() == QStringLiteral("config")) {
                            this->Processing_config(dstPathFileName);
                        }
                        /*else if (QFileInfo(dstPathFileName).suffix() == QStringLiteral("tcl")) {
                            this->Processing_tcl(dstPathFileName);
                        }*/
                        else if (QFileInfo(dstPathFileName).suffix() == QStringLiteral("f")) {
                            this->Processing_system_rtf_f(dstPathFileName);
                        }
                    }
                    else {

                        QString msg = QStringLiteral("copy failed: %1 -> %2").arg(srcPathFileName).arg(dstPathFileName);
                        //ALOGD(QStringLiteral("copy failed: %1 -> %2").arg(srcPathFileName).arg(dstPathFileName));
                        emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, msg);
                        _ErrorCount++;
                    }
                }

                int percent = 0;
                if (totalFileCount > 0) {
                    percent = qRound(100.0 * (fileIdx + 1) / totalFileCount);
                }
                if (((percent - beforePercent) >= 10)
                    && (percent < 100)) {
                    QString msg = QStringLiteral("%2/%3 [%1%] ").arg(percent).arg(fileIdx).arg(totalFileCount);
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Info, msg);
                    beforePercent = percent;
                }

                fileIdx++;
            }

            int percent = 0;
            if (totalFileCount > 0) {
                percent = qRound(100.0 * (fileIdx + 1) / totalFileCount);
            }
            QString msg = QStringLiteral("%2/%3 [%1%] ").arg(percent).arg(fileIdx).arg(totalFileCount);
            emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Info, msg);

            return (_ErrorCount == 0);
        }

        static const char* ipxactNs = "http://www.accellera.org/XMLSchema/IPXACT/1685-2014";
        void Base::XmlPrcessing(const QString& xmlPathFileName)
        {
            QFile file(xmlPathFileName);
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
                return;

            QDomDocument doc;
            if (!doc.setContent(&file)) {
                file.close();
                return;
            }
            file.close();

            /////////////////////////////////////////
            //Replace <ipxact:vendor>
            {
                QDomNodeList vendors = doc.elementsByTagName(QStringLiteral("ipxact:vendor"));
                if (!vendors.isEmpty()) {
                    QDomElement vendorEl = vendors.at(0).toElement();
                    QString vendorValue = vendorEl.text();

                    //After remove child node,  set up new text
                    while (vendorEl.hasChildNodes())
                        vendorEl.removeChild(vendorEl.firstChild());
                    vendorEl.appendChild(doc.createTextNode(_Vendor));
                }
            }


            /////////////////////////////////////////
            //Replace <ipxact:name>
            {
                QDomNodeList ipxact_names = doc.elementsByTagName(QStringLiteral("ipxact:name"));
                if (!ipxact_names.isEmpty()) {
                    QDomElement ipxact_names_Element = ipxact_names.at(0).toElement();
                    QString name = ipxact_names_Element.text();

                    //After remove child node,  set up new text
                    while (ipxact_names_Element.hasChildNodes())
                        ipxact_names_Element.removeChild(ipxact_names_Element.firstChild());
                    name.replace(AwmConst::Inst()->ConvertECpuTypeToTemplateVendor(_CpuType), _Vendor);
                    ipxact_names_Element.appendChild(doc.createTextNode(name));
                }
            }

            /////////////////////////////////////////
            //Replace <ipxact:instanceName>
            {
                QDomNodeList ipxact_names = doc.elementsByTagName(QStringLiteral("ipxact:name"));
                if (!ipxact_names.isEmpty()) {
                    QDomElement ipxact_names_Element = ipxact_names.at(0).toElement();
                    QString name = ipxact_names_Element.text();

                    //After remove child node,  set up new text
                    while (ipxact_names_Element.hasChildNodes())
                        ipxact_names_Element.removeChild(ipxact_names_Element.firstChild());
                    name.replace(AwmConst::Inst()->ConvertECpuTypeToTemplateVendor(_CpuType), _Vendor);
                    ipxact_names_Element.appendChild(doc.createTextNode(name));
                }
            }


            if (file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
                QTextStream out(&file);
                doc.save(out, 4);   //Each child node is indented by 4 spaces and output.
                file.close();
            }
        }

        void Base::XmlPrcessing1(const QString& xmlPathFileName)
        {
            QString srcVendorName = AwmConst::Inst()->ConvertECpuTypeToTemplateVendor(_CpuType);

            QFile file(xmlPathFileName);
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
                return;
            QString content = QString::fromUtf8(file.readAll());
            file.close();
            content.replace(srcVendorName, _Vendor);
            if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
                return;
            file.write(content.toUtf8());
            file.close();
        }

        void Base::Processing_system_rtf_f(const QString& configPathFileName)
        {
            QFile file(configPathFileName);
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
                return;
            QString content = QString::fromUtf8(file.readAll());
            file.close();

            content.replace(MARK_PROJECT_PATH, AwmProperties::Inst()->getDir_RemoteProject_awm(_eProjectVersionType, V1LayoutPrefix(), _PrjName));
            content.replace(MARK_VENDOR, _Vendor);
            content.replace(MARK_VERSION, _Version);

            if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
                return;
            file.write(content.toUtf8());
            file.close();
        }

        void Base::Processing_config(const QString& configPathFileName)
        {
            QFile file(configPathFileName);
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
                return;
            QString content = QString::fromUtf8(file.readAll());
            file.close();

            content.replace(MARK_PROJECT_PATH, AwmProperties::Inst()->getDir_RemoteProject_awm(_eProjectVersionType, V1LayoutPrefix(), _PrjName));
            content.replace(MARK_DESIGN_TOP, _DesignTop);

            if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
                return;
            file.write(content.toUtf8());
            file.close();
        }

        const QString& Base::PrjName()
        {
            return _PrjName;
        }

        const QString& Base::Vendor()
        {
            return _Vendor;
        }

        //-----------------------------------------------------------------------------
        // Function: Base::SocName()
        // Date: 25.08.2026
        // Returns the SOC name used as the V1 top-level folder prefix.
        //-----------------------------------------------------------------------------
        const QString& Base::SocName() const
        {
            return _SocName;
        }

        //-----------------------------------------------------------------------------
        // Function: Base::V1SeedLayoutPrefix()
        // Date: 25.08.2026
        // Changed: 02.12.2026 — Custom returns "soc". Any other CPU type returns empty
        // so create does not look up removed CM0, CM3, or RISC-V template names.
        //-----------------------------------------------------------------------------
        QString Base::V1SeedLayoutPrefix() const
        {
            if (_CpuType == ECpuType::Custom) {
                return QStringLiteral("soc");
            }
            return QString();
        }

        //-----------------------------------------------------------------------------
        // Function: Base::V1LayoutPrefix()
        // Date: 25.08.2026
        // Destination V1 layout prefix: SOC name when set, otherwise Design Vendor.
        //-----------------------------------------------------------------------------
        QString Base::V1LayoutPrefix() const
        {
            if (_eProjectVersionType == EProjectVersionType::Ver_1 && !_SocName.isEmpty()) {
                return _SocName;
            }
            return _Vendor;
        }

        ECpuType Base::CpuType()
        {
            return _CpuType;
        }

        void Base::ErrorCountInc()
        {
            _ErrorCount++;
        }

        } // end of 'namespace Create'

    } // end of 'namespace Project'

} // end of 'namespace AL_Behavior'

