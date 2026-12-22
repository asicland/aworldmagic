#pragma once

#include <AL_Sim/SDC/Property_in_DesignXml/ClockPin.h>

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			/*!
			 * One CLK_IN_INFO row for one physical port.
			 * Added: 10.12.2026
			 *
			 * The clock name, object type, and pin path live on ClockPin.
			 * This row stores freqMHz and the port-map keys.
			 */
			class AL_SIM_EXPORT ClkInInfo
			{
			public:
				// Changed: 11.12.2026 — clockName, objectType, and objectInstanceHier are the ClockPin argument.
				/*!
				 * Store one clock-input row.
				 * Added: 10.12.2026
				 *
				 * @param [in] clockPin Shared pin. Null leaves the pin fields empty.
				 * @param [in] freqMHz SDC Freq(MHz).
				 * @param [in] componentRef Design instance name, or @top.
				 * @param [in] busRef Bus interface name.
				 * @param [in] logicalPort Logical port name.
				 * @param [in] physicalPort Physical port path relative to the TOP design.
				 */
				ClkInInfo(
					const QSharedPointer<ClockPin>& clockPin,
					float freqMHz = 0.0f,
					const QString& componentRef = QString(),
					const QString& busRef = QString(),
					const QString& logicalPort = QString(),
					const QString& physicalPort = QString());

				/*!
				 * Shared clock pin.
				 * Added: 11.12.2026
				 *
				 * @return Stored pointer. Null when none was given.
				 */
				QSharedPointer<ClockPin> GetClockPin() const;

				QString GetClockName() const;
				QString GetObjectType() const;
				QString GetObjectInstanceHier() const;
				float GetFreqMHz() const;
				QString GetComponentRef() const;
				QString GetBusRef() const;
				QString GetLogicalPort() const;
				QString GetPhysicalPort() const;
				void DebugPrint() const;

			private:
				//! Shared awm:clockPin. Added: 11.12.2026
				QSharedPointer<ClockPin> _ClockPin;
				//! SDC Freq(MHz). Added: 10.12.2026
				float _FreqMHz;
				//! Port-map componentRef. Added: 10.12.2026
				QString _ComponentRef;
				//! Port-map busRef. Added: 10.12.2026
				QString _BusRef;
				//! Port-map logicalPort. Added: 10.12.2026
				QString _LogicalPort;
				// Changed: 14.12.2026 — Stored physicalPort is the path relative to the TOP design root.
				//! Port-map physicalPort. Added: 10.12.2026
				QString _PhysicalPort;
			};

		}
	}
}
