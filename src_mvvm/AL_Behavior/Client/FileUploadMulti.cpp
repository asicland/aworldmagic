#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>

#include <AL_Behavior/Client/FileUploadMulti.h>
#include <AL_Behavior/Client/Protocol/FileUploader.h>
#include <AL_Sim/Header.h>

namespace
{
    QString NormalizeSha256Hex(const QString& hex)
    {
        return hex.trimmed().toLower();
    }

    QString RemoteHashCachePath(const QString& localPathFileName)
    {
        const QString projectRoot = QDir::cleanPath(AwmProperties::Inst()->Project_Default()->Dir());
        const QString filesyncRoot = QDir::cleanPath(AwmProperties::Inst()->Project_Default_awm()->filesync());
        const QString localClean = QDir::cleanPath(localPathFileName);

        QString relativePath = QDir(projectRoot).relativeFilePath(localClean);
        if (relativePath.startsWith(QLatin1String(".."))) {
            return localClean + QStringLiteral(".remote.hash");
        }

        return QDir(filesyncRoot).filePath(relativePath + QStringLiteral(".remote.hash"));
    }

    bool RemoteHashCacheExists(const QString& cachePath)
    {
        return QFile::exists(cachePath);
    }

    QString ReadRemoteHashCacheHex(const QString& cachePath)
    {
        QFile cacheFile(cachePath);
        if (!cacheFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return QString();
        }

        QTextStream in(&cacheFile);
        return NormalizeSha256Hex(in.readAll());
    }

    bool WriteRemoteHashCacheHex(const QString& cachePath, const QString& hex)
    {
        const QFileInfo cacheInfo(cachePath);
        if (!QDir().mkpath(cacheInfo.absolutePath())) {
            return false;
        }

        QFile cacheFile(cachePath);
        if (!cacheFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
            return false;
        }

        QTextStream out(&cacheFile);
        out << NormalizeSha256Hex(hex);
        return true;
    }

    bool Sha256HexEquals(const QString& a, const QString& b)
    {
        return NormalizeSha256Hex(a) == NormalizeSha256Hex(b);
    }

    QByteArray FileSha256(const QString& path)
    {
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly)) {
            return QByteArray();
        }

        QCryptographicHash hash(QCryptographicHash::Sha256);
        const qint64 bufSize = 64 * 1024;
        char buf[bufSize];
        qint64 n;
        while ((n = f.read(buf, bufSize)) > 0) {
            hash.addData(QByteArrayView(buf, static_cast<qsizetype>(n)));
        }
        return hash.result().toHex();
    }

    //-----
    // Function: Local::FirstKeptWorkType()
    // Date: 20.11.2026
    // Work type for the batch summary logs. Base stores one value for the whole upload.
    //-----
    namespace Local
    {
        EWorkType FirstKeptWorkType(const QList<QSharedPointer<AL_Sim::FileSync::Item>>& fileSyncItemList)
        {
            for (const QSharedPointer<AL_Sim::FileSync::Item>& item : fileSyncItemList)
            {
                if (!item.isNull())
                {
                    return item->GetWorkType();
                }
            }

            Q_ASSERT(false);
            return EWorkType::App;
        }
    }
}


namespace AL_Behavior
{
    namespace Client
    {
        //static QByteArray fileSha256(const QString& path) {
        //    QFile f(path);
        //    if (!f.open(QIODevice::ReadOnly))
        //        return QByteArray();
        //    QCryptographicHash hash(QCryptographicHash::Sha256);
        //    const qint64 bufSize = 64 * 1024;  // 64KB
        //    char buf[bufSize];
        //    qint64 n;
        //    while ((n = f.read(buf, bufSize)) > 0)
        //        hash.addData(QByteArrayView(buf, static_cast<qsizetype>(n)));
        //    return hash.result().toHex();
        //}

		//-----
		// Function: FileUploadMulti::FileUploadMulti()
		// Changed: 30.11.2026 — Forward the loaded tool-server item to Client::Base.
		//-----
		//-----
		// Function: FileUploadMulti::FileUploadMulti()
		// Changed: 20.11.2026 — Also copy SkipHashCache so Force Sync bypasses the hash cache.
		// Changed: 20.11.2026 — Build one uploader per sync item. Paths, work type, and the
		// print flag come from the item. Base keeps the first item's work type for batch logs.
		//-----
		FileUploadMulti::FileUploadMulti(
			const QString& srvAddr, int srvPortNum,
			const QList<QSharedPointer<AL_Sim::FileSync::Item>>& fileSyncItemList,
			QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
			: Base(Local::FirstKeptWorkType(fileSyncItemList), srvAddr, srvPortNum, toolServer)
		{
			for (const QSharedPointer<AL_Sim::FileSync::Item>& item : fileSyncItemList)
			{
				if (item.isNull())
				{
					continue;
				}

				QSharedPointer<Protocol::FileUploader> fileUploader(new Protocol::FileUploader(
					item->GetWorkType(),
					item->GetLocalPathFileName(),
					item->GetRemotePathFileName()));
				_FileUploaderVector.append(fileUploader);
				_IsPrintLog.append(item->IsPrintLog());
				// Skip-cache flag for this file, aligned with the uploader. Added: 20.11.2026
				_SkipHashCache.append(item->SkipHashCache());
				_WorkType.append(item->GetWorkType());
				_IsUpload.append(false);
			}

			Q_ASSERT(!_FileUploaderVector.isEmpty());
			Q_ASSERT(_IsPrintLog.count() == _FileUploaderVector.count());
			Q_ASSERT(_SkipHashCache.count() == _FileUploaderVector.count());
			Q_ASSERT(_WorkType.count() == _FileUploaderVector.count());

			_ParallelWorkerCount = qMin(_FileUploaderVector.count(), this->GetParallelMaxWorkerCount());
			Q_ASSERT(_ParallelWorkerCount > 0);
			_RoundCount = (_FileUploaderVector.count() + _ParallelWorkerCount - 1) / _ParallelWorkerCount;
		}

        int FileUploadMulti::GetParallelWorkerCount() const
        {
            return _ParallelWorkerCount;
        }

        int FileUploadMulti::GetRoundCount() const
        {
            return _RoundCount;
        }

        int FileUploadMulti::GetParallelWorkerCountForRound(int roundIdx) const
        {
            const int maxW = GetParallelWorkerCount();
            const int total = _FileUploaderVector.count();
            const int start = roundIdx * maxW;
            const int remaining = total - start;
            if (remaining <= 0) {
                return 0;
            }
            return qMin(maxW, remaining);
        }

        void FileUploadMulti::ServicePrepare()
        {
            Base::ServicePrepare();

            QStringList msgList;
            msgList.append(QStringLiteral(" "));
            msgList.append(QStringLiteral(" "));
            emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Seperator, msgList);

            msgList.clear();
            msgList.append(QStringLiteral("=================================================="));
            msgList.append(QStringLiteral("File Sync now : %1 file(s).").arg(_FileUploaderVector.count()));
            msgList.append(QStringLiteral("=================================================="));
            emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Info, msgList);
        }

        void FileUploadMulti::ServiceFinished()
        {
            int totalErrors = 0;
            const int n = _IsUpload.size();
            for (int i = 0; i < n; ++i)
                totalErrors += _IsUpload[i] ? 0 : 1;

            QStringList msgList;
            msgList.append(QStringLiteral("======== All File Sync Done ========"));
            msgList.append(QStringLiteral("  Summary: %1 filess), %2 error(s) in total.")
                .arg(n)
                .arg(totalErrors));
            emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Info, msgList);

            msgList.clear();
            msgList.append(QStringLiteral(" "));
            msgList.append(QStringLiteral(" "));
            msgList.append(QStringLiteral(" "));
            emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Seperator, msgList);

            Base::ServiceFinished();
        }

		//-----
		// Function: FileUploadMulti::ServiceOneThread()
		// Changed: 20.11.2026 — A file marked by Force Sync uploads without reading the hash cache.
		// Changed: 20.11.2026 — Per-file print flag and work type come from the sync item at fIdx.
		//-----
		bool FileUploadMulti::ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
        {
            int fIdx = repeatIdx * _ParallelWorkerCount + threadIndex;
            if (fIdx >= _FileUploaderVector.count()) {
                return true;
            }

            QSharedPointer<Protocol::FileUploader> fileUploader = _FileUploaderVector[fIdx];
            const QString localPathFileName = fileUploader->LocalPathFileName();
            const QString localHash = NormalizeSha256Hex(QString::fromLatin1(FileSha256(localPathFileName)));
            const QString cachePath = RemoteHashCachePath(localPathFileName);

            bool bUpload = false;

			auto emitUploadLog = [this, repeatIdx, threadIndex, fIdx, fileUploader, localPathFileName](bool uploadOk) {
				if (!_IsPrintLog.at(fIdx)) {
					return;
				}

				QStringList resultUploadList;
				resultUploadList.append(QStringLiteral("----------------- File Upload (%1, %2)-------------------")
					.arg(repeatIdx)
					.arg(threadIndex));
				resultUploadList.append(QStringLiteral("Remote : ") + fileUploader->RemotePathFileName());
				resultUploadList.append(QStringLiteral("Local : ") + localPathFileName);
				resultUploadList.append(QStringLiteral("Upload Result : %1").arg(uploadOk ? QStringLiteral("Success") : QStringLiteral("Fail")));
				emit AwmSignal::GetInst()->signalLogWorkList(_WorkType.at(fIdx), ELogType::Info, resultUploadList);

#ifdef _DEBUG
                for (const QString& s : resultUploadList) {
                    ALOGD(s);
                }
#endif
            };

			auto emitHashMatchedLog = [this, repeatIdx, threadIndex, fIdx, fileUploader, localPathFileName](bool fromCache) {
				if (!_IsPrintLog.at(fIdx)) {
					return;
				}

				QStringList resultUploadList;
				resultUploadList.append(QStringLiteral("----------------- File Upload (%1, %2)-------------------")
					.arg(repeatIdx)
					.arg(threadIndex));
				resultUploadList.append(QStringLiteral("Remote : ") + fileUploader->RemotePathFileName());
				resultUploadList.append(QStringLiteral("Local : ") + localPathFileName);
				resultUploadList.append(fromCache
					? QStringLiteral("Hash matched (cache)")
					: QStringLiteral("Hash matched"));
				emit AwmSignal::GetInst()->signalLogWorkList(_WorkType.at(fIdx), ELogType::Info, resultUploadList);

#ifdef _DEBUG
                for (const QString& s : resultUploadList) {
                    ALOGD(s);
                }
#endif
            };

            // Changed: 20.11.2026 — Force Sync uploads even when the cached hash matches,
            // then rewrites the cache so the next normal sync can skip an unchanged file.
            if (_SkipHashCache.at(fIdx)) {
                bUpload = fileUploader->Run(wire);
                emitUploadLog(bUpload);
                if (bUpload && !localHash.isEmpty()) {
                    WriteRemoteHashCacheHex(cachePath, localHash);
                }
            }
            else if (!RemoteHashCacheExists(cachePath)) {
                bUpload = fileUploader->Run(wire);
                emitUploadLog(bUpload);
                if (bUpload && !localHash.isEmpty()) {
                    WriteRemoteHashCacheHex(cachePath, localHash);
                }
            }
            else {
                const QString cachedHex = ReadRemoteHashCacheHex(cachePath);
                if (!cachedHex.isEmpty() && !localHash.isEmpty() && Sha256HexEquals(cachedHex, localHash)) {
                    bUpload = true;
                    emitHashMatchedLog(true);
                }
                else {
                    bUpload = fileUploader->Run(wire);
                    emitUploadLog(bUpload);
                    if (bUpload && !localHash.isEmpty()) {
                        WriteRemoteHashCacheHex(cachePath, localHash);
                    }
                }
            }

            _IsUpload[fIdx] = bUpload;

            return bUpload;
        }
    }
}
