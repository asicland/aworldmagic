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
			 * Delete Project Design Component + Design + DesignConfiguration and folder.
			 * Added: 17.09.2026
			 *
			 * Mirrors ROA CreateProjectDesignComponent replace-existing removal.
			 * RemoveLibraryObjects must run on the GUI thread (tree QObject affinity).
			 * RemoveDesignFolder is Concurrent-safe file I/O.
			 */
			class DeleteDesign : public AL_Interface::BehaviorIPXact_ProjectDesignDelete
			{
			private:
				//! Project Design library handler. Added: 17.09.2026
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;

			public:
				explicit DeleteDesign(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler);

				/*!
				 * Remove Component / name.design / name.designcfg from the handler (GUI thread).
				 * Added: 17.09.2026
				 * Changed: 17.09.2026 — GUI-only; Concurrent must not call removeObject.
				 */
				AL_Interface::DeleteDesignResult RemoveLibraryObjects(
					VLNV const& componentVlnv,
					std::function<void(int done, int total, QString const& status)> progress) override;

				/*!
				 * Remove designs_vlnv folder (Concurrent-safe).
				 * Added: 17.09.2026
				 */
				AL_Interface::DeleteDesignResult RemoveDesignFolder(
					VLNV const& componentVlnv,
					std::function<void(int done, int total, QString const& status)> progress) override;
			};
		}
	}
}
