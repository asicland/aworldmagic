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
			// Date: 11.12.2026
			// Stores one awm:clockPin. Empty strings stay empty.
			//-----
			ClockPin::ClockPin(
				const QString& id,
				const QString& clockName,
				const QString& objectType,
				const QString& objectInstanceHier)
				: _Id(id)
				, _ClockName(clockName)
				, _ObjectType(objectType)
				, _ObjectInstanceHier(objectInstanceHier)
			{
			}

			//-----
			// Function: ClockPin::GetId()
			// Date: 11.12.2026
			// Returns the awm:clockPin id.
			//-----
			QString ClockPin::GetId() const
			{
				return _Id;
			}

			//-----
			// Function: ClockPin::SetId()
			// Date: 11.12.2026
			// Stores the id assigned when the pin is written.
			//-----
			void ClockPin::SetId(const QString& id)
			{
				_Id = id;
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
			// Date: 11.12.2026
			// Stores the path built from the instance name and physical port.
			//-----
			void ClockPin::SetObjectInstanceHier(const QString& objectInstanceHier)
			{
				_ObjectInstanceHier = objectInstanceHier;
			}

			//-----
			// Function: ClockPin::DebugPrint()
			// Date: 11.12.2026
			// ALOGDs the clock pin fields.
			//-----
			void ClockPin::DebugPrint() const
			{
				ALOGD(QStringLiteral("clockPin id=%1 clockName=%2 objectType=%3 objectInstanceHier=%4")
					.arg(_Id, _ClockName, _ObjectType, _ObjectInstanceHier));
			}

		}
	}
}
