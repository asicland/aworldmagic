#pragma once

#include <AL_Sim/SDC/Property_in_DesignXml/ClockPin.h>

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			/*!
			 * Every awm:clockPin in one design.
			 * Added: 11.12.2026
			 *
			 * FacadeOnePhysicalPin does not store this list. Sdc uses it while
			 * reading and writing the design, then keeps one pin for the port map.
			 */
			class AL_SIM_EXPORT ClockPins
			{
			public:
				/*!
				 * Empty pin list.
				 * Added: 11.12.2026
				 */
				ClockPins() = default;

				/*!
				 * Append one pin. A null pointer is ignored.
				 * Added: 11.12.2026
				 *
				 * @param [in] clockPin Pin already created by the caller.
				 */
				void Add(const QSharedPointer<ClockPin>& clockPin);

				/*!
				 * Pin with this clockName.
				 * Added: 14.12.2026
				 *
				 * clockName is the unique pin identifier. An empty name matches nothing.
				 *
				 * @param [in] clockName awm:clockPin clockName, also stored as pinRef.
				 * @return Matching pin, or null.
				 */
				QSharedPointer<ClockPin> FindByClockName(const QString& clockName) const;

				/*!
				 * Pin with this objectInstanceHier.
				 * Added: 11.12.2026
				 *
				 * @param [in] objectInstanceHier SDC pin path relative to the TOP design.
				 * @return Matching pin, or null.
				 */
				QSharedPointer<ClockPin> FindByObjectInstanceHier(const QString& objectInstanceHier) const;

				/*!
				 * Pins in document order.
				 * Added: 11.12.2026
				 *
				 * @return Stored pointers. May be empty.
				 */
				QVector<QSharedPointer<ClockPin>> const& GetPins() const;

			private:
				//! Design clock pins in document order. Added: 11.12.2026
				QVector<QSharedPointer<ClockPin>> _Pins;
			};

		}
	}
}
