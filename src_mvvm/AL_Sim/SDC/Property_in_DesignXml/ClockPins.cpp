#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/SDC/Property_in_DesignXml/ClockPins.h>

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			//-----
			// Function: ClockPins::Add()
			// Date: 11.12.2026
			// Appends one pin. Null is ignored.
			//-----
			void ClockPins::Add(const QSharedPointer<ClockPin>& clockPin)
			{
				if (clockPin.isNull())
				{
					return;
				}

				_Pins.append(clockPin);
			}

			//-----
			// Function: ClockPins::FindByClockName()
			// Date: 14.12.2026
			// Returns the pin whose clockName matches. An empty name matches nothing.
			//-----
			QSharedPointer<ClockPin> ClockPins::FindByClockName(const QString& clockName) const
			{
				if (clockName.isEmpty())
				{
					return QSharedPointer<ClockPin>();
				}

				for (QSharedPointer<ClockPin> const& clockPin : _Pins)
				{
					if (!clockPin.isNull() && clockPin->GetClockName() == clockName)
					{
						return clockPin;
					}
				}

				return QSharedPointer<ClockPin>();
			}

			//-----
			// Function: ClockPins::FindByObjectInstanceHier()
			// Date: 11.12.2026
			// Returns the pin whose path matches. An empty path matches nothing.
			//-----
			QSharedPointer<ClockPin> ClockPins::FindByObjectInstanceHier(const QString& objectInstanceHier) const
			{
				if (objectInstanceHier.isEmpty())
				{
					return QSharedPointer<ClockPin>();
				}

				for (QSharedPointer<ClockPin> const& clockPin : _Pins)
				{
					if (!clockPin.isNull() && clockPin->GetObjectInstanceHier() == objectInstanceHier)
					{
						return clockPin;
					}
				}

				return QSharedPointer<ClockPin>();
			}

			//-----
			// Function: ClockPins::GetPins()
			// Date: 11.12.2026
			// Returns the pins in document order.
			//-----
			QVector<QSharedPointer<ClockPin>> const& ClockPins::GetPins() const
			{
				return _Pins;
			}

		}
	}
}
