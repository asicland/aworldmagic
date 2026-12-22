#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/SDC/Property_in_DesignXml/ClockPin.h>

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			//-----
			// Function: ClockPin::ClockPin()
			// Changed: 14.12.2026 — Drop id. clockName is the unique pin name.
			// Date: 11.12.2026
			// Stores one awm:clockPin. Empty strings stay empty.
			//-----
			ClockPin::ClockPin(
				const QString& clockName,
				const QString& objectType,
				const QString& objectInstanceHier)
				: _ClockName(clockName)
				, _ObjectType(objectType)
				, _ObjectInstanceHier(objectInstanceHier)
			{
			}

			//-----
			// Function: ClockPin::GetClockName()
			// Date: 11.12.2026
			// Returns the SDC clock name.
			//-----
			QString ClockPin::GetClockName() const
			{
				return _ClockName;
			}

			//-----
			// Function: ClockPin::GetObjectType()
			// Date: 11.12.2026
			// Returns get_pins or get_ports.
			//-----
			QString ClockPin::GetObjectType() const
			{
				return _ObjectType;
			}

			//-----
			// Function: ClockPin::SetObjectType()
			// Date: 11.12.2026
			// Stores the object type chosen on an enabled table tab.
			//-----
			void ClockPin::SetObjectType(const QString& objectType)
			{
				_ObjectType = objectType;
			}

			//-----
			// Function: ClockPin::GetObjectInstanceHier()
			// Date: 11.12.2026
			// Returns the SDC pin path.
			//-----
			QString ClockPin::GetObjectInstanceHier() const
			{
				return _ObjectInstanceHier;
			}

			//-----
			// Function: ClockPin::SetObjectInstanceHier()
			// Changed: 14.12.2026 — Store the path relative to the TOP design root.
			// Date: 11.12.2026
			// Stores the path built from the instance name and physical port.
			//-----
			void ClockPin::SetObjectInstanceHier(const QString& objectInstanceHier)
			{
				_ObjectInstanceHier = objectInstanceHier;
			}

			//-----
			// Function: ClockPin::DebugPrint()
			// Changed: 14.12.2026 — Do not print id. clockName is the pin identifier.
			// Date: 11.12.2026
			// ALOGDs the clock pin fields.
			//-----
			void ClockPin::DebugPrint() const
			{
				// Changed: 14.12.2026 — Print clockName, objectType, and the TOP-root path.
				ALOGD(QStringLiteral("clockPin clockName=%1 objectType=%2 objectInstanceHier=%3")
					.arg(_ClockName, _ObjectType, _ObjectInstanceHier));
			}

		}
	}
}
