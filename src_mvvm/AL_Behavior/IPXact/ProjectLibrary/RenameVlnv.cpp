#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Validation/Library/Rename.h>
#include <AL_Behavior/IPXact/ProjectLibrary/RenameVlnv.h>

namespace AL_Behavior
{
	namespace IPXact
	{
		namespace
		{
			enum class RenameKind
			{
				Component,
				BusDefinition,
				AbstractionDefinition,
			};

			struct DesignScan
			{
				bool Ok = true;
				int Updated = 0;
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

			void LogInfoList(QStringList const& messages)
			{
				emit AwmSignal::GetInst()->signalLogWorkList(
					EWorkType::Design_ProjectLibaray,
					ELogType::Info,
					messages);
			}

			// Run the action on the handler thread. LibraryItem create/delete must not
			// run on the rename worker. BlockingQueued waits for the GUI thread.
			// StartRenameVlnv returns without waiting on the future. Added: 05.11.2026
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

			QString KindName(RenameKind kind)
			{
				switch (kind)
				{
				case RenameKind::Component:
					return QStringLiteral("Component");
				case RenameKind::BusDefinition:
					return QStringLiteral("Bus Definition");
				case RenameKind::AbstractionDefinition:
					return QStringLiteral("Abstraction Definition");
				}
				return QStringLiteral("VLNV");
			}

			VLNV::IPXactType ExpectedType(RenameKind kind)
			{
				switch (kind)
				{
				case RenameKind::Component:
					return VLNV::COMPONENT;
				case RenameKind::BusDefinition:
					return VLNV::BUSDEFINITION;
				case RenameKind::AbstractionDefinition:
					return VLNV::ABSTRACTIONDEFINITION;
				}
				return VLNV::INVALID;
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

			bool ReplaceComponentRefIfMatch(
				QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> ref,
				VLNV const& srcVlnv,
				VLNV const& destVlnv)
			{
				if (ref.isNull() || !ref->isValid())
				{
					return false;
				}
				if (*ref != srcVlnv)
				{
					return false;
				}
				ref->setVLNV(destVlnv);
				return true;
			}

			bool RewriteDesignComponentRefs(
				QSharedPointer<AL_IPXACTModels::Design> design,
				VLNV const& srcVlnv,
				VLNV const& destVlnv)
			{
				if (design.isNull())
				{
					return false;
				}
				QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > > instances =
					design->getComponentInstances();
				if (instances.isNull())
				{
					return false;
				}

				bool changed = false;
				for (QSharedPointer<AL_IPXACTModels::ComponentInstance> const& instance : *instances)
				{
					if (instance.isNull())
					{
						continue;
					}
					if (ReplaceComponentRefIfMatch(instance->getComponentRef(), srcVlnv, destVlnv))
					{
						changed = true;
					}
				}
				return changed;
			}

			bool WriteDocument(
				AL_KactusAPI::LibraryInterface* handler,
				QSharedPointer<AL_IPXACTModels::Document> document,
				VLNV const& vlnv)
			{
				if (handler == nullptr || document.isNull())
				{
					LogError(QStringLiteral("Failed to write ") + vlnv.toDisplayString());
					return false;
				}
				if (!handler->writeModelToFile(document))
				{
					LogError(QStringLiteral("Failed to write ") + vlnv.toDisplayString());
					return false;
				}
				return true;
			}

			bool WriteIdentity(
				AL_AwmApi::ProjectLibraryHandler* handler,
				VLNV const& srcVlnv,
				VLNV const& destVlnv,
				QString const& kind)
			{
				QSharedPointer<AL_IPXACTModels::Document const> srcDocument = handler->getModelReadOnly(srcVlnv);
				if (srcDocument.isNull())
				{
					LogError(QStringLiteral("Cannot read source ") + kind + QStringLiteral(": ") + srcVlnv.toDisplayString());
					LogError(QStringLiteral("Rename ") + kind + QStringLiteral(" VLNV failed (identity write)."));
					return false;
				}

				QString const srcPath = QFileInfo(handler->getPath(srcVlnv)).absolutePath();
				QString const destPath = AwmProperties::Inst()->Project_Default_awm()->library_vlnv(destVlnv);
				QStringList const depFiles = srcDocument->AL_GetDependentFiles();

				QSharedPointer<AL_IPXACTModels::Document> destDocument = srcDocument->clone();
				destDocument->setVlnv(destVlnv);

				LogInfo(QStringLiteral("Write model to file: ") + destVlnv.toDisplayString());
				// Changed: 05.11.2026 — writeModelToFile(path) calls slotAddVLNV, which
				// creates LibraryItem children. That QObject parent lives on the GUI thread.
				bool const wroteIdentity = InvokeOnHandlerThread(handler, [&]() {
					return handler->writeModelToFile(destPath, destDocument);
				});
				if (!wroteIdentity)
				{
					LogError(QStringLiteral("Failed to write dest ") + kind + QStringLiteral(": ") + destVlnv.toDisplayString());
					LogError(QStringLiteral("Rename ") + kind + QStringLiteral(" VLNV failed (identity write)."));
					return false;
				}

				LogInfo(QStringLiteral("Write fileset"));
				CopyDependentFiles(srcPath, destPath, depFiles);
				return true;
			}

			DesignScan UpdateDesignsInHandler(
				AL_KactusAPI::LibraryInterface* handler,
				VLNV const& srcVlnv,
				VLNV const& destVlnv,
				bool enabled,
				QString const& skipMessage,
				QString const& emptyMessage,
				QString const& missingHandlerMessage)
			{
				DesignScan scan;
				if (!enabled)
				{
					LogInfo(skipMessage);
					return scan;
				}
				if (handler == nullptr)
				{
					LogError(missingHandlerMessage);
					scan.Ok = false;
					return scan;
				}

				for (VLNV const& vlnv : handler->getAllVLNVs())
				{
					if (vlnv.getType() != VLNV::DESIGN)
					{
						continue;
					}

					QSharedPointer<AL_IPXACTModels::Document> document = handler->getModel(vlnv);
					QSharedPointer<AL_IPXACTModels::Design> design = document.dynamicCast<AL_IPXACTModels::Design>();
					if (!RewriteDesignComponentRefs(design, srcVlnv, destVlnv))
					{
						continue;
					}
					if (!WriteDocument(handler, document, vlnv))
					{
						LogError(QStringLiteral("Failed to write design after VLNV rename: ") + vlnv.toDisplayString());
						scan.Ok = false;
						continue;
					}
					LogInfo(QStringLiteral("Updated Component instance VLNV in design: ") + vlnv.toDisplayString());
					scan.Updated += 1;
				}

				if (scan.Ok && scan.Updated == 0)
				{
					LogInfo(emptyMessage);
				}
				return scan;
			}

			bool UpdateBusReferences(
				AL_AwmApi::ProjectLibraryHandler* handler,
				VLNV const& srcVlnv,
				VLNV const& destVlnv)
			{
				bool allOk = true;
				for (VLNV const& vlnv : handler->getAllVLNVs())
				{
					if (vlnv == srcVlnv || vlnv == destVlnv)
					{
						continue;
					}

					QSharedPointer<AL_IPXACTModels::Document> document = handler->getModel(vlnv);
					if (document.isNull())
					{
						continue;
					}

					bool changed = false;
					QString logLine;
					if (vlnv.getType() == VLNV::BUSDEFINITION)
					{
						QSharedPointer<AL_IPXACTModels::BusDefinition> bus =
							document.dynamicCast<AL_IPXACTModels::BusDefinition>();
						if (!bus.isNull() && bus->getExtends() == srcVlnv)
						{
							bus->setExtends(destVlnv);
							changed = true;
							logLine = QStringLiteral("Updated Bus Definition extends: ");
						}
					}
					else if (vlnv.getType() == VLNV::ABSTRACTIONDEFINITION)
					{
						QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef =
							document.dynamicCast<AL_IPXACTModels::AbstractionDefinition>();
						if (!absDef.isNull() && absDef->getBusType() == srcVlnv)
						{
							absDef->setBusType(destVlnv);
							changed = true;
							logLine = QStringLiteral("Updated Abstraction Definition bus type: ");
						}
					}
					else if (vlnv.getType() == VLNV::COMPONENT)
					{
						QSharedPointer<AL_IPXACTModels::Component> component =
							document.dynamicCast<AL_IPXACTModels::Component>();
						if (component.isNull())
						{
							continue;
						}
						QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > > busInterfaces =
							component->getBusInterfaces();
						if (busInterfaces.isNull())
						{
							continue;
						}
						for (QSharedPointer<AL_IPXACTModels::BusInterface> const& busIf : *busInterfaces)
						{
							if (busIf.isNull())
							{
								continue;
							}
							if (VLNV(busIf->getBusType()) == srcVlnv)
							{
								busIf->setBusType(AL_IPXACTModels::ConfigurableVLNVReference(destVlnv));
								changed = true;
							}
						}
						if (changed)
						{
							logLine = QStringLiteral("Updated Component bus type: ");
						}
					}

					if (!changed)
					{
						continue;
					}
					if (!WriteDocument(handler, document, vlnv))
					{
						allOk = false;
						continue;
					}
					LogInfo(logLine + vlnv.toDisplayString());
				}
				return allOk;
			}

			bool UpdateAbstractionReferences(
				AL_AwmApi::ProjectLibraryHandler* handler,
				VLNV const& srcVlnv,
				VLNV const& destVlnv)
			{
				bool allOk = true;
				for (VLNV const& vlnv : handler->getAllVLNVs())
				{
					if (vlnv == srcVlnv || vlnv == destVlnv)
					{
						continue;
					}

					QSharedPointer<AL_IPXACTModels::Document> document = handler->getModel(vlnv);
					if (document.isNull())
					{
						continue;
					}

					bool changed = false;
					QString logLine;
					if (vlnv.getType() == VLNV::ABSTRACTIONDEFINITION)
					{
						QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef =
							document.dynamicCast<AL_IPXACTModels::AbstractionDefinition>();
						if (!absDef.isNull() && absDef->getExtends() == srcVlnv)
						{
							absDef->setExtends(destVlnv);
							changed = true;
							logLine = QStringLiteral("Updated Abstraction Definition extends: ");
						}
					}
					else if (vlnv.getType() == VLNV::COMPONENT)
					{
						QSharedPointer<AL_IPXACTModels::Component> component =
							document.dynamicCast<AL_IPXACTModels::Component>();
						if (component.isNull())
						{
							continue;
						}
						QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > > busInterfaces =
							component->getBusInterfaces();
						if (busInterfaces.isNull())
						{
							continue;
						}
						for (QSharedPointer<AL_IPXACTModels::BusInterface> const& busIf : *busInterfaces)
						{
							if (busIf.isNull())
							{
								continue;
							}
							QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType> > > absTypes =
								busIf->getAbstractionTypes();
							if (absTypes.isNull())
							{
								continue;
							}
							for (QSharedPointer<AL_IPXACTModels::AbstractionType> const& absType : *absTypes)
							{
								if (absType.isNull())
								{
									continue;
								}
								QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> ref = absType->getAbstractionRef();
								if (ReplaceComponentRefIfMatch(ref, srcVlnv, destVlnv))
								{
									changed = true;
								}
							}
						}
						if (changed)
						{
							logLine = QStringLiteral("Updated Component abstraction reference: ");
						}
					}

					if (!changed)
					{
						continue;
					}
					if (!WriteDocument(handler, document, vlnv))
					{
						allOk = false;
						continue;
					}
					LogInfo(logLine + vlnv.toDisplayString());
				}
				return allOk;
			}

			bool Run(
				VLNV const& srcVlnv,
				VLNV const& destVlnv,
				bool updateProjectDesign,
				bool updateProjectLibraryDesign,
				RenameKind kind)
			{
				QString const kindName = KindName(kind);
				if (srcVlnv.getType() != ExpectedType(kind) || destVlnv.getType() != srcVlnv.getType())
				{
					LogError(AL_Comm::Validation::Library::Rename::Message(
						AL_Comm::Validation::Library::RenameError::UnsupportedType));
					return false;
				}

				AL_Comm::Validation::Library::RenameLibraryFacts facts;
				AL_AwmApi::ProjectLibraryHandler* libraryHandler = AL_AwmApi::ProjectLibraryHandler::getInstance();
				if (libraryHandler != nullptr)
				{
					facts.HasHandler = true;
					facts.ContainsSource = libraryHandler->contains(srcVlnv);
					facts.ContainsDest = libraryHandler->contains(destVlnv);
				}
				AL_Comm::Validation::Library::RenameError const error =
					AL_Comm::Validation::Library::Rename::ValidateTyped(
						srcVlnv,
						destVlnv.getVendor(),
						destVlnv.getLibrary(),
						destVlnv.getName(),
						destVlnv.getVersion(),
						facts);
				if (error != AL_Comm::Validation::Library::RenameError::None)
				{
					LogError(AL_Comm::Validation::Library::Rename::Message(error));
					return false;
				}

				QStringList startMessages;
				startMessages.append(QStringLiteral("Start Rename ") + kindName + QStringLiteral(" VLNV..."));
				startMessages.append(QStringLiteral("source vlnv : ") + srcVlnv.toDisplayString());
				startMessages.append(QStringLiteral("  dest vlnv : ") + destVlnv.toDisplayString());
				LogInfoList(startMessages);

				AL_AwmApi::ProjectLibraryHandler* handler = AL_AwmApi::ProjectLibraryHandler::getInstance();
				if (handler == nullptr)
				{
					LogError(AL_Comm::Validation::Library::Rename::Message(
						AL_Comm::Validation::Library::RenameError::HandlerMissing));
					return false;
				}
				if (!WriteIdentity(handler, srcVlnv, destVlnv, kindName))
				{
					return false;
				}

				bool referencesOk = true;
				if (kind == RenameKind::BusDefinition)
				{
					referencesOk = UpdateBusReferences(handler, srcVlnv, destVlnv);
				}
				else if (kind == RenameKind::AbstractionDefinition)
				{
					referencesOk = UpdateAbstractionReferences(handler, srcVlnv, destVlnv);
				}

				bool const libraryDesignsEnabled = (kind == RenameKind::Component) || updateProjectLibraryDesign;
				DesignScan const libraryDesigns = UpdateDesignsInHandler(
					handler,
					srcVlnv,
					destVlnv,
					libraryDesignsEnabled,
					QStringLiteral("Skipped Project Library Design updates."),
					QStringLiteral("No Design in Project Library references this VLNV."),
					QStringLiteral("Project Library handler is not available."));
				DesignScan const projectDesigns = UpdateDesignsInHandler(
					AL_KactusAPI::ProjectDesignHandler::getInstance(),
					srcVlnv,
					destVlnv,
					updateProjectDesign,
					QStringLiteral("Skipped Project Design updates."),
					QStringLiteral("No Design in Project Design references this VLNV."),
					QStringLiteral("Project Design handler is not available."));

				if (!referencesOk || !libraryDesigns.Ok || !projectDesigns.Ok)
				{
					LogError(QStringLiteral("Rename ") + kindName + QStringLiteral(" VLNV: some reference writes failed; source VLNV was kept."));
					return false;
				}

				// Changed: 05.11.2026 — removeObject deletes the source LibraryItem.
				// That node belongs to the GUI thread; deleting it on the worker hits
				// QCoreApplicationPrivate::checkReceiverThread.
				bool const removedSource = InvokeOnHandlerThread(handler, [&]() {
					handler->removeObject(srcVlnv);
					return true;
				});
				if (!removedSource)
				{
					LogError(QStringLiteral("Rename ") + kindName + QStringLiteral(" VLNV failed (library tree update)."));
					return false;
				}
				LogInfo(QStringLiteral("Rename ") + kindName + QStringLiteral(" VLNV was successful"));
				LogInfo(QStringLiteral("Open design diagrams may still show the old VLNV until reopened."));
				return true;
			}
		}

		//-----
		// Function: ProjectLibraryRename::RenameComponent()
		// Date: 05.11.2026
		// Component identity, fileset, and Design componentRef. Library designs stay on.
		//-----
		bool ProjectLibraryRename::RenameComponent(
			VLNV const& srcVlnv,
			VLNV const& destVlnv,
			bool updateProjectDesign)
		{
			return Run(srcVlnv, destVlnv, updateProjectDesign, true, RenameKind::Component);
		}

		//-----
		// Function: ProjectLibraryRename::RenameBusDefinition()
		// Date: 05.11.2026
		// Bus identity plus extends, abs busType, and Component busType. Design scans are optional.
		//-----
		bool ProjectLibraryRename::RenameBusDefinition(
			VLNV const& srcVlnv,
			VLNV const& destVlnv,
			bool updateProjectDesign,
			bool updateProjectLibraryDesign)
		{
			return Run(srcVlnv, destVlnv, updateProjectDesign, updateProjectLibraryDesign, RenameKind::BusDefinition);
		}

		//-----
		// Function: ProjectLibraryRename::RenameAbstractionDefinition()
		// Date: 05.11.2026
		// Abs identity plus extends and Component abstractionRef. busType on the renamed document stays.
		//-----
		bool ProjectLibraryRename::RenameAbstractionDefinition(
			VLNV const& srcVlnv,
			VLNV const& destVlnv,
			bool updateProjectDesign,
			bool updateProjectLibraryDesign)
		{
			return Run(srcVlnv, destVlnv, updateProjectDesign, updateProjectLibraryDesign, RenameKind::AbstractionDefinition);
		}
	}
}
