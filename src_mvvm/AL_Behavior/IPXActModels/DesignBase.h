#pragma once

#include <AL_Behavior/BuildOptionsH.h>

namespace AL_Behavior
{
	namespace IPXActModels
	{
		/*!
		 * Shared design lookup for typed design behaviors.
		 * Added: 16.12.2026
		 *
		 * The class cannot be constructed except by a derived type.
		 * Project design and project library handlers are stored for later reads.
		 */
		class AL_BEHAVIOR_EXPORT DesignBase
		{
		public:
			// Changed: 16.12.2026 — Filter by interface mode and physical port direction.
			/*!
			 * Physical ports on one instance whose bus type matches busIfVlnv.
			 * Added: 16.12.2026
			 *
			 * Each returned line is "busName physicalPort" in document order.
			 * Empty physical names are omitted. isPresent and names ending in _en are kept.
			 * interfaceMode keeps master, slave, or system. direction keeps in, out, or inout.
			 * all keeps every mode or direction. Mirrored modes and monitor stay only when mode is all.
			 *
			 * @param [in] designVlnv Component VLNV that owns the view.
			 * @param [in] viewName View whose design is searched.
			 * @param [in] instanceName Component instance name in that design.
			 * @param [in] busIfVlnv Bus definition VLNV. Only matching bus interfaces are read.
			 * @param [in] interfaceMode master, slave, system, or all. Compared without case.
			 * @param [in] direction in, out, inout, or all. Compared without case.
			 * @param [out] error English failure text. Cleared on success. May be null.
			 * @return Port lines. Empty when error is set.
			 */
			QStringList GetBusInterfacePhysicalPortNames(
				VLNV const& designVlnv,
				QString const& viewName,
				QString const& instanceName,
				VLNV const& busIfVlnv,
				QString const& interfaceMode,
				QString const& direction,
				QString* error) const;

			/*!
			 * Hierarchical instance paths that use componentVlnv under designRootVlnv.
			 * Added: 16.12.2026
			 *
			 * The first hierarchical view of the design root is opened. Each returned
			 * line is an instance path such as "u_parent/u_child" in document order.
			 * The design root itself is not an instance and is not returned.
			 * The same design under another instance is searched again. A design already
			 * on the current path is not entered again.
			 *
			 * @param [in] designRootVlnv Component VLNV that owns the top design.
			 * @param [in] componentVlnv Component VLNV to match on each componentRef.
			 * @param [out] error English failure text. Cleared on success. May be null.
			 * @return Instance paths. Empty when error is set, or when no instance matches.
			 */
			QStringList GetComponentInstancePaths(
				VLNV const& designRootVlnv,
				VLNV const& componentVlnv,
				QString* error) const;

			virtual ~DesignBase() = 0;

		protected:
			/*!
			 * Store the handlers used to open a component view design.
			 * Added: 16.12.2026
			 *
			 * @param [in] projectDesignHandler Handler that owns the open design models.
			 * @param [in] projectLibraryHandler Handler that owns the project library.
			 */
			DesignBase(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);

			//! Open design cache. Added: 16.12.2026
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
			//! Project library. Added: 16.12.2026
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;
		};
	}
}
