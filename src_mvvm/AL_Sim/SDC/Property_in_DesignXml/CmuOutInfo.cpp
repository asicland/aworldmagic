#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/SDC/Property_in_DesignXml/CmuOutInfo.h>

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			//-----
			// Function: CmuOutInfo::CmuOutInfo()
			// Changed: 16.12.2026 — Store ipClkKey for the IP_INST_LIST clock key.
			// Changed: 11.12.2026 — Take the shared ClockPin instead of name and path strings.
			// Date: 10.12.2026
			// Stores one CMU_OUT_INFO row. sourceIdx stays an int.
			//-----
			CmuOutInfo::CmuOutInfo(
				const QSharedPointer<ClockPin>& clockPin,
				int sourceIdx,
				const QString& componentRef,
				const QString& busRef,
				const QString& logicalPort,
				const QString& physicalPort,
				const QString& ipClkKey)
				: _ClockPin(clockPin)
				, _SourceIdx(sourceIdx)
				, _ComponentRef(componentRef)
				, _BusRef(busRef)
				, _LogicalPort(logicalPort)
				, _PhysicalPort(physicalPort)
				, _IpClkKey(ipClkKey)
			{
			}

			QSharedPointer<ClockPin> CmuOutInfo::GetClockPin() const { return _ClockPin; }
			int CmuOutInfo::GetSourceIdx() const { return _SourceIdx; }

			//-----
			// Function: CmuOutInfo::GetClockName()
			// Changed: 11.12.2026 — Read the name from the shared ClockPin.
			// Date: 10.12.2026
			// Returns SDC Clock_Name.
			//-----
			QString CmuOutInfo::GetClockName() const
			{
				return _ClockPin.isNull() ? QString() : _ClockPin->GetClockName();
			}

			QString CmuOutInfo::GetObjectInstanceHier() const
			{
				return _ClockPin.isNull() ? QString() : _ClockPin->GetObjectInstanceHier();
			}

			QString CmuOutInfo::GetComponentRef() const { return _ComponentRef; }
			QString CmuOutInfo::GetBusRef() const { return _BusRef; }
			QString CmuOutInfo::GetLogicalPort() const { return _LogicalPort; }
			QString CmuOutInfo::GetPhysicalPort() const { return _PhysicalPort; }

			//-----
			// Function: CmuOutInfo::GetIpClkKey()
			// Date: 16.12.2026
			// Returns the IP_INST_LIST IP_CLK_KEY stored on this CMU_OUT row.
			//-----
			QString CmuOutInfo::GetIpClkKey() const { return _IpClkKey; }

			//-----
			// Function: CmuOutInfo::DebugPrint()
			// Changed: 16.12.2026 — Also print ipClkKey.
			// Changed: 11.12.2026 — Print the clock name from the shared ClockPin.
			// Date: 10.12.2026
			// ALOGDs the CMU_OUT_INFO fields and the port-map keys.
			//-----
			void CmuOutInfo::DebugPrint() const
			{
				ALOGD(QStringLiteral("CMU_OUT_INFO sourceIdx=%1 clockName=%2 objectInstanceHier=%3 componentRef=%4 busRef=%5 logicalPort=%6 physicalPort=%7 ipClkKey=%8")
					.arg(QString::number(_SourceIdx), GetClockName(), GetObjectInstanceHier(),
						_ComponentRef, _BusRef, _LogicalPort, _PhysicalPort, _IpClkKey));
			}

		}
	}
}
