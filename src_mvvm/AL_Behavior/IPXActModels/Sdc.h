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

			/*!
			 * Find the TOP design that stores awm:sdc for the clicked design.
			 * Added: 14.12.2026
			 *
			 * A design that already has awm:sdc is returned as given. Otherwise the
			 * design with awm:sdc whose hierarchy contains the clicked design is used.
			 * When none has awm:sdc, the root design that contains the clicked design is used.
			 *
			 * @param [in] design Clicked diagram design, or null.
			 * @return TOP design that stores awm:sdc. The clicked design when no TOP is found.
			 */
			QSharedPointer<AL_IPXACTModels::Design> FindSdcDesign(
				QSharedPointer<AL_IPXACTModels::Design> const& design) const;

			/*!
			 * Copy awm:sdc from one design to another.
			 * Added: 14.12.2026
			 *
			 * Replaces the target awm:sdc with a clone of the source awm:sdc.
			 * Does nothing when either design is null or both are the same object.
			 *
			 * @param [in] source Design that currently holds awm:sdc.
			 * @param [in] target Design that receives the copied awm:sdc.
			 */
			void CopySdc(
				QSharedPointer<AL_IPXACTModels::Design> const& source,
				QSharedPointer<AL_IPXACTModels::Design> const& target) const;

			// Changed: 14.12.2026 — Write awm:sdc on the TOP design. physicalPort and objectInstanceHier are TOP-root paths. pinRef is clockName.
			// Changed: 12.12.2026 — Also store RST_SYNC_FF_OBJ and IDEAL_NET_OBJ. Those pins do not need a clock name.
			// Changed: 11.12.2026 — facade is FacadeOnePhysicalPin. Items store pinRef, not the pin columns.
			/*!
			 * Store the facade rows in design/vendorExtensions/awm:sdc.
			 * Added: 10.12.2026
			 *
			 * A null row is left unchanged. An empty SDC column skips that item.
			 * sourceIdx 0 is stored. freqMHz 0 and divide 0 are treated as empty.
			 * The shared ClockPin is written as awm:clockPin. Items store pinRef.
			 * objectInstanceHier is the TOP-root path and stays on the pin.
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

			// Changed: 14.12.2026 — Read awm:sdc from the TOP design. Match the TOP-root physicalPort. pinRef is clockName.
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

			// Changed: 16.12.2026 — CASE ANALYSIS writes reset false-path report puts and one
			// asynchronous set_clock_groups built from CLK_IN_INFO clock names.
			// Changed: 16.12.2026 — IP_CLK_KEY is the CMU_OUT ipClkKey; pinRef when that attribute is empty.
			// Changed: 16.12.2026 — Resolve instance IP_ID for clock portMap isPresent; bridge master→slave
			//        clock physicals so QSPI/SPI wrap combiner/splitter reach CMU_OUT.
			// Changed: 15.12.2026 — IP_CLK_KEY is create_clock -name from the IP SDC; physical port is the fallback.
			// Changed: 15.12.2026 — After environment tables, rewrite pin paths with find_leaf_cell_outpin;
			//        emit CMU_DIV_SRC_NUM and CMU_OUT_SRC_NUM; prefix create_* puts with [SDC report].
			// Changed: 14.12.2026 — Write stored CMU_OUT sourceIdx and TOP awm:IO_INFO, including delay and option columns.
			// Changed: 14.12.2026 — Read awm:sdc from the chip design only. Stored paths are already TOP-root paths.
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
			 * Reads awm:sdc from the selected view design. Stored SDC columns from CLK_IN_INFO,
			 * CMU_DIV_SRC_INFO, CMU_DIV_INFO, CMU_OUT_SRC_INFO, and CMU_OUT_INFO
			 * are written. pinRef is expanded to the clock pin columns. An empty objectType
			 * is get_ports when the pin path has no slash, otherwise get_pins.
			 * CMU_OUT sourceIdx is the stored index. Stored paths are already TOP-root paths.
			 * The design XML is not changed.
			 * IP_INST_LIST has one row per sdc file in a component instantiation file set.
			 * Clock ports come from asicland:if_clock:clock:1.0 (names ending in _en omitted),
			 * filtered by the instance IP_ID isPresent (for example qspi0_hclk when IP_ID is 0), and
			 * are traced through the chip into CMU_TOP for TOP_CLK_NAME. Trace crosses a component
			 * master clock bus onto a slave bus when the physical names match, form an i_/o_ pair,
			 * or each side has a single non-_en clock (combiner/splitter/clk_buf). IP_CLK_KEY is the
			 * CMU_OUT ipClkKey of that TOP clock. When ipClkKey is empty, the TOP clock name (pinRef)
			 * is the key.
			 * IO_INFO is the TOP design awm:IO_INFO list: direction, physicalPort, baseClock,
			 * minDelay, maxDelay, and extraOpt. A missing minDelay is 0.0 and a missing maxDelay is 5.0.
			 * RST_SYNC_FF_OBJ and IDEAL_NET_OBJ are the pins marked on the TOP design port map.
			 * SYNC_2FF instances are not collected automatically.
			 * The file starts with the sample version block and ends with the sample clock, IO, exception, and ideal-network commands.
			 * CASE ANALYSIS writes set_false_path for RST_SYNC_FF_OBJ and one asynchronous set_clock_groups from CLK_IN_INFO clock names.
			 * After the environment tables, Find Leafcell output rewrites get_pins paths via find_leaf_cell_outpin
			 * (see doc/SDC/ROA/ROA_TOP_261215.sdc). CMU_DIV_SRC_NUM and CMU_OUT_SRC_NUM are written with the SRC tables.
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
