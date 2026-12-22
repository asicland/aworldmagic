#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/SDC/Property_in_DesignXml/CmuDivInfo.h>

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			//-----
			// Function: CmuDivInfo::CmuDivInfo()
			// Changed: 11.12.2026 — Take the shared ClockPin instead of name and path strings.
			// Date: 10.12.2026
			// Stores one CMU_DIV_INFO row. sourceIdx and divide stay ints.
			//-----
			CmuDivInfo::CmuDivInfo(
				const QSharedPointer<ClockPin>& clockPin,
				int sourceIdx,
				int divide,
				const QString& componentRef,
				const QString& busRef,
				const QString& logicalPort,
				const QString& physicalPort)
				: _ClockPin(clockPin)
				, _SourceIdx(sourceIdx)
				, _Divide(divide)
				, _ComponentRef(componentRef)
				, _BusRef(busRef)
				, _LogicalPort(logicalPort)
				, _PhysicalPort(physicalPort)
			{
			}

			QSharedPointer<ClockPin> CmuDivInfo::GetClockPin() const { return _ClockPin; }
			int CmuDivInfo::GetSourceIdx() const { return _SourceIdx; }

			//-----
			// Function: CmuDivInfo::GetClockName()
			// Changed: 11.12.2026 — Read the name from the shared ClockPin.
			// Date: 10.12.2026
			// Returns SDC Clock_Name.
			//-----
			QString CmuDivInfo::GetClockName() const
			{
				return _ClockPin.isNull() ? QString() : _ClockPin->GetClockName();
			}

			QString CmuDivInfo::GetObjectInstanceHier() const
			{
				return _ClockPin.isNull() ? QString() : _ClockPin->GetObjectInstanceHier();
			}

			int CmuDivInfo::GetDivide() const { return _Divide; }
			QString CmuDivInfo::GetComponentRef() const { return _ComponentRef; }
			QString CmuDivInfo::GetBusRef() const { return _BusRef; }
			QString CmuDivInfo::GetLogicalPort() const { return _LogicalPort; }
			QString CmuDivInfo::GetPhysicalPort() const { return _PhysicalPort; }

			//-----
			// Function: CmuDivInfo::DebugPrint()
			// Changed: 11.12.2026 — Print the clock name from the shared ClockPin.
			// Date: 10.12.2026
			// ALOGDs the CMU_DIV_INFO fields and the port-map keys.
			//-----
			void CmuDivInfo::DebugPrint() const
			{
				ALOGD(QStringLiteral("CMU_DIV_INFO sourceIdx=%1 clockName=%2 objectInstanceHier=%3 divide=%4 componentRef=%5 busRef=%6 logicalPort=%7 physicalPort=%8")
					.arg(QString::number(_SourceIdx), GetClockName(), GetObjectInstanceHier(), QString::number(_Divide),
						_ComponentRef, _BusRef, _LogicalPort, _PhysicalPort));
			}

		}
	}
}
