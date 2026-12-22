#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/ProjectDesign/ViewFileList.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Props/RepoMacroPathResolve.h>
#include <AL_Comm/Props/Project/Default_awm.h>
#include <AL_Comm/Props/Project/Default_design.h>
#include <AL_Comm/Props/Project/Default_impl.h>
#include <AL_Comm/Props/Project/Default_sim.h>
#include <AL_Comm/Props/Project/Default_tool.h>

namespace AL_Behavior
{
	namespace IPXact
	{
		namespace ProjectDesign
		{
			namespace
			{
				//! Design document and its design configuration for one view. Added: 12.10.2026
				struct ResolvedDesignDocs
				{
					QSharedPointer<AL_IPXACTModels::Design const> Design;
					QSharedPointer<AL_IPXACTModels::DesignConfiguration const> DesignConfiguration;
				};

				//! View with this name, or null. Added: 12.10.2026
				QSharedPointer<AL_IPXACTModels::View> FindView(
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QString const& viewName)
				{
					if (!component)
					{
						return QSharedPointer<AL_IPXACTModels::View>();
					}

					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::View>>> const views =
						component->getViews();
					if (!views)
					{
						return QSharedPointer<AL_IPXACTModels::View>();
					}

					for (QSharedPointer<AL_IPXACTModels::View> const& view : *views)
					{
						if (view && view->name() == viewName)
						{
							return view;
						}
					}

					return QSharedPointer<AL_IPXACTModels::View>();
				}

				//! Component instantiation with this name, or null. Added: 12.10.2026
				QSharedPointer<AL_IPXACTModels::ComponentInstantiation> FindComponentInstantiation(
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QString const& instantiationName)
				{
					if (!component || instantiationName.isEmpty())
					{
						return QSharedPointer<AL_IPXACTModels::ComponentInstantiation>();
					}

					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstantiation>>> const instantiations =
						component->getComponentInstantiations();
					if (!instantiations)
					{
						return QSharedPointer<AL_IPXACTModels::ComponentInstantiation>();
					}

					for (QSharedPointer<AL_IPXACTModels::ComponentInstantiation> const& instantiation : *instantiations)
					{
						if (instantiation && instantiation->name() == instantiationName)
						{
							return instantiation;
						}
					}

					return QSharedPointer<AL_IPXACTModels::ComponentInstantiation>();
				}

				//! Design configuration instantiation with this name, or null. Added: 12.10.2026
				QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> FindDesignConfigurationInstantiation(
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QString const& instantiationName)
				{
					if (!component || instantiationName.isEmpty())
					{
						return QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation>();
					}

					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation>>> const instantiations =
						component->getDesignConfigurationInstantiations();
					if (!instantiations)
					{
						return QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation>();
					}

					for (QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> const& instantiation : *instantiations)
					{
						if (instantiation && instantiation->name() == instantiationName)
						{
							return instantiation;
						}
					}

					return QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation>();
				}

				//-----
				// Function: ResolveDesignConfiguration()
				// Date: 12.10.2026
				// Load a design configuration and its design with getModelReadOnly only.
				//-----
				ResolvedDesignDocs ResolveDesignConfiguration(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& handler,
					VLNV const& designConfigurationVlnv)
				{
					ResolvedDesignDocs docs;
					if (!handler || !designConfigurationVlnv.isValid())
					{
						return docs;
					}

					VLNV typedRef = designConfigurationVlnv;
					typedRef.setType(VLNV::DESIGNCONFIGURATION);
					docs.DesignConfiguration = handler->getModelReadOnly(typedRef)
						.dynamicCast<AL_IPXACTModels::DesignConfiguration const>();
					if (!docs.DesignConfiguration)
					{
						return docs;
					}

					VLNV designRef = docs.DesignConfiguration->getDesignRef();
					if (!designRef.isValid())
					{
						return docs;
					}

					designRef.setType(VLNV::DESIGN);
					docs.Design = handler->getModelReadOnly(designRef)
						.dynamicCast<AL_IPXACTModels::Design const>();
					return docs;
				}

				//! Failure result with no files. Added: 12.10.2026
				ViewFileListResult Fail(QString const& error)
				{
					ViewFileListResult result;
					result.Ok = false;
					result.Error = error;
					return result;
				}

				//! Failure result with no Verilog lines. Added: 13.10.2026
				ViewVerilogPathListResult FailVerilog(QString const& error)
				{
					ViewVerilogPathListResult result;
					result.Ok = false;
					result.Error = error;
					return result;
				}

				namespace Local
				{
					//-----
					// Function: StoredRepoMacroFlistPath()
					// Date: 16.12.2026
					// Return a stored REPO_* path for the synthesis flist.
					// Empty means the text is not a known REPO_* macro. $(REPO_name) becomes ${REPO_name}.
					//-----
					QString StoredRepoMacroFlistPath(QString const& storedPath)
					{
						QString const trimmed = storedPath.trimmed();
						if (trimmed.isEmpty())
						{
							return QString();
						}

						QString ignored;
						const bool knownRepoMacro = AL_Comm::Props::TryResolveRepoMacroFilePath(
							trimmed,
							QString(),
							QString(),
							QString(),
							QString(),
							QString(),
							&ignored);
						if (!knownRepoMacro)
						{
							return QString();
						}

						if (!trimmed.startsWith(QLatin1String("$(")))
						{
							return trimmed;
						}

						const int closeIndex = trimmed.indexOf(QLatin1Char(')'));
						if (closeIndex < 3)
						{
							return trimmed;
						}

						QString const macroName = trimmed.mid(2, closeIndex - 2);
						return QStringLiteral("${") + macroName + QStringLiteral("}") + trimmed.mid(closeIndex + 1);
					}

					//-----
					// Function: EncodeRepoAwmFlistPath()
					// Date: 16.12.2026
					// Write a resolved path under repoAwmDir as ${REPO_AWM}/remainder.
					// A path outside that root is returned unchanged.
					//-----
					QString EncodeRepoAwmFlistPath(QString const& absolutePath, QString const& repoAwmDir)
					{
						if (absolutePath.isEmpty() || repoAwmDir.isEmpty())
						{
							return absolutePath;
						}

						QString fileNorm = absolutePath;
						fileNorm.replace(QLatin1Char('\\'), QLatin1Char('/'));
						QString rootNorm = repoAwmDir;
						rootNorm.replace(QLatin1Char('\\'), QLatin1Char('/'));
						while (rootNorm.endsWith(QLatin1Char('/')) && rootNorm.size() > 1)
						{
							rootNorm.chop(1);
						}
						if (rootNorm.isEmpty())
						{
							return absolutePath;
						}

						const Qt::CaseSensitivity matchCase = rootNorm.startsWith(QLatin1Char('/'))
							? Qt::CaseSensitive
							: Qt::CaseInsensitive;
						if (fileNorm.compare(rootNorm, matchCase) == 0)
						{
							return QStringLiteral("${REPO_AWM}");
						}

						QString const prefix = rootNorm + QLatin1Char('/');
						if (!fileNorm.startsWith(prefix, matchCase))
						{
							return absolutePath;
						}

						return QStringLiteral("${REPO_AWM}/") + fileNorm.mid(prefix.size());
					}
				}

				//! Mark the walk failed and drop files and optional flist lines. Added: 13.10.2026
				void FailWalk(ViewFileListResult& result, QStringList* verilogLines, QString const& error)
				{
					result.Ok = false;
					result.Error = error;
					result.Files.clear();
					if (verilogLines != nullptr)
					{
						verilogLines->clear();
					}
				}
			}

			namespace
			{
				//! Shared prefix of the no-view file-set warning. Added: 12.10.2026
				QString const NoViewFileSetSkippedPrefix =
					QStringLiteral("Component has no view, so its file sets are skipped: ");
				//! Marker between the VLNV and the instance name. Added: 12.10.2026
				QString const NoViewFileSetInstanceMarker = QStringLiteral(" instance=");
			}

			//-----
			// Function: NoViewFileSetSkippedMessage()
			// Date: 12.10.2026
			// One warning sentence for the log and for the double-click parser.
			//-----
			QString NoViewFileSetSkippedMessage(
				VLNV const& componentVlnv,
				QString const& instanceName)
			{
				return NoViewFileSetSkippedPrefix
					+ componentVlnv.toString()
					+ NoViewFileSetInstanceMarker
					+ instanceName;
			}

			//-----
			// Function: NoViewFileSetSkippedVlnv()
			// Date: 12.10.2026
			// Inverse of NoViewFileSetSkippedMessage(). Instance name is ignored.
			//-----
			bool NoViewFileSetSkippedVlnv(QString const& message, VLNV* componentVlnv)
			{
				if (componentVlnv == nullptr || !message.startsWith(NoViewFileSetSkippedPrefix))
				{
					return false;
				}

				QString const tail = message.mid(NoViewFileSetSkippedPrefix.size());
				int const instanceAt = tail.lastIndexOf(NoViewFileSetInstanceMarker);
				if (instanceAt <= 0)
				{
					return false;
				}

				VLNV const parsed(
					VLNV::COMPONENT,
					tail.left(instanceAt),
					QStringLiteral(":"));
				if (!parsed.isValid())
				{
					return false;
				}

				*componentVlnv = parsed;
				return true;
			}

			//-----
			// Function: ViewFileList::ViewFileList()
			// Date: 12.10.2026
			// Store the handlers and the root view for both list methods.
			//-----
			ViewFileList::ViewFileList(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler,
				VLNV const& rootVlnv,
				QString const& rootViewName)
				: _ProjectDesignHandler(projectDesignHandler)
				, _ProjectLibraryHandler(projectLibraryHandler)
				, _RootVlnv(rootVlnv)
				, _RootViewName(rootViewName)
			{
				_RootVlnv.setType(VLNV::COMPONENT);
			}

			//-----
			// Function: ViewFileList::LoadRoot()
			// Date: 12.10.2026
			// Root must be a COMPONENT already in the Project Design cache.
			//-----
			QSharedPointer<AL_IPXACTModels::Component const> ViewFileList::LoadRoot(QString* error) const
			{
				if (_ProjectDesignHandler.isNull())
				{
					*error = QStringLiteral("Project design handler is not available.");
					return QSharedPointer<AL_IPXACTModels::Component const>();
				}

				if (!_ProjectDesignHandler->containsInDesignCache(_RootVlnv)
					|| _ProjectDesignHandler->getDocumentType(_RootVlnv) != VLNV::COMPONENT)
				{
					*error = QStringLiteral("Component is not in Project Design: %1")
						.arg(_RootVlnv.toString());
					return QSharedPointer<AL_IPXACTModels::Component const>();
				}

				QSharedPointer<AL_IPXACTModels::Component const> const component =
					_ProjectDesignHandler->getModelReadOnly(_RootVlnv)
						.dynamicCast<AL_IPXACTModels::Component const>();
				if (!component)
				{
					*error = QStringLiteral("Component is not in Project Design: %1")
						.arg(_RootVlnv.toString());
					return QSharedPointer<AL_IPXACTModels::Component const>();
				}

				return component;
			}

			//-----
			// Function: ViewFileList::RootFileList()
			// Date: 12.10.2026
			// Files of the root view only.
			//-----
			ViewFileListResult ViewFileList::RootFileList() const
			{
				QString error;
				QSharedPointer<AL_IPXACTModels::Component const> const component = LoadRoot(&error);
				if (!component)
				{
					return Fail(error);
				}

				ViewFileListResult result;
				result.Ok = true;
				AppendViewFiles(component, _RootViewName, result);
				return result;
			}

			//-----
			// Function: ViewFileList::AllFileList()
			// Date: 12.10.2026
			// Root view files, then every child view under its design configuration.
			//-----
			ViewFileListResult ViewFileList::AllFileList() const
			{
				QString error;
				QSharedPointer<AL_IPXACTModels::Component const> const component = LoadRoot(&error);
				if (!component)
				{
					return Fail(error);
				}

				ViewFileListResult result;
				result.Ok = true;
				QSet<QString> visited;
				AppendTree(component, _RootViewName, visited, result);
				return result;
			}

			//-----
			// Function: ViewFileList::AllVerilogPathFileList()
			// Changed: 16.12.2026 — keepStoredRepoMacro leaves a stored REPO_* path unresolved
			// and rewrites a leading $(REPO_*) prefix to ${REPO_*}.
			// Changed: 28.11.2026 — Pass the caller's ToolServer through the view walk.
			// Date: 13.10.2026
			// Same descent as AllFileList(), plus +incdir+ and Verilog path lines.
			//-----
			ViewVerilogPathListResult ViewFileList::AllVerilogPathFileList(
				QSharedPointer<AL_Sim::Config::Item::ToolServer> const& toolServer,
				bool keepStoredRepoMacro) const
			{
				QString error;
				QSharedPointer<AL_IPXACTModels::Component const> const component = LoadRoot(&error);
				if (!component)
				{
					return FailVerilog(error);
				}

				ViewFileListResult fileResult;
				fileResult.Ok = true;
				// Flist lines filled while AppendTree reads each view's file sets. Added: 13.10.2026
				QStringList lines;
				QSet<QString> visited;
				AppendTree(
					component,
					_RootViewName,
					visited,
					fileResult,
					&lines,
					toolServer,
					nullptr,
					keepStoredRepoMacro);

				if (!fileResult.Ok)
				{
					return FailVerilog(fileResult.Error);
				}

				ViewVerilogPathListResult result;
				result.Ok = true;
				result.Lines = lines;
				return result;
			}

			//-----
			// Function: ViewFileList::AppendViewFiles()
			// Changed: 16.12.2026 — Forward keepStoredRepoMacro into each referenced file set.
			// Changed: 28.11.2026 — Path roots come from the caller's ToolServer.
			// Changed: 13.10.2026 — When verilogLines is set, append +incdir+ and Verilog
			// paths for the instantiation file sets and clear those lines on failure.
			// Date: 12.10.2026
			// Read only the file sets named by the view's component instantiation.
			//-----
			void ViewFileList::AppendViewFiles(
				QSharedPointer<AL_IPXACTModels::Component const> const& component,
				QString const& viewName,
				ViewFileListResult& result,
				QStringList* verilogLines,
				QSharedPointer<AL_Sim::Config::Item::ToolServer> const& toolServer,
				bool keepStoredRepoMacro) const
			{
				if (!result.Ok || !component)
				{
					return;
				}

				QSharedPointer<AL_IPXACTModels::View> const view = FindView(component, viewName);
				if (!view)
				{
					FailWalk(
						result,
						verilogLines,
						QStringLiteral("View is not in Project Design: %1 view=%2")
							.arg(component->getVlnv().toString(), viewName));
					return;
				}

				QString const instantiationName = view->getComponentInstantiationRef();
				if (instantiationName.isEmpty())
				{
					return;
				}

				QSharedPointer<AL_IPXACTModels::ComponentInstantiation> const instantiation =
					FindComponentInstantiation(component, instantiationName);
				if (!instantiation)
				{
					FailWalk(
						result,
						verilogLines,
						QStringLiteral("Component instantiation is not in component: %1 instantiation=%2")
							.arg(component->getVlnv().toString(), instantiationName));
					return;
				}

				QSharedPointer<QStringList> const fileSetRefs = instantiation->getFileSetReferences();
				if (!fileSetRefs || fileSetRefs->isEmpty())
				{
					return;
				}

				// Component directory and repo roots, shared by every file set of this view. Added: 13.10.2026
				QString baseDir;
				QString repoDesignDir;
				QString repoSimDir;
				QString repoImplDir;
				QString repoToolDir;
				// $(REPO_AWM) root for file and +incdir+ lines. Added: 28.11.2026
				QString repoAwmDir;
				if (verilogLines != nullptr)
				{
					ResolveVerilogPathRoots(
						component->getVlnv(),
						toolServer,
						&baseDir,
						&repoDesignDir,
						&repoSimDir,
						&repoImplDir,
						&repoToolDir,
						&repoAwmDir);
				}

				for (QString const& fileSetName : *fileSetRefs)
				{
					QSharedPointer<AL_IPXACTModels::FileSet> const fileSet = component->getFileSet(fileSetName);
					if (!fileSet)
					{
						FailWalk(
							result,
							verilogLines,
							QStringLiteral("File set is not in component: %1 fileSet=%2")
								.arg(component->getVlnv().toString(), fileSetName));
						return;
					}

					// Changed: 05.11.2026 — Stop the view walk when a file path cannot be resolved.
					// Changed: 13.10.2026 — Referenced file sets also emit +incdir+ and Verilog paths.
					if (verilogLines != nullptr)
					{
						AppendFileSetVerilogLines(
							fileSet,
							baseDir,
							repoDesignDir,
							repoSimDir,
							repoImplDir,
							repoToolDir,
							repoAwmDir,
							result,
							verilogLines,
							keepStoredRepoMacro);
						if (!result.Ok)
						{
							return;
						}
					}

					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::File>>> const files = fileSet->getFiles();
					if (!files)
					{
						continue;
					}

					for (QSharedPointer<AL_IPXACTModels::File> const& file : *files)
					{
						if (file)
						{
							result.Files.append(file);
						}
					}
				}
			}

			//-----
			// Function: ViewFileList::DesignComponents()
			// Date: 08.12.2026
			// Design-cache components whose view owns a design configuration.
			//-----
			ViewDesignComponentListResult ViewFileList::DesignComponents() const
			{
				ViewDesignComponentListResult listResult;
				QString error;
				QSharedPointer<AL_IPXACTModels::Component const> const component = LoadRoot(&error);
				if (!component)
				{
					listResult.Error = error;
					return listResult;
				}

				QSet<QString> visited;
				ViewFileListResult walk;
				walk.Ok = true;
				AppendTree(
					component,
					_RootViewName,
					visited,
					walk,
					nullptr,
					{},
					&listResult.Components);
				if (!walk.Ok)
				{
					listResult.Components.clear();
					listResult.Error = walk.Error;
					return listResult;
				}

				listResult.Ok = true;
				return listResult;
			}

			//-----
			// Function: ViewFileList::AppendTree()
			// Changed: 16.12.2026 — Forward keepStoredRepoMacro through the view walk.
			// Changed: 08.12.2026 — Record a design-cache component when its view's
			// design configuration resolves. Library instances stay out of that list.
			// Changed: 28.11.2026 — Forward the caller's ToolServer instead of isRemote.
			// Changed: 13.10.2026 — Forward verilogLines and isRemote, and clear lines on failure.
			// Date: 12.10.2026
			// Collect this view, then each instance under its design configuration.
			//-----
			void ViewFileList::AppendTree(
				QSharedPointer<AL_IPXACTModels::Component const> const& component,
				QString const& viewName,
				QSet<QString>& visited,
				ViewFileListResult& result,
				QStringList* verilogLines,
				QSharedPointer<AL_Sim::Config::Item::ToolServer> const& toolServer,
				QList<ViewDesignComponent>* designComponents,
				bool keepStoredRepoMacro) const
			{
				if (!result.Ok || !component)
				{
					return;
				}

				QString const visitKey = component->getVlnv().toString()
					+ QLatin1Char('\n')
					+ viewName;
				if (visited.contains(visitKey))
				{
					return;
				}
				visited.insert(visitKey);

				AppendViewFiles(component, viewName, result, verilogLines, toolServer, keepStoredRepoMacro);
				if (!result.Ok)
				{
					return;
				}

				QSharedPointer<AL_IPXACTModels::View> const view = FindView(component, viewName);
				if (!view || view->getDesignConfigurationInstantiationRef().isEmpty())
				{
					return;
				}

				QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> const instantiation =
					FindDesignConfigurationInstantiation(component, view->getDesignConfigurationInstantiationRef());
				if (!instantiation || !instantiation->getDesignConfigurationReference())
				{
					FailWalk(
						result,
						verilogLines,
						QStringLiteral("Design configuration instantiation is not in component: %1 instantiation=%2")
							.arg(component->getVlnv().toString(), view->getDesignConfigurationInstantiationRef()));
					return;
				}

				ResolvedDesignDocs const docs = ResolveDesignConfiguration(
					_ProjectDesignHandler,
					*instantiation->getDesignConfigurationReference());
				if (!docs.DesignConfiguration || !docs.Design)
				{
					FailWalk(
						result,
						verilogLines,
						QStringLiteral("Design configuration is not in Project Design: %1")
							.arg(instantiation->getDesignConfigurationReference()->toString()));
					return;
				}

				// Changed: 08.12.2026 — Only Project Design cache components are generated.
				if (designComponents != nullptr
					&& _ProjectDesignHandler
					&& _ProjectDesignHandler->containsInDesignCache(component->getVlnv()))
				{
					ViewDesignComponent item;
					item.Vlnv = component->getVlnv();
					item.Vlnv.setType(VLNV::COMPONENT);
					item.ViewName = viewName;
					designComponents->append(item);
				}

				QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance>>> const instances =
					docs.Design->getComponentInstances();
				if (!instances)
				{
					return;
				}

				for (QSharedPointer<AL_IPXACTModels::ComponentInstance> const& instance : *instances)
				{
					if (!result.Ok)
					{
						return;
					}
					if (!instance || !instance->getComponentRef() || !instance->getComponentRef()->isValid())
					{
						continue;
					}

					VLNV childVlnv = *instance->getComponentRef();
					childVlnv.setType(VLNV::COMPONENT);

					QSharedPointer<AL_IPXACTModels::Component const> childComponent;
					if (_ProjectDesignHandler && _ProjectDesignHandler->containsInDesignCache(childVlnv))
					{
						childComponent = _ProjectDesignHandler->getModelReadOnly(childVlnv)
							.dynamicCast<AL_IPXACTModels::Component const>();
					}
					else if (_ProjectLibraryHandler && _ProjectLibraryHandler->contains(childVlnv))
					{
						childComponent = _ProjectLibraryHandler->getModelReadOnly(childVlnv)
							.dynamicCast<AL_IPXACTModels::Component const>();
					}

					if (!childComponent)
					{
						FailWalk(
							result,
							verilogLines,
							QStringLiteral("Sub component is not in Project Design or Project Library: %1")
								.arg(childVlnv.toString()));
						return;
					}

					QString activeView = docs.DesignConfiguration->getActiveView(instance->getInstanceName());
					if (activeView.isEmpty())
					{
						QStringList const viewNames = childComponent->getViewNames();
						if (viewNames.isEmpty())
						{
							// Changed: 12.10.2026 — Share the warning text with NoViewFileSetSkippedMessage().
							// Changed: 12.10.2026 — No view means no file-set reference.
							// Warn on the log and skip this instance. Do not fail the walk.
							emit AwmSignal::GetInst()->signalLogWork(
								EWorkType::Design_ProjectDesign,
								ELogType::Warning,
								NoViewFileSetSkippedMessage(childVlnv, instance->getInstanceName()));
							continue;
						}
						activeView = viewNames.first();
					}

					AppendTree(
						childComponent,
						activeView,
						visited,
						result,
						verilogLines,
						toolServer,
						designComponents,
						keepStoredRepoMacro);
				}
			}

			//-----
			// Function: ViewFileList::AppendFileSetVerilogLines()
			// Changed: 16.12.2026 — keepStoredRepoMacro writes a stored $(REPO_*)/${REPO_*}
			// path without resolving it, and rewrites $(REPO_*) to ${REPO_*}.
			// Changed: 28.11.2026 — Pass repoAwmDir so $(REPO_AWM) expands instead of joining baseDir.
			// Changed: 05.11.2026 — An unresolved Verilog path fails the walk with the stored name.
			// Date: 13.10.2026
			// +incdir+ dependencies, then Verilog sources that are not include files.
			//-----
			void ViewFileList::AppendFileSetVerilogLines(
				QSharedPointer<AL_IPXACTModels::FileSet> const& fileSet,
				QString const& baseDir,
				QString const& repoDesignDir,
				QString const& repoSimDir,
				QString const& repoImplDir,
				QString const& repoToolDir,
				QString const& repoAwmDir,
				ViewFileListResult& result,
				QStringList* verilogLines,
				bool keepStoredRepoMacro) const
			{
				if (!fileSet || verilogLines == nullptr)
				{
					return;
				}

				// Changed: 16.12.2026 — A stored REPO_* dependency stays unresolved.
				// $(REPO_*) is written as ${REPO_*}. Other dependencies still resolve.
				if (keepStoredRepoMacro)
				{
					QSharedPointer<QStringList> const rawDependencies = fileSet->getDependencies();
					if (rawDependencies)
					{
						for (QString const& dependency : *rawDependencies)
						{
							QString pathPart = Local::StoredRepoMacroFlistPath(dependency);
							if (pathPart.isEmpty())
							{
								AL_IPXACTModels::File const dependencyFile(dependency);
								pathPart = dependencyFile.GetAbsolutePathFileName(
									baseDir,
									repoDesignDir,
									repoSimDir,
									repoImplDir,
									repoToolDir,
									repoAwmDir);
							}
							if (!pathPart.isEmpty())
							{
								// Changed: 16.12.2026 — A resolved dependency under REPO_AWM
								// is written as ${REPO_AWM}/remainder.
								verilogLines->append(QStringLiteral("+incdir+")
									+ Local::EncodeRepoAwmFlistPath(pathPart, repoAwmDir));
							}
						}
					}
				}
				else
				{
					QSharedPointer<QStringList> const depList = fileSet->GetDependenciesAbsolutePath(
						baseDir,
						repoDesignDir,
						repoSimDir,
						repoImplDir,
						repoToolDir,
						repoAwmDir);
					if (depList)
					{
						for (QString const& dependency : *depList)
						{
							verilogLines->append(QStringLiteral("+incdir+") + dependency);
						}
					}
				}

				QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::File>>> const files = fileSet->getFiles();
				if (!files)
				{
					return;
				}

				for (QSharedPointer<AL_IPXACTModels::File> const& file : *files)
				{
					if (file && file->isVerilogFile() && !file->isIncludeFile())
					{
						// Changed: 16.12.2026 — A stored REPO_* file name stays unresolved.
						// $(REPO_*) is written as ${REPO_*}. Flags stay in front of the path.
						// Other paths still resolve. An empty resolve fails the walk.
						QString const kept = keepStoredRepoMacro
							? Local::StoredRepoMacroFlistPath(file->name())
							: QString();
						if (!kept.isEmpty())
						{
							QString const flags = file->getFlags();
							QString const line = flags.isEmpty()
								? kept
								: flags + QLatin1Char(' ') + kept;
							verilogLines->append(line);
						}
						else
						{
							// Changed: 28.11.2026 — Expand $(REPO_AWM) with the tool-server awm root.
							// Changed: 05.11.2026 — Empty means a drive-letter absolute path.
							// Fail the walk instead of appending a blank flist line.
							QString const resolvedPath = file->GetAbsolutePathFileName(
								baseDir,
								repoDesignDir,
								repoSimDir,
								repoImplDir,
								repoToolDir,
								repoAwmDir);
							if (resolvedPath.isEmpty())
							{
								FailWalk(
									result,
									verilogLines,
									QStringLiteral("File path cannot be resolved: %1").arg(file->name()));
								return;
							}

							if (keepStoredRepoMacro)
							{
								// Changed: 16.12.2026 — A resolved file under REPO_AWM is written
								// as ${REPO_AWM}/remainder. Flags stay in front of the path.
								QString pathPart = resolvedPath;
								QString const flags = file->getFlags();
								if (!flags.isEmpty() && resolvedPath.startsWith(flags + QLatin1Char(' ')))
								{
									pathPart = resolvedPath.mid(flags.size() + 1);
								}
								pathPart = Local::EncodeRepoAwmFlistPath(pathPart, repoAwmDir);
								QString const line = flags.isEmpty()
									? pathPart
									: flags + QLatin1Char(' ') + pathPart;
								verilogLines->append(line);
							}
							else
							{
								verilogLines->append(resolvedPath);
							}
						}
					}
				}
			}

			//-----
			// Function: ViewFileList::ResolveVerilogPathRoots()
			// Changed: 28.11.2026 — Also store $(REPO_AWM) from the tool server or the local awm root.
			// Changed: 28.11.2026 — Project root and REPO directories come from the caller's ToolServer.
			// A null tool server keeps the local project directories.
			// Date: 13.10.2026
			// Design-cache directory first, then Project Library. Remote replaces the project root.
			//-----
			void ViewFileList::ResolveVerilogPathRoots(
				VLNV const& componentVlnv,
				QSharedPointer<AL_Sim::Config::Item::ToolServer> const& toolServer,
				QString* baseDir,
				QString* repoDesignDir,
				QString* repoSimDir,
				QString* repoImplDir,
				QString* repoToolDir,
				QString* repoAwmDir) const
			{
				if (baseDir == nullptr
					|| repoDesignDir == nullptr
					|| repoSimDir == nullptr
					|| repoImplDir == nullptr
					|| repoToolDir == nullptr
					|| repoAwmDir == nullptr)
				{
					return;
				}

				QString localDir;
				if (_ProjectDesignHandler && _ProjectDesignHandler->containsInDesignCache(componentVlnv))
				{
					localDir = _ProjectDesignHandler->getDirectoryPath(componentVlnv);
				}
				else if (_ProjectLibraryHandler && _ProjectLibraryHandler->contains(componentVlnv))
				{
					localDir = _ProjectLibraryHandler->getDirectoryPath(componentVlnv);
				}

				AwmProperties* props = AwmProperties::Inst();
				if (toolServer.isNull())
				{
					*baseDir = localDir;
					QSharedPointer<AL_Comm::Props::Project::Default_design const> const dDesign =
						props ? props->Project_Default_design() : QSharedPointer<AL_Comm::Props::Project::Default_design const>();
					QSharedPointer<AL_Comm::Props::Project::Default_sim const> const dSim =
						props ? props->Project_Default_sim() : QSharedPointer<AL_Comm::Props::Project::Default_sim const>();
					QSharedPointer<AL_Comm::Props::Project::Default_impl const> const dImpl =
						props ? props->Project_Default_impl() : QSharedPointer<AL_Comm::Props::Project::Default_impl const>();
					QSharedPointer<AL_Comm::Props::Project::Default_tool const> const dTool =
						props ? props->Project_Default_tool() : QSharedPointer<AL_Comm::Props::Project::Default_tool const>();
					QSharedPointer<AL_Comm::Props::Project::Default_awm const> const dAwm =
						props ? props->Project_Default_awm() : QSharedPointer<AL_Comm::Props::Project::Default_awm const>();
					*repoDesignDir = dDesign ? dDesign->Dir() : QString();
					*repoSimDir = dSim ? dSim->Dir() : QString();
					*repoImplDir = dImpl ? dImpl->Dir() : QString();
					*repoToolDir = dTool ? dTool->Dir() : QString();
					*repoAwmDir = dAwm ? dAwm->Dir() : QString();
				}
				else
				{
					// Changed: 28.11.2026 — Rewrite the component directory with ToolServer::Project_Default().
					const QString localProjectDir = (props && props->Project_Default())
						? props->Project_Default()->Dir()
						: QString();
					const QSharedPointer<AL_Comm::Props::Project::Default const> toolProject = toolServer->Project_Default();
					const QString toolProjectDir = toolProject ? toolProject->Dir() : QString();
					if (!localProjectDir.isEmpty() && !toolProjectDir.isEmpty())
					{
						*baseDir = localDir.replace(localProjectDir, toolProjectDir);
					}
					else
					{
						*baseDir = localDir;
					}

					const QSharedPointer<AL_Comm::Props::Project::Default_design const> dDesign = toolServer->Project_Default_design();
					const QSharedPointer<AL_Comm::Props::Project::Default_sim const> dSim = toolServer->Project_Default_sim();
					const QSharedPointer<AL_Comm::Props::Project::Default_impl const> dImpl = toolServer->Project_Default_impl();
					const QSharedPointer<AL_Comm::Props::Project::Default_tool const> dTool = toolServer->Project_Default_tool();
					const QSharedPointer<AL_Comm::Props::Project::Default_awm const> dAwm = toolServer->Project_Default_awm();
					*repoDesignDir = dDesign ? dDesign->Dir() : QString();
					*repoSimDir = dSim ? dSim->Dir() : QString();
					*repoImplDir = dImpl ? dImpl->Dir() : QString();
					*repoToolDir = dTool ? dTool->Dir() : QString();
					*repoAwmDir = dAwm ? dAwm->Dir() : QString();
				}
			}
		}
	}
}
