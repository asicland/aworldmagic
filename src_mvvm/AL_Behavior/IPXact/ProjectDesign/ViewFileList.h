#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Sim/Header.h>

namespace AL_Behavior
{
	namespace IPXact
	{
		namespace ProjectDesign
		{
			/*!
			 * Files collected from one view, or the error that stopped the walk.
			 * Added: 12.10.2026
			 */
			struct ViewFileListResult
			{
				//! False when the root or a required child cannot be resolved. Added: 12.10.2026
				bool Ok = false;

				//! English error sentence. Empty when Ok is true. Added: 12.10.2026
				QString Error;

				//! IP-XACT files from the view file sets, in walk order. Added: 12.10.2026
				QList<QSharedPointer<AL_IPXACTModels::File const>> Files;
			};

			/*!
			 * Verilog flist lines from one view tree, or the error that stopped the walk.
			 * Added: 13.10.2026
			 *
			 * Lines are +incdir+ dependencies and Verilog source paths from the file
			 * sets named by each view's component instantiation.
			 */
			struct ViewVerilogPathListResult
			{
				//! False when the root or a required child cannot be resolved. Added: 13.10.2026
				bool Ok = false;

				//! English error sentence. Empty when Ok is true. Added: 13.10.2026
				QString Error;

				//! Flist lines in walk order. Empty when Ok is false. Added: 13.10.2026
				QStringList Lines;
			};

			/*!
			 * Log line for a child component that has no view, so its file sets are skipped.
			 * Added: 12.10.2026
			 *
			 * The same text is parsed by NoViewFileSetSkippedVlnv().
			 *
			 * @param [in] componentVlnv Child component VLNV.
			 * @param [in] instanceName Design instance name.
			 * @return Warning text written to the Project Design log.
			 */
			AL_BEHAVIOR_EXPORT QString NoViewFileSetSkippedMessage(
				VLNV const& componentVlnv,
				QString const& instanceName);

			/*!
			 * Read the component VLNV from a NoViewFileSetSkippedMessage() line.
			 * Added: 12.10.2026
			 *
			 * @param [in] message Log line.
			 * @param [out] componentVlnv Set when the line matches. Unchanged otherwise.
			 * @return True when message is that warning and the VLNV is valid.
			 */
			AL_BEHAVIOR_EXPORT bool NoViewFileSetSkippedVlnv(
				QString const& message,
				VLNV* componentVlnv);

			/*!
			 * One Project Design component whose view owns a design configuration.
			 * Added: 08.12.2026
			 */
			struct ViewDesignComponent
			{
				//! Component VLNV in the Project Design cache. Added: 08.12.2026
				VLNV Vlnv;

				//! View used to reach that component's design. Added: 08.12.2026
				QString ViewName;
			};

			/*!
			 * Design components under one view, or the error that stopped the walk.
			 * Added: 08.12.2026
			 */
			struct ViewDesignComponentListResult
			{
				//! False when the root or a required child cannot be resolved. Added: 08.12.2026
				bool Ok = false;

				//! English error sentence. Empty when Ok is true. Added: 08.12.2026
				QString Error;

				//! Design-cache components in walk order. Empty when Ok is false. Added: 08.12.2026
				QList<ViewDesignComponent> Components;
			};

			/*!
			 * Files of one Project Design component view, and of the views under it.
			 * Added: 12.10.2026
			 *
			 * A view contributes files only through its component instantiation file
			 * set references. Component file sets that the instantiation does not name
			 * are ignored. Child components may come from Project Library when they
			 * are not in the Project Design cache. The root must be in that cache.
			 */
			class AL_BEHAVIOR_EXPORT ViewFileList
			{
			public:
				/*!
				 * Bind the handlers and the root view used by both list methods.
				 * Added: 12.10.2026
				 *
				 * @param [in] projectDesignHandler Open project's design handler.
				 * @param [in] projectLibraryHandler Open project's library handler.
				 * @param [in] rootVlnv Root component. Type is forced to COMPONENT.
				 * @param [in] rootViewName View on the root component.
				 */
				ViewFileList(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler,
					VLNV const& rootVlnv,
					QString const& rootViewName);

				/*!
				 * Files named by the root view's component instantiation.
				 * Added: 12.10.2026
				 *
				 * @return Ok and the files. Ok is false when the root component or view is missing.
				 */
				ViewFileListResult RootFileList() const;

				/*!
				 * Root view files, then the same collection for every child view.
				 * Added: 12.10.2026
				 *
				 * Descent follows a design configuration instantiation only.
				 * A child with no active view uses its first view name.
				 * A repeated component VLNV and view stops that branch.
				 *
				 * @return Ok and the files. A root failure returns no child files.
				 */
				ViewFileListResult AllFileList() const;

				// Changed: 16.12.2026 — A resolved path under REPO_AWM is written as ${REPO_AWM}/remainder.
				// Changed: 16.12.2026 — keepStoredRepoMacro writes a stored $(REPO_*)/${REPO_*}
				// path without resolving it, and rewrites $(REPO_*) to ${REPO_*}.
				// Changed: 28.11.2026 — Path roots come from the caller's ToolServer.
				/*!
				 * Verilog flist lines for the root view and every child view under it.
				 * Added: 13.10.2026
				 *
				 * Descent matches AllFileList(). Each referenced file set contributes
				 * +incdir+ dependency paths, then Verilog files that are not includes.
				 * Paths use the component directory. toolServer selects the project
				 * root and the $(REPO_*) directories.
				 *
				 * @param [in] toolServer Loaded tool server. A null pointer keeps the local project directories.
				 * @param [in] keepStoredRepoMacro When true, a path that already starts with
				 *        $(REPO_*) or ${REPO_*} is not resolved. $(REPO_*) is written as ${REPO_*}.
				 *        A resolved path under REPO_AWM is written as ${REPO_AWM}/remainder.
				 * @return Ok and the lines. A root failure returns no lines.
				 */
				ViewVerilogPathListResult AllVerilogPathFileList(
					QSharedPointer<AL_Sim::Config::Item::ToolServer> const& toolServer,
					bool keepStoredRepoMacro = false) const;

				/*!
				 * Project Design components under the root view that own a design.
				 * Added: 08.12.2026
				 *
				 * Descent matches AllFileList(). A component is included only when it
				 * is in the Project Design cache and its view names a design
				 * configuration. Project Library instances are walked but not listed.
				 *
				 * @return Ok and the components. A root failure returns no components.
				 */
				ViewDesignComponentListResult DesignComponents() const;

			private:
				/*!
				 * Load the root component from the Project Design cache.
				 * Added: 12.10.2026
				 *
				 * @param [out] error Set when the handler or component is missing.
				 * @return The component, or null when error is set.
				 */
				QSharedPointer<AL_IPXACTModels::Component const> LoadRoot(QString* error) const;

				// Changed: 16.12.2026 — Forward keepStoredRepoMacro so synthesis flist lines
				// keep a stored REPO_* macro and write $(REPO_*) as ${REPO_*}.
				// Changed: 28.11.2026 — Forward the caller's ToolServer instead of isRemote.
				// Changed: 13.10.2026 — Optional verilogLines collects flist paths during the same descent.
				/*!
				 * Append one view's instantiation files, then its child views.
				 * Added: 12.10.2026
				 *
				 * @param [in] component Component that owns the view.
				 * @param [in] viewName View to read.
				 * @param [in,out] visited Component VLNV and view names already collected.
				 * @param [in,out] result Files and the first error.
				 * @param [in,out] verilogLines Optional flist lines. Null keeps file-only collection.
				 * @param [in] toolServer Loaded tool server used when verilogLines is set. Null keeps local directories.
				 * @param [in] keepStoredRepoMacro When true, a stored $(REPO_*)/${REPO_*} path is not resolved.
				 */
				// Changed: 08.12.2026 — designComponents records design-cache components
				// whose view resolves a design configuration.
				void AppendTree(
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QString const& viewName,
					QSet<QString>& visited,
					ViewFileListResult& result,
					QStringList* verilogLines = nullptr,
					QSharedPointer<AL_Sim::Config::Item::ToolServer> const& toolServer = {},
					QList<ViewDesignComponent>* designComponents = nullptr,
					bool keepStoredRepoMacro = false) const;

				// Changed: 16.12.2026 — Forward keepStoredRepoMacro into each referenced file set.
				// Changed: 28.11.2026 — Forward the caller's ToolServer instead of isRemote.
				// Changed: 13.10.2026 — Optional verilogLines collects flist paths from referenced file sets.
				/*!
				 * Append files referenced by one view. Does not walk children.
				 * Added: 12.10.2026
				 *
				 * @param [in] component Component that owns the view.
				 * @param [in] viewName View whose component instantiation is read.
				 * @param [in,out] result Files and the first error.
				 * @param [in,out] verilogLines Optional flist lines. Null keeps file-only collection.
				 * @param [in] toolServer Loaded tool server used when verilogLines is set. Null keeps local directories.
				 * @param [in] keepStoredRepoMacro When true, a stored $(REPO_*)/${REPO_*} path is not resolved.
				 */
				void AppendViewFiles(
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QString const& viewName,
					ViewFileListResult& result,
					QStringList* verilogLines = nullptr,
					QSharedPointer<AL_Sim::Config::Item::ToolServer> const& toolServer = {},
					bool keepStoredRepoMacro = false) const;

				// Changed: 16.12.2026 — keepStoredRepoMacro leaves a stored REPO_* path unresolved
				// and rewrites a leading $(REPO_*) prefix to ${REPO_*}.
				// Changed: 28.11.2026 — repoAwmDir resolves $(REPO_AWM) on file and +incdir+ lines.
				// Changed: 05.11.2026 — result receives FailWalk when a source path cannot be resolved.
				/*!
				 * Append +incdir+ and Verilog path lines for one referenced file set.
				 * Added: 13.10.2026
				 *
				 * @param [in] fileSet File set named by the view instantiation.
				 * @param [in] baseDir Component directory, already remote-rewritten when needed.
				 * @param [in] repoDesignDir $(REPO_DESIGN) root.
				 * @param [in] repoSimDir $(REPO_SIM) root.
				 * @param [in] repoImplDir $(REPO_IMPL) root.
				 * @param [in] repoToolDir $(REPO_TOOL) root.
				 * @param [in] repoAwmDir $(REPO_AWM) root. Empty leaves that macro unexpanded.
				 * @param [in,out] result Set failed when a Verilog path cannot be resolved.
				 * @param [in,out] verilogLines Flist lines for this walk.
				 * @param [in] keepStoredRepoMacro When true, a stored $(REPO_*)/${REPO_*} path is not resolved.
				 */
				void AppendFileSetVerilogLines(
					QSharedPointer<AL_IPXACTModels::FileSet> const& fileSet,
					QString const& baseDir,
					QString const& repoDesignDir,
					QString const& repoSimDir,
					QString const& repoImplDir,
					QString const& repoToolDir,
					QString const& repoAwmDir,
					ViewFileListResult& result,
					QStringList* verilogLines,
					bool keepStoredRepoMacro) const;

				// Changed: 28.11.2026 — Also writes repoAwmDir from the tool server or the local awm root.
				// Changed: 28.11.2026 — Roots come from toolServer. A null tool server keeps the local directories.
				/*!
				 * Component directory and $(REPO_*) roots for Verilog path lines.
				 * Added: 13.10.2026
				 *
				 * The directory comes from the Project Design cache when the component
				 * is there, otherwise from the Project Library. toolServer selects the
				 * project root used to rewrite that directory and the repo directories.
				 *
				 * @param [in] componentVlnv Component that owns the file set.
				 * @param [in] toolServer Loaded tool server. A null pointer keeps the local project directories.
				 * @param [out] baseDir Component directory.
				 * @param [out] repoDesignDir $(REPO_DESIGN) root.
				 * @param [out] repoSimDir $(REPO_SIM) root.
				 * @param [out] repoImplDir $(REPO_IMPL) root.
				 * @param [out] repoToolDir $(REPO_TOOL) root.
				 * @param [out] repoAwmDir $(REPO_AWM) root. Empty when that object is missing.
				 */
				void ResolveVerilogPathRoots(
					VLNV const& componentVlnv,
					QSharedPointer<AL_Sim::Config::Item::ToolServer> const& toolServer,
					QString* baseDir,
					QString* repoDesignDir,
					QString* repoSimDir,
					QString* repoImplDir,
					QString* repoToolDir,
					QString* repoAwmDir) const;

				//! Project Design handler. Added: 12.10.2026
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
				//! Project Library handler for child components outside the design cache. Added: 12.10.2026
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;
				//! Root component VLNV. Added: 12.10.2026
				VLNV _RootVlnv;
				//! Root view name. Added: 12.10.2026
				QString _RootViewName;
			};
		}
	}
}
