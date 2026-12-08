#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/ProjectDesign/DeleteDesign.h>

#include <AL_Comm/Props/AwmProperties.h>

namespace AL_Behavior
{
	namespace IPXact
	{
		namespace ProjectDesign
		{
			namespace
			{
				//! Report progress when callback is set. Added: 17.09.2026
				void ReportProgress(
					std::function<void(int, int, QString const&)> const& progress,
					int done,
					int total,
					QString const& status)
				{
					if (progress)
					{
						progress(done, total, status);
					}
				}

				//! Normalize leaf VLNV into Component / Design / DesignCfg set + designs_vlnv path.
				//! Added: 17.09.2026
				struct ResolvedDesignSet
				{
					VLNV componentVlnv;
					VLNV designVlnv;
					VLNV designCfgVlnv;
					QString designPath;
					QString errorMessage;
					bool valid = false;
				};

				ResolvedDesignSet ResolveDesignSet(VLNV const& componentVlnv)
				{
					ResolvedDesignSet resolved;
					if (!componentVlnv.isValid())
					{
						resolved.errorMessage = QStringLiteral("Invalid VLNV.");
						return resolved;
					}

					QString baseName = componentVlnv.getName().trimmed();
					if (baseName.endsWith(QStringLiteral(".designcfg")))
					{
						baseName.chop(QStringLiteral(".designcfg").size());
					}
					else if (baseName.endsWith(QStringLiteral(".design")))
					{
						baseName.chop(QStringLiteral(".design").size());
					}

					resolved.componentVlnv = VLNV(
						VLNV::COMPONENT,
						componentVlnv.getVendor(),
						componentVlnv.getLibrary(),
						baseName,
						componentVlnv.getVersion());
					resolved.designVlnv = VLNV(
						VLNV::DESIGN,
						componentVlnv.getVendor(),
						componentVlnv.getLibrary(),
						baseName + QStringLiteral(".design"),
						componentVlnv.getVersion());
					resolved.designCfgVlnv = VLNV(
						VLNV::DESIGNCONFIGURATION,
						componentVlnv.getVendor(),
						componentVlnv.getLibrary(),
						baseName + QStringLiteral(".designcfg"),
						componentVlnv.getVersion());

					resolved.designPath =
						AwmProperties::Inst()->Project_Default_awm()->designs_vlnv(resolved.componentVlnv);
					if (resolved.designPath.trimmed().isEmpty())
					{
						resolved.errorMessage = QStringLiteral("Current project path is empty.");
						return resolved;
					}

					resolved.valid = true;
					return resolved;
				}
			} // namespace

			//-----
			// Function: DeleteDesign::DeleteDesign()
			// Date: 17.09.2026
			// Bind ProjectDesignHandler for Delete this Design.
			//-----
			DeleteDesign::DeleteDesign(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler)
				: _ProjectDesignHandler(projectDesignHandler)
			{
			}

			//-----
			// Function: DeleteDesign::RemoveLibraryObjects()
			// Date: 17.09.2026
			// Changed: 17.09.2026 — GUI-thread only; removeObject updates ProjectTree QObjects.
			//-----
			AL_Interface::DeleteDesignResult DeleteDesign::RemoveLibraryObjects(
				VLNV const& componentVlnv,
				std::function<void(int done, int total, QString const& status)> progress)
			{
				AL_Interface::DeleteDesignResult result;
				int const total = 2;
				int done = 0;

				ReportProgress(progress, ++done, total, QStringLiteral("Validating VLNV..."));

				if (_ProjectDesignHandler.isNull())
				{
					result.errorMessage = QStringLiteral("Project design handler is not available.");
					return result;
				}

				ResolvedDesignSet const resolved = ResolveDesignSet(componentVlnv);
				if (!resolved.valid)
				{
					result.errorMessage = resolved.errorMessage;
					return result;
				}

				result.componentVlnv = resolved.componentVlnv;

				bool const hasAny =
					_ProjectDesignHandler->contains(resolved.componentVlnv)
					|| _ProjectDesignHandler->contains(resolved.designVlnv)
					|| _ProjectDesignHandler->contains(resolved.designCfgVlnv);
				if (!hasAny)
				{
					result.errorMessage = QStringLiteral(
						"Design not found in Project Design: %1")
						.arg(resolved.componentVlnv.toDisplayString());
					return result;
				}

				ReportProgress(progress, ++done, total, QStringLiteral("Removing IP-XACT objects..."));

				if (_ProjectDesignHandler->contains(resolved.componentVlnv))
				{
					_ProjectDesignHandler->removeObject(resolved.componentVlnv);
				}
				if (_ProjectDesignHandler->contains(resolved.designVlnv))
				{
					_ProjectDesignHandler->removeObject(resolved.designVlnv);
				}
				if (_ProjectDesignHandler->contains(resolved.designCfgVlnv))
				{
					_ProjectDesignHandler->removeObject(resolved.designCfgVlnv);
				}

				result.success = true;
				return result;
			}

			//-----
			// Function: DeleteDesign::RemoveDesignFolder()
			// Date: 17.09.2026
			// Concurrent-safe designs_vlnv folder wipe (no QObject / tree updates).
			//-----
			AL_Interface::DeleteDesignResult DeleteDesign::RemoveDesignFolder(
				VLNV const& componentVlnv,
				std::function<void(int done, int total, QString const& status)> progress)
			{
				AL_Interface::DeleteDesignResult result;
				int const total = 2;
				int done = 0;

				ReportProgress(progress, ++done, total, QStringLiteral("Resolving design folder..."));

				ResolvedDesignSet const resolved = ResolveDesignSet(componentVlnv);
				if (!resolved.valid)
				{
					result.errorMessage = resolved.errorMessage;
					return result;
				}

				result.componentVlnv = resolved.componentVlnv;

				ReportProgress(progress, ++done, total, QStringLiteral("Removing design folder..."));

				QDir designDir(resolved.designPath);
				if (designDir.exists())
				{
					if (!designDir.removeRecursively())
					{
						result.errorMessage = QStringLiteral(
							"Failed to delete design directory.\nvlnv=%1\npath=%2")
							.arg(resolved.componentVlnv.toDisplayString(), resolved.designPath);
						return result;
					}
				}

				result.success = true;
				return result;
			}
		}
	}
}
