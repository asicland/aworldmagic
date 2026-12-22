#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/SDC/Property_in_DesignXml/CmuDivSrcInfo.h>

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			//-----
			// Function: CmuDivSrcInfo::CmuDivSrcInfo()
			// Changed: 11.12.2026 — Take the shared ClockPin instead of name, type, and path strings.
			// Date: 10.12.2026
			// Stores one CMU_DIV_SRC_INFO row.
			//-----
			CmuDivSrcInfo::CmuDivSrcInfo(
				const QSharedPointer<ClockPin>& clockPin,
				const QString& componentRef,
				const QString& busRef,
				const QString& logicalPort,
				const QString& physicalPort)
				: _ClockPin(clockPin)
				, _ComponentRef(componentRef)
				, _BusRef(busRef)
				, _LogicalPort(logicalPort)
				, _PhysicalPort(physicalPort)
			{
			}

			QSharedPointer<ClockPin> CmuDivSrcInfo::GetClockPin() const { return _ClockPin; }

			//-----
			// Function: CmuDivSrcInfo::GetClockName()
			// Changed: 11.12.2026 — Read the name from the shared ClockPin.
			// Date: 10.12.2026
			// Returns SDC Clock_Name.
			//-----
			QString CmuDivSrcInfo::GetClockName() const
			{
				return _ClockPin.isNull() ? QString() : _ClockPin->GetClockName();
			}

			QString CmuDivSrcInfo::GetObjectType() const
			{
				return _ClockPin.isNull() ? QString() : _ClockPin->GetObjectType();
			}

			QString CmuDivSrcInfo::GetObjectInstanceHier() const
			{
				return _ClockPin.isNull() ? QString() : _ClockPin->GetObjectInstanceHier();
			}
			QString CmuDivSrcInfo::GetComponentRef() const { return _ComponentRef; }
			QString CmuDivSrcInfo::GetBusRef() const { return _BusRef; }
			QString CmuDivSrcInfo::GetLogicalPort() const { return _LogicalPort; }
			QString CmuDivSrcInfo::GetPhysicalPort() const { return _PhysicalPort; }

			//-----
			// Function: CmuDivSrcInfo::DebugPrint()
			// Changed: 11.12.2026 — Print the clock name from the shared ClockPin.
			// Date: 10.12.2026
			// ALOGDs the CMU_DIV_SRC_INFO fields and the port-map keys.
			//-----
			void CmuDivSrcInfo::DebugPrint() const
			{
				ALOGD(QStringLiteral("CMU_DIV_SRC_INFO clockName=%1 objectType=%2 objectInstanceHier=%3 componentRef=%4 busRef=%5 logicalPort=%6 physicalPort=%7")
					.arg(GetClockName(), GetObjectType(), GetObjectInstanceHier(),
						_ComponentRef, _BusRef, _LogicalPort, _PhysicalPort));
			}

		}
	}
}
