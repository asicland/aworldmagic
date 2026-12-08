#pragma once

#include <AL_Behavior/BuildOptionsH.h>

namespace AL_Behavior
{
	namespace IPXact
	{
		namespace ProjectDesign
		{
			/*!
			 * Shell text produced by ViewsDisplay::Run().
			 * Added: 12.10.2026
			 */
			struct ViewsDisplayResult
			{
				//! False when the component cannot be listed. Added: 12.10.2026
				bool Ok = false;

				//! Full Designer Shell text, or the error sentence when Ok is false. Added: 12.10.2026
				QString Text;
			};

			/*!
			 * List view names of a Project Design component.
			 * Added: 12.10.2026
			 *
			 * With recursive set, each hierarchical view also lists the design's
			 * component instances and the view name selected for each instance.
			 * Document lookup uses ProjectDesignHandler::getModelReadOnly() so a
			 * missing child does not raise a UI error.
			 * Exported because Designer Shell in AL_ViewModel constructs this type
			 * across the AL_Behavior DLL boundary.
			 */
			class AL_BEHAVIOR_EXPORT ViewsDisplay
			{
			public:
				/*!
				 * Bind the Project Design handler used for every document lookup.
				 * Added: 12.10.2026
				 *
				 * @param [in] projectDesignHandler Open project's design handler.
				 *        Library componentRefs are resolved by that handler's
				 *        existing Project Library fallback.
				 */
				explicit ViewsDisplay(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler);

				/*!
				 * Build the view listing for one component VLNV.
				 * Added: 12.10.2026
				 *
				 * The VLNV must be a component in the Project Design cache.
				 * An empty view list still succeeds and returns the VLNV line only.
				 *
				 * @param [in] componentVlnv Component to list. Type is forced to COMPONENT.
				 * @param [in] recursive When true, walk design instances of hierarchical views.
				 * @return Ok and the shell text. Ok is false when the handler or component is missing.
				 */
				ViewsDisplayResult Run(VLNV const& componentVlnv, bool recursive) const;

			private:
				/*!
				 * Append design instances of one hierarchical view, then descend.
				 * Added: 12.10.2026
				 *
				 * @param [in] component Component that owns the view.
				 * @param [in] viewName View whose design is listed.
				 * @param [in] depth Indent depth of the instance lines (two spaces each).
				 * @param [in,out] visited Path keys of component VLNV, a newline, and view name.
				 *        A key already on the path prints cycle. The key is removed on return.
				 * @param [in,out] lines Output lines without a trailing newline on the list.
				 */
				void AppendInstances(
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QString const& viewName,
					int depth,
					QSet<QString>& visited,
					QStringList& lines) const;

				//! Project Design library handler. Added: 12.10.2026
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
			};
		}
	}
}
