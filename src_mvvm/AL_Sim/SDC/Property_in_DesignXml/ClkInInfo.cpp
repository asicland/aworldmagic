#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/SDC/Property_in_DesignXml/ClkInInfo.h>

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			//-----
			// Function: ClkInInfo::ClkInInfo()
			// Changed: 11.12.2026 — Take the shared ClockPin instead of name, type, and path strings.
			// Date: 10.12.2026
			// Stores one CLK_IN_INFO row. freqMHz stays a float.
			//-----
			ClkInInfo::ClkInInfo(
				const QSharedPointer<ClockPin>& clockPin,
				float freqMHz,
				const QString& componentRef,
				const QString& busRef,
				const QString& logicalPort,
				const QString& physicalPort)
				: _ClockPin(clockPin)
				, _FreqMHz(freqMHz)
				, _ComponentRef(componentRef)
				, _BusRef(busRef)
				, _LogicalPort(logicalPort)
				, _PhysicalPort(physicalPort)
			{
			}

			//-----
			// Function: ClkInInfo::GetClockPin()
			// Date: 11.12.2026
			// Returns the shared clock pin.
			//-----
			QSharedPointer<ClockPin> ClkInInfo::GetClockPin() const
			{
				return _ClockPin;
			}

			//-----
			// Function: ClkInInfo::GetClockName()
			// Changed: 11.12.2026 — Read the name from the shared ClockPin.
			// Date: 10.12.2026
			// Returns SDC Clock_name.
			//-----
			QString ClkInInfo::GetClockName() const
			{
				if (_ClockPin.isNull())
				{
					return QString();
				}

				return _ClockPin->GetClockName();
			}

			//-----
			// Function: ClkInInfo::GetObjectType()
			// Changed: 11.12.2026 — Read the type from the shared ClockPin.
			// Date: 10.12.2026
			// Returns SDC Object_Type.
			//-----
			QString ClkInInfo::GetObjectType() const
			{
				if (_ClockPin.isNull())
				{
					return QString();
				}

				return _ClockPin->GetObjectType();
			}

			//-----
			// Function: ClkInInfo::GetObjectInstanceHier()
			// Changed: 11.12.2026 — Read the path from the shared ClockPin.
			// Date: 10.12.2026
			// Returns SDC Object_instance_hier.
			//-----
			QString ClkInInfo::GetObjectInstanceHier() const
			{
				if (_ClockPin.isNull())
				{
					return QString();
				}

				return _ClockPin->GetObjectInstanceHier();
			}

			//-----
			// Function: ClkInInfo::GetFreqMHz()
			// Date: 10.12.2026
			// Returns SDC Freq(MHz) as a float.
			//-----
			float ClkInInfo::GetFreqMHz() const
			{
				return _FreqMHz;
			}

			QString ClkInInfo::GetComponentRef() const { return _ComponentRef; }
			QString ClkInInfo::GetBusRef() const { return _BusRef; }
			QString ClkInInfo::GetLogicalPort() const { return _LogicalPort; }
			QString ClkInInfo::GetPhysicalPort() const { return _PhysicalPort; }

			//-----
			// Function: ClkInInfo::DebugPrint()
			// Changed: 11.12.2026 — Print the clock name from the shared ClockPin.
			// Date: 10.12.2026
			// ALOGDs the CLK_IN_INFO fields and the port-map keys.
			//-----
			void ClkInInfo::DebugPrint() const
			{
				ALOGD(QStringLiteral("CLK_IN_INFO clockName=%1 objectType=%2 objectInstanceHier=%3 freqMHz=%4 componentRef=%5 busRef=%6 logicalPort=%7 physicalPort=%8")
					.arg(GetClockName(), GetObjectType(), GetObjectInstanceHier(), QString::number(_FreqMHz),
						_ComponentRef, _BusRef, _LogicalPort, _PhysicalPort));
			}

		}
	}
}
