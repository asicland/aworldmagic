#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Sim/Header.h>
#include <IPXACTModels/Design/ComponentInstance.h>
#include <IPXACTModels/Design/Design.h>
#include <KactusAPI/ProjectDesignHandler.h>

namespace AL_AwmApi
{
	class ProjectLibraryHandler;
}

namespace AL_Behavior
{
	namespace IPXActModels
	{
		/*!
		 * Apply one port-map SDC facade onto a design's in-memory awm:sdc.
		 * Added: 10.12.2026
		 *
		 * Does not write the design file. The caller marks the open design tab
		 * modified so the existing Save path writes the vendor extension.
		 */
		class AL_BEHAVIOR_EXPORT Sdc
		{
		public:
			/*!
			 * Store the design handler used to find an instance's design.
			 * Added: 10.12.2026
			 *
			 * @param [in] projectDesignHandler Handler that owns the open design models.
			 */
			explicit Sdc(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler);

			/*!
			 * Find the design whose component-instance list contains the pointer.
			 * Added: 10.12.2026
			 *
			 * Does not change the design. A null instance is the top interface and
			 * cannot be matched.
			 *
			 * @param [in] componentInstance Design component instance, or null.
			 * @return The owning design, or null.
			 */
			QSharedPointer<AL_IPXACTModels::Design> FindDesign(
				AL_IPXACTModels::ComponentInstance* componentInstance) const;

			// Changed: 12.12.2026 — Also store RST_SYNC_FF_OBJ and IDEAL_NET_OBJ. Those pins do not need a clock name.
			// Changed: 11.12.2026 — facade is FacadeOnePhysicalPin. Items store pinRef, not the pin columns.
			/*!
			 * Store the facade rows in design/vendorExtensions/awm:sdc.
			 * Added: 10.12.2026
			 *
			 * A null row is left unchanged. An empty SDC column skips that item.
			 * sourceIdx 0 is stored. freqMHz 0 and divide 0 are treated as empty.
			 * The shared ClockPin is written as awm:clockPin. Items store pinRef.
			 * objectInstanceHier is instanceName/physicalPort and stays on the pin.
			 * RST_SYNC_FF_OBJ and IDEAL_NET_OBJ keep objectInstanceHier on the item.
			 * Those two rows are stored when the clock name is empty.
			 *
			 * @param [in] design Design that owns the instance.
			 * @param [in] componentInstance Design component instance.
			 * @param [in] facade One clock pin and the SDC rows for this port map.
			 * @return True when a pin or an item was added or its attributes changed.
			 */
			bool ApplyPortMap(
				QSharedPointer<AL_IPXACTModels::Design> const& design,
				AL_IPXACTModels::ComponentInstance* componentInstance,
				QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> const& facade) const;

			// Changed: 12.12.2026 — Also read RST_SYNC_FF_OBJ and IDEAL_NET_OBJ for this port map.
			// Changed: 11.12.2026 — Return FacadeOnePhysicalPin. pinRef selects the one ClockPin.
			/*!
			 * Read the facade rows stored for one port map.
			 * Added: 10.12.2026
			 *
			 * Does not change the design. A missing list or item stays a null row.
			 * The returned facade is never null, so the dialog can keep this pointer
			 * when the user does not edit the card. One ClockPin is shared by the rows.
			 *
			 * @param [in] design Design that owns the instance, or null.
			 * @param [in] componentInstance Design component instance, or null.
			 * @param [in] logicalPort Logical name cell text, including a range.
			 * @param [in] physicalPort Physical name cell text, including a range.
			 * @return Facade for this port map. The pin and every row are null when nothing is stored.
			 */
			QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> ReadPortMap(
				QSharedPointer<AL_IPXACTModels::Design> const& design,
				AL_IPXACTModels::ComponentInstance* componentInstance,
				QString const& logicalPort,
				QString const& physicalPort) const;

			// Changed: 12.12.2026 — Write the sample header and the command block around the environment tables.
			// Changed: 12.12.2026 — Write RST_SYNC_FF_OBJ and IDEAL_NET_OBJ from pins marked on the port map.
			// Changed: 12.12.2026 — Also write RST_SYNC_FF_OBJ with one CDN path per SYNC_2FF instance.
			// Changed: 12.12.2026 — Also write IO_INFO for top_if boundary ports, with inout split into in and out.
			// Changed: 12.12.2026 — Also write IP_INST_LIST for instantiation file sets whose fileType is sdc.
			// Changed: 11.12.2026 — Expand pinRef to clock name, object type, and path when writing Tcl.
			// Changed: 11.12.2026 — Also write CMU_DIV_SRC_INFO, CMU_DIV_INFO, CMU_OUT_SRC_INFO, and CMU_OUT_INFO.
			/*!
			 * Write [VLNV name].sdc beside the chip component XML.
			 * Added: 10.12.2026
			 *
			 * Walks the selected view design, then each component instance's
			 * componentRef and that component's first hierarchical view. A design
			 * VLNV already visited is skipped. Stored SDC columns from CLK_IN_INFO,
			 * CMU_DIV_SRC_INFO, CMU_DIV_INFO, CMU_OUT_SRC_INFO, and CMU_OUT_INFO
			 * are written. pinRef is expanded to the clock pin columns. The design XML is not changed.
			 * IP_INST_LIST has one row per sdc file in a component instantiation file set.
			 * Its clock pairs are physical ports on asicland:if_clock:clock:1.0, except
			 * names ending in _en, traced through the chip into CMU_TOP.
			 * IO_INFO has one row per physical port of asicland:interface:top_if:1.0.
			 * An inout port is written as an in row and an out row. The base clock
			 * is a generated CLK_IN_INFO name found by tracing the port.
			 * RST_SYNC_FF_OBJ and IDEAL_NET_OBJ are the pins marked on each design's port map.
			 * The stored path is prefixed with the chip instance path. SYNC_2FF instances are not collected automatically.
			 * The file starts with the sample version block and ends with the sample clock, IO, exception, and ideal-network commands.
			 * The empty non-peri SDC list is written between IP_INST_LIST and IO_INFO.
			 *
			 * @param [in] projectLibraryHandler Project library used when a document
			 *        is not in the design handler.
			 * @param [in] componentVlnv Chip component chosen in the card.
			 * @param [in] viewName View chosen in the card.
			 * @param [out] errorMessage Failure text. Cleared on success. May be null.
			 * @return True when the SDC file was written.
			 */
			bool GenerateTopSdc(
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
				VLNV const& componentVlnv,
				QString const& viewName,
				QString* errorMessage) const;

			//! One component file whose fileType is sdc. Added: 12.12.2026
			struct ComponentSdcFile
			{
				//! Component that owns the file. Added: 12.12.2026
				VLNV _ComponentVlnv;
				//! File name stored in the file set. Macros are not resolved. Added: 12.12.2026
				QString _FileName;
			};

			/*!
			 * List project-library component files whose fileType is sdc.
			 * Added: 12.12.2026
			 *
			 * Walks component documents only. A file is included when one of its
			 * file types equals sdc, ignoring case. The stored file name is kept
			 * as written. A null handler returns an empty list.
			 *
			 * @param [in] projectLibraryHandler Open project library.
			 * @return Matching files in library and file-set order.
			 */
			QVector<ComponentSdcFile> ListComponentSdcFiles(
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler) const;

		private:
			//! Handler used by FindDesign. Added: 10.12.2026
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
		};
	}
}
