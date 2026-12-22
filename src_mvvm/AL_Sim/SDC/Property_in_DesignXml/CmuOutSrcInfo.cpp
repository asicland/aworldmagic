#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/SDC/Property_in_DesignXml/CmuOutSrcInfo.h>

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			//-----
			// Function: CmuOutSrcInfo::CmuOutSrcInfo()
			// Changed: 11.12.2026 — Take the shared ClockPin instead of name, type, and path strings.
			// Date: 10.12.2026
			// Stores one CMU_OUT_SRC_INFO row.
			//-----
			CmuOutSrcInfo::CmuOutSrcInfo(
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

			QSharedPointer<ClockPin> CmuOutSrcInfo::GetClockPin() const { return _ClockPin; }

			//-----
			// Function: CmuOutSrcInfo::GetClockName()
			// Changed: 11.12.2026 — Read the name from the shared ClockPin.
			// Date: 10.12.2026
			// Returns SDC Clock_Name.
			//-----
			QString CmuOutSrcInfo::GetClockName() const
			{
				return _ClockPin.isNull() ? QString() : _ClockPin->GetClockName();
			}

			QString CmuOutSrcInfo::GetObjectType() const
			{
				return _ClockPin.isNull() ? QString() : _ClockPin->GetObjectType();
			}

			QString CmuOutSrcInfo::GetObjectInstanceHier() const
			{
				return _ClockPin.isNull() ? QString() : _ClockPin->GetObjectInstanceHier();
			}

			QString CmuOutSrcInfo::GetComponentRef() const { return _ComponentRef; }
			QString CmuOutSrcInfo::GetBusRef() const { return _BusRef; }
			QString CmuOutSrcInfo::GetLogicalPort() const { return _LogicalPort; }
			QString CmuOutSrcInfo::GetPhysicalPort() const { return _PhysicalPort; }

			//-----
			// Function: CmuOutSrcInfo::DebugPrint()
			// Changed: 11.12.2026 — Print the clock name from the shared ClockPin.
			// Date: 10.12.2026
			// ALOGDs the CMU_OUT_SRC_INFO fields and the port-map keys.
			//-----
			void CmuOutSrcInfo::DebugPrint() const
			{
				ALOGD(QStringLiteral("CMU_OUT_SRC_INFO clockName=%1 objectType=%2 objectInstanceHier=%3 componentRef=%4 busRef=%5 logicalPort=%6 physicalPort=%7")
					.arg(GetClockName(), GetObjectType(), GetObjectInstanceHier(),
						_ComponentRef, _BusRef, _LogicalPort, _PhysicalPort));
			}

		}
	}
}
