#pragma once

#include <AL_Sim/SDC/Property_in_DesignXml/ClkInInfo.h>
#include <AL_Sim/SDC/Property_in_DesignXml/CmuDivInfo.h>
#include <AL_Sim/SDC/Property_in_DesignXml/CmuDivSrcInfo.h>
#include <AL_Sim/SDC/Property_in_DesignXml/CmuOutInfo.h>
#include <AL_Sim/SDC/Property_in_DesignXml/CmuOutSrcInfo.h>
#include <AL_Sim/SDC/Property_in_DesignXml/IdealNetObj.h>
#include <AL_Sim/SDC/Property_in_DesignXml/RstSyncFfObj.h>

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			// Changed: 12.12.2026 — Also hold RST_SYNC_FF_OBJ and IDEAL_NET_OBJ for the same physical port.
			/*!
			 * Five SDC rows for one physical port, plus that port's one ClockPin.
			 * Added: 10.12.2026
			 *
			 * The five rows that are present share _ClockPin. This object does not
			 * store the design-wide ClockPins list.
			 */
			class AL_SIM_EXPORT FacadeOnePhysicalPin
			{
			public:
				// Changed: 12.12.2026 — Also store the reset-sync pin and the ideal-network pin.
				// Changed: 11.12.2026 — Renamed from Facade. Holds one ClockPin, not the design pin list.
				/*!
				 * Store one pin and the five SDC rows.
				 * Added: 10.12.2026
				 *
				 * A null pointer is kept. The rows should receive the same clockPin.
				 *
				 * @param [in] clockPin The physical port's clock pin.
				 * @param [in] clkInInfo CLK_IN_INFO row.
				 * @param [in] cmuDivInfo CMU_DIV_INFO row.
				 * @param [in] cmuDivSrcInfo CMU_DIV_SRC_INFO row.
				 * @param [in] cmuOutInfo CMU_OUT_INFO row.
				 * @param [in] cmuOutSrcInfo CMU_OUT_SRC_INFO row.
				 * @param [in] rstSyncFfObj RST_SYNC_FF_OBJ pin. Null when this port is not marked.
				 * @param [in] idealNetObj IDEAL_NET_OBJ pin. Null when this port is not marked.
				 */
				FacadeOnePhysicalPin(
					const QSharedPointer<ClockPin>& clockPin,
					const QSharedPointer<ClkInInfo>& clkInInfo,
					const QSharedPointer<CmuDivInfo>& cmuDivInfo,
					const QSharedPointer<CmuDivSrcInfo>& cmuDivSrcInfo,
					const QSharedPointer<CmuOutInfo>& cmuOutInfo,
					const QSharedPointer<CmuOutSrcInfo>& cmuOutSrcInfo,
					const QSharedPointer<RstSyncFfObj>& rstSyncFfObj,
					const QSharedPointer<IdealNetObj>& idealNetObj);

				/*!
				 * The one clock pin for this physical port.
				 * Added: 11.12.2026
				 *
				 * @return Stored pointer. Null when none was given.
				 */
				QSharedPointer<ClockPin> GetClockPin() const;

				QSharedPointer<ClkInInfo> GetClkInInfo() const;
				QSharedPointer<CmuDivInfo> GetCmuDivInfo() const;
				QSharedPointer<CmuDivSrcInfo> GetCmuDivSrcInfo() const;
				QSharedPointer<CmuOutInfo> GetCmuOutInfo() const;
				QSharedPointer<CmuOutSrcInfo> GetCmuOutSrcInfo() const;

				/*!
				 * Reset-sync pin for this physical port.
				 * Added: 12.12.2026
				 *
				 * @return Stored pointer. Null when this port is not marked.
				 */
				QSharedPointer<RstSyncFfObj> GetRstSyncFfObj() const;

				/*!
				 * Ideal-network pin for this physical port.
				 * Added: 12.12.2026
				 *
				 * @return Stored pointer. Null when this port is not marked.
				 */
				QSharedPointer<IdealNetObj> GetIdealNetObj() const;

				void DebugPrint() const;

			private:
				//! This physical port's clock pin. Added: 11.12.2026
				QSharedPointer<ClockPin> _ClockPin;
				//! CLK_IN_INFO row. Added: 10.12.2026
				QSharedPointer<ClkInInfo> _ClkInInfo;
				//! CMU_DIV_INFO row. Added: 10.12.2026
				QSharedPointer<CmuDivInfo> _CmuDivInfo;
				//! CMU_DIV_SRC_INFO row. Added: 10.12.2026
				QSharedPointer<CmuDivSrcInfo> _CmuDivSrcInfo;
				//! CMU_OUT_INFO row. Added: 10.12.2026
				QSharedPointer<CmuOutInfo> _CmuOutInfo;
				//! CMU_OUT_SRC_INFO row. Added: 10.12.2026
				QSharedPointer<CmuOutSrcInfo> _CmuOutSrcInfo;
				//! RST_SYNC_FF_OBJ pin. Added: 12.12.2026
				QSharedPointer<RstSyncFfObj> _RstSyncFfObj;
				//! IDEAL_NET_OBJ pin. Added: 12.12.2026
				QSharedPointer<IdealNetObj> _IdealNetObj;
			};

		}
	}
}
