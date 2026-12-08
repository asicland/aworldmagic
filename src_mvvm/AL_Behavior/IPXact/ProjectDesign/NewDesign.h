#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
	namespace IPXact
	{
		namespace ProjectDesign
		{
			/*!
			 * Create Project Design Component + Design + DesignConfiguration set.
			 * Added: 17.09.2026
			 *
			 * Core algorithm formerly in Project::CreateDesign (MassMgr). Handler-bound
			 * like ComponentExcel / CopyToDesign for Busy + QtConcurrent callers.
			 */
			class NewDesign : public AL_Interface::BehaviorIPXact_ProjectDesignNew
			{
			private:
				//! Project Design library handler. Added: 17.09.2026
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;

			public:
				explicit NewDesign(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler);

				/*!
				 * Create Component / name.design / name.designcfg under Project Design.
				 * Added: 17.09.2026
				 */
				AL_Interface::NewDesignResult Create(
					VLNV const& componentVlnv,
					std::function<void(int done, int total, QString const& status)> progress) override;

				/*!
				 * Create a Design Wrapper around a cloned Project Library Component.
				 * Changed: 05.11.2026 — The wrapper file set is a new set named fileSet. It does not copy the source file list. The Verilog file is library_componentName.v and the module name is library_componentName.
				 * Changed: 05.11.2026 — Copy source file sets and one component instantiation onto the new component. The hierarchical view references that instantiation, and the instantiation references file sets that contain Verilog.
				 * Added: 27.10.2026
				 *
				 * @param [in] componentVlnv New Project Design Component VLNV.
				 * @param [in] sourceComponent Cloned Project Library Component.
				 * @param [in] progress Optional (done, total, status) callback.
				 */
				AL_Interface::NewDesignResult CreateWrapper(
					VLNV const& componentVlnv,
					QSharedPointer<AL_IPXACTModels::Component> sourceComponent,
					std::function<void(int done, int total, QString const& status)> progress) override;
			};
		}
	}
}
