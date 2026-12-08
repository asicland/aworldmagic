#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Validation/Library/Copy.h>
#include <AL_Behavior/IPXact/ProjectLibrary/CopyVlnv.h>
#include <IPXACTModels/AbstractionDefinition/AbstractionDefinition.h>

namespace AL_Behavior
{
	namespace IPXact
	{
		namespace
		{
			enum class CopyKind
			{
				Component,
				BusDefinition,
				AbstractionDefinition,
			};

			void LogInfo(QString const& message)
			{
				emit AwmSignal::GetInst()->signalLogWork(
					EWorkType::Design_ProjectLibaray,
					ELogType::Info,
					message);
			}

			void LogError(QString const& message)
			{
				emit AwmSignal::GetInst()->signalLogWork(
					EWorkType::Design_ProjectLibaray,
					ELogType::Error,
					message);
			}

			// Run the action on the handler thread. LibraryItem create must not
			// run on the copy worker. BlockingQueued waits for the GUI thread.
			// StartCopyVlnv returns without waiting on the future. Added: 05.11.2026
			template <typename Action>
			bool InvokeOnHandlerThread(QObject* object, Action action)
			{
				if (object == nullptr)
				{
					return false;
				}
				if (QThread::currentThread() == object->thread())
				{
					return action();
				}

				bool ok = false;
				bool const invoked = QMetaObject::invokeMethod(
					object,
					[&ok, &action]() {
						ok = action();
					},
					Qt::BlockingQueuedConnection);
				return invoked && ok;
			}

			QString KindName(CopyKind kind)
			{
				switch (kind)
				{
				case CopyKind::Component:
					return QStringLiteral("Component");
				case CopyKind::BusDefinition:
					return QStringLiteral("Bus Definition");
				case CopyKind::AbstractionDefinition:
					return QStringLiteral("Abstraction Definition");
				}
				return QStringLiteral("VLNV");
			}

			void CopyDependentFiles(QString const& srcPath, QString const& destPath, QStringList const& depFiles)
			{
				for (QString const& file : depFiles)
				{
					QString const srcFile = srcPath + QLatin1Char('/') + file;
					QFileInfo const fileInfo(srcFile);
					if (!fileInfo.exists())
					{
						LogError(QStringLiteral("File does not exist: ") + srcFile);
						continue;
					}
					if (!fileInfo.isFile())
					{
						LogError(QStringLiteral("Path is not a file: ") + srcFile);
						continue;
					}

					QString const destFile = destPath + QLatin1Char('/') + file;
					if (QFile::exists(destFile))
					{
						QFile::remove(destFile);
					}
					QFileInfo const destFileInfo(destFile);
					QDir destDir = destFileInfo.absoluteDir();
					if (!destDir.exists())
					{
						if (destDir.mkpath(QStringLiteral(".")))
						{
							LogInfo(QStringLiteral("Created directory: ") + destDir.absolutePath());
						}
						else
						{
							LogError(QStringLiteral("Failed to create directory: ") + destDir.absolutePath());
							continue;
						}
					}
					if (QFile::copy(srcFile, destFile))
					{
						LogInfo(QStringLiteral("Copied: ") + srcFile + QStringLiteral(" -> ") + destFile);
					}
					else
					{
						LogError(QStringLiteral("Failed to copy: ") + srcFile + QStringLiteral(" -> ") + destFile);
					}
				}
			}

			QString AbsDestFileName(QString const& srcFileName, VLNV const& destBus, VLNV const& destAbs)
			{
				if (srcFileName.endsWith(QStringLiteral("_rtl.xml"), Qt::CaseInsensitive))
				{
					return destBus.getName() + QStringLiteral("_rtl.xml");
				}
				return destAbs.getName() + QLatin1Char('.') + destAbs.getVersion() + QStringLiteral(".xml");
			}

			bool FailCopy(QString const& kind, QString const& reason)
			{
				LogError(QStringLiteral("Copy ") + kind + QStringLiteral(" VLNV failed (") + reason + QStringLiteral(")."));
				return false;
			}

			bool ValidateBeforeWrite(VLNV const& srcVlnv, VLNV const& destVlnv, CopyKind kind)
			{
				AL_AwmApi::ProjectLibraryHandler* handler = AL_AwmApi::ProjectLibraryHandler::getInstance();
				QList<VLNV> libraryVlnvs;
				bool const hasHandler = handler != nullptr;
				if (hasHandler)
				{
					libraryVlnvs = handler->getAllVLNVs();
				}
				AL_Comm::Validation::Library::CopyLibraryFacts const facts =
					AL_Comm::Validation::Library::Copy::FactsFromLibrary(srcVlnv, destVlnv, libraryVlnvs, hasHandler);
				AL_Comm::Validation::Library::CopyError const error =
					AL_Comm::Validation::Library::Copy::ValidateTyped(
						srcVlnv,
						destVlnv.getVendor(),
						destVlnv.getLibrary(),
						destVlnv.getName(),
						destVlnv.getVersion(),
						facts);
				if (error != AL_Comm::Validation::Library::CopyError::None)
				{
					LogError(AL_Comm::Validation::Library::Copy::Message(error));
					return false;
				}
				if (kind != CopyKind::BusDefinition)
				{
					return true;
				}

				QList<VLNV> children;
				handler->getChildren(children, srcVlnv);
				AL_Comm::Validation::Library::CopyBusAbsCheck const absCheck =
					AL_Comm::Validation::Library::Copy::ValidateBusAbs(destVlnv, children, libraryVlnvs);
				if (absCheck.Error != AL_Comm::Validation::Library::CopyError::None)
				{
					LogError(AL_Comm::Validation::Library::Copy::Message(absCheck.Error, absCheck.Detail));
					return false;
				}
				return true;
			}

			void LogStart(VLNV const& srcVlnv, VLNV const& destVlnv, QString const& kind)
			{
				LogInfo(QStringLiteral("Start Copy ") + kind + QStringLiteral(" VLNV..."));
				LogInfo(QStringLiteral("source vlnv : ") + srcVlnv.toDisplayString());
				LogInfo(QStringLiteral("  dest vlnv : ") + destVlnv.toDisplayString());
			}

			bool WriteDocumentCopy(
				AL_AwmApi::ProjectLibraryHandler* handler,
				VLNV const& srcVlnv,
				VLNV const& destVlnv,
				QString const& kind,
				QString const& destPath,
				QString const& destFileName,
				VLNV const& busType)
			{
				QSharedPointer<AL_IPXACTModels::Document const> srcDocument = handler->getModelReadOnly(srcVlnv);
				if (srcDocument.isNull())
				{
					LogError(QStringLiteral("Cannot read source ") + kind + QStringLiteral(": ") + srcVlnv.toDisplayString());
					return FailCopy(kind, QStringLiteral("identity write"));
				}

				QString const srcPath = QFileInfo(handler->getPath(srcVlnv)).absolutePath();
				QStringList const depFiles = srcDocument->AL_GetDependentFiles();
				QSharedPointer<AL_IPXACTModels::Document> destDocument = srcDocument->clone();
				destDocument->setVlnv(destVlnv);
				if (busType.isValid())
				{
					QSharedPointer<AL_IPXACTModels::AbstractionDefinition> destAbs =
						destDocument.dynamicCast<AL_IPXACTModels::AbstractionDefinition>();
					if (!destAbs.isNull())
					{
						destAbs->setBusType(busType);
					}
				}

				LogInfo(QStringLiteral("Write model to file: ") + destVlnv.toDisplayString());
				// writeModelToFile calls slotAddVLNV, which creates LibraryItem children
				// on the GUI thread. Added: 05.11.2026
				bool const wrote = InvokeOnHandlerThread(handler, [&]() {
					if (destFileName.isEmpty())
					{
						return handler->writeModelToFile(destPath, destDocument);
					}
					return handler->writeModelToFile(destPath, destFileName, destDocument);
				});
				if (!wrote)
				{
					LogError(QStringLiteral("Failed to write dest ") + kind + QStringLiteral(": ") + destVlnv.toDisplayString());
					return FailCopy(kind, QStringLiteral("identity write"));
				}

				LogInfo(QStringLiteral("Write fileset"));
				CopyDependentFiles(srcPath, destPath, depFiles);
				return true;
			}

			bool CopyOneDocument(VLNV const& srcVlnv, VLNV const& destVlnv, CopyKind kind)
			{
				QString const kindName = KindName(kind);
				if (!ValidateBeforeWrite(srcVlnv, destVlnv, kind))
				{
					return false;
				}
				AL_AwmApi::ProjectLibraryHandler* handler = AL_AwmApi::ProjectLibraryHandler::getInstance();
				if (handler == nullptr)
				{
					LogError(AL_Comm::Validation::Library::Copy::Message(
						AL_Comm::Validation::Library::CopyError::HandlerMissing));
					return false;
				}

				LogStart(srcVlnv, destVlnv, kindName);
				QString const destPath = AwmProperties::Inst()->Project_Default_awm()->library_vlnv(destVlnv);
				if (!WriteDocumentCopy(handler, srcVlnv, destVlnv, kindName, destPath, QString(), VLNV()))
				{
					return false;
				}
				LogInfo(QStringLiteral("Copy ") + kindName + QStringLiteral(" VLNV was successful"));
				return true;
			}
		}

		//-----
		// Function: ProjectLibraryCopyVlnv::CopyComponent()
		// Date: 05.11.2026
		// Copy the Component document only. Bus references stay on the original VLNVs.
		//-----
		bool ProjectLibraryCopyVlnv::CopyComponent(VLNV const& srcVlnv, VLNV const& destVlnv)
		{
			return CopyOneDocument(srcVlnv, destVlnv, CopyKind::Component);
		}

		//-----
		// Function: ProjectLibraryCopyVlnv::CopyAbstractionDefinition()
		// Date: 05.11.2026
		// Copy the AbsDef document. busType remains the original Bus.
		//-----
		bool ProjectLibraryCopyVlnv::CopyAbstractionDefinition(VLNV const& srcVlnv, VLNV const& destVlnv)
		{
			return CopyOneDocument(srcVlnv, destVlnv, CopyKind::AbstractionDefinition);
		}

		//-----
		// Function: ProjectLibraryCopyVlnv::CopyBusDefinition()
		// Date: 05.11.2026
		// Copy the Bus, then each child AbsDef into the new Bus folder with busType updated.
		//-----
		bool ProjectLibraryCopyVlnv::CopyBusDefinition(VLNV const& srcVlnv, VLNV const& destVlnv)
		{
			QString const kind = KindName(CopyKind::BusDefinition);
			if (!ValidateBeforeWrite(srcVlnv, destVlnv, CopyKind::BusDefinition))
			{
				return false;
			}
			AL_AwmApi::ProjectLibraryHandler* handler = AL_AwmApi::ProjectLibraryHandler::getInstance();
			if (handler == nullptr)
			{
				LogError(AL_Comm::Validation::Library::Copy::Message(
					AL_Comm::Validation::Library::CopyError::HandlerMissing));
				return false;
			}

			QList<VLNV> children;
			handler->getChildren(children, srcVlnv);
			QList<VLNV> abstractions;
			for (VLNV const& child : children)
			{
				if (child.getType() == VLNV::ABSTRACTIONDEFINITION)
				{
					abstractions.append(child);
				}
			}

			LogStart(srcVlnv, destVlnv, kind);
			QString const destPath = AwmProperties::Inst()->Project_Default_awm()->library_vlnv(destVlnv);
			if (!WriteDocumentCopy(handler, srcVlnv, destVlnv, kind, destPath, QString(), VLNV()))
			{
				return false;
			}

			for (VLNV const& srcAbs : abstractions)
			{
				VLNV const destAbs = AL_Comm::Validation::Library::Copy::BusAbsDest(srcAbs, destVlnv);
				QString const srcFileName = QFileInfo(handler->getPath(srcAbs)).fileName();
				QString const destFileName = AbsDestFileName(srcFileName, destVlnv, destAbs);
				if (!WriteDocumentCopy(
						handler,
						srcAbs,
						destAbs,
						QStringLiteral("Abstraction Definition"),
						destPath,
						destFileName,
						destVlnv))
				{
					LogError(QStringLiteral("Copy Bus Definition VLNV failed (abstraction definition write)."));
					return false;
				}
				LogInfo(QStringLiteral("Copied abstraction definition: ")
					+ srcAbs.toDisplayString()
					+ QStringLiteral(" -> ")
					+ destAbs.toDisplayString());
			}

			LogInfo(QStringLiteral("Copy Bus Definition VLNV was successful"));
			return true;
		}
	}
}
