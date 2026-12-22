#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/SDC/Property_in_DesignXml/FacadeOnePhysicalPin.h>

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			//-----
			// Function: FacadeOnePhysicalPin::FacadeOnePhysicalPin()
			// Changed: 12.12.2026 — Store the reset-sync pin and the ideal-network pin with the five rows.
			// Changed: 11.12.2026 — Renamed from Facade. Store one ClockPin with the five rows.
			// Date: 10.12.2026
			// Stores the five SDC property shared pointers. Null pointers stay null.
			//-----
			FacadeOnePhysicalPin::FacadeOnePhysicalPin(
				const QSharedPointer<ClockPin>& clockPin,
				const QSharedPointer<ClkInInfo>& clkInInfo,
				const QSharedPointer<CmuDivInfo>& cmuDivInfo,
				const QSharedPointer<CmuDivSrcInfo>& cmuDivSrcInfo,
				const QSharedPointer<CmuOutInfo>& cmuOutInfo,
				const QSharedPointer<CmuOutSrcInfo>& cmuOutSrcInfo,
				const QSharedPointer<RstSyncFfObj>& rstSyncFfObj,
				const QSharedPointer<IdealNetObj>& idealNetObj)
				: _ClockPin(clockPin)
				, _ClkInInfo(clkInInfo)
				, _CmuDivInfo(cmuDivInfo)
				, _CmuDivSrcInfo(cmuDivSrcInfo)
				, _CmuOutInfo(cmuOutInfo)
				, _CmuOutSrcInfo(cmuOutSrcInfo)
				, _RstSyncFfObj(rstSyncFfObj)
				, _IdealNetObj(idealNetObj)
			{
			}

			//-----
			// Function: FacadeOnePhysicalPin::GetClockPin()
			// Date: 11.12.2026
			// Returns this physical port's one clock pin.
			//-----
			QSharedPointer<ClockPin> FacadeOnePhysicalPin::GetClockPin() const
			{
				return _ClockPin;
			}

			QSharedPointer<ClkInInfo> FacadeOnePhysicalPin::GetClkInInfo() const { return _ClkInInfo; }
			QSharedPointer<CmuDivInfo> FacadeOnePhysicalPin::GetCmuDivInfo() const { return _CmuDivInfo; }
			QSharedPointer<CmuDivSrcInfo> FacadeOnePhysicalPin::GetCmuDivSrcInfo() const { return _CmuDivSrcInfo; }
			QSharedPointer<CmuOutInfo> FacadeOnePhysicalPin::GetCmuOutInfo() const { return _CmuOutInfo; }
			QSharedPointer<CmuOutSrcInfo> FacadeOnePhysicalPin::GetCmuOutSrcInfo() const { return _CmuOutSrcInfo; }

			//-----
			// Function: FacadeOnePhysicalPin::GetRstSyncFfObj()
			// Date: 12.12.2026
			// Returns this physical port's reset-sync pin, or null.
			//-----
			QSharedPointer<RstSyncFfObj> FacadeOnePhysicalPin::GetRstSyncFfObj() const
			{
				return _RstSyncFfObj;
			}

			//-----
			// Function: FacadeOnePhysicalPin::GetIdealNetObj()
			// Date: 12.12.2026
			// Returns this physical port's ideal-network pin, or null.
			//-----
			QSharedPointer<IdealNetObj> FacadeOnePhysicalPin::GetIdealNetObj() const
			{
				return _IdealNetObj;
			}

			//-----
			// Function: FacadeOnePhysicalPin::DebugPrint()
			// Changed: 12.12.2026 — Print the reset-sync pin and the ideal-network pin after the five rows.
			// Changed: 11.12.2026 — Print the one ClockPin, then each stored row.
			// Date: 10.12.2026
			// Each stored row prints itself. A null row is logged as null.
			//-----
			void FacadeOnePhysicalPin::DebugPrint() const
			{
				if (_ClockPin.isNull())
				{
					ALOGD(QStringLiteral("clockPin null"));
				}
				else
				{
					_ClockPin->DebugPrint();
				}

				if (_ClkInInfo.isNull()) { ALOGD(QStringLiteral("CLK_IN_INFO null")); }
				else { _ClkInInfo->DebugPrint(); }
				if (_CmuDivInfo.isNull()) { ALOGD(QStringLiteral("CMU_DIV_INFO null")); }
				else { _CmuDivInfo->DebugPrint(); }
				if (_CmuDivSrcInfo.isNull()) { ALOGD(QStringLiteral("CMU_DIV_SRC_INFO null")); }
				else { _CmuDivSrcInfo->DebugPrint(); }
				if (_CmuOutInfo.isNull()) { ALOGD(QStringLiteral("CMU_OUT_INFO null")); }
				else { _CmuOutInfo->DebugPrint(); }
				if (_CmuOutSrcInfo.isNull()) { ALOGD(QStringLiteral("CMU_OUT_SRC_INFO null")); }
				else { _CmuOutSrcInfo->DebugPrint(); }
				// Changed: 12.12.2026 — Log the two user-marked reset pins.
				if (_RstSyncFfObj.isNull()) { ALOGD(QStringLiteral("RST_SYNC_FF_OBJ null")); }
				else { _RstSyncFfObj->DebugPrint(); }
				if (_IdealNetObj.isNull()) { ALOGD(QStringLiteral("IDEAL_NET_OBJ null")); }
				else { _IdealNetObj->DebugPrint(); }
			}

		}
	}
}
