#pragma once

#include <AL_Sim/SDC/Property_in_DesignXml/ClockPin.h>

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			/*!
			 * One CMU_OUT_INFO row. The pin fields live on ClockPin.
			 * Added: 10.12.2026
			 *
			 * sourceIdx is the CMU_OUT_SRC_INFO element position. 0 is the first source.
			 * ipClkKey is the IP_INST_LIST clock key for this TOP clock.
			 */
			class AL_SIM_EXPORT CmuOutInfo
			{
			public:
				// Changed: 16.12.2026 — Optional ipClkKey is the IP_INST_LIST clock key for this TOP clock.
				// Changed: 11.12.2026 — clockName and objectInstanceHier are the ClockPin argument.
				/*!
				 * Store one clock-output row.
				 * Added: 10.12.2026
				 *
				 * @param [in] clockPin Shared pin. Null leaves the pin fields empty.
				 * @param [in] sourceIdx SDC Source_Idx.
				 * @param [in] componentRef Design instance name, or @top.
				 * @param [in] busRef Bus interface name.
				 * @param [in] logicalPort Logical port name.
				 * @param [in] physicalPort Physical port path relative to the TOP design.
				 * @param [in] ipClkKey IP_INST_LIST IP_CLK_KEY. Empty when unset.
				 */
				CmuOutInfo(
					const QSharedPointer<ClockPin>& clockPin,
					int sourceIdx = 0,
					const QString& componentRef = QString(),
					const QString& busRef = QString(),
					const QString& logicalPort = QString(),
					const QString& physicalPort = QString(),
					const QString& ipClkKey = QString());

				QSharedPointer<ClockPin> GetClockPin() const;
				int GetSourceIdx() const;
				QString GetClockName() const;
				QString GetObjectInstanceHier() const;
				QString GetComponentRef() const;
				QString GetBusRef() const;
				QString GetLogicalPort() const;
				QString GetPhysicalPort() const;
				//! IP_INST_LIST IP_CLK_KEY for this TOP clock. Added: 16.12.2026
				QString GetIpClkKey() const;
				void DebugPrint() const;

			private:
				//! Shared awm:clockPin. Added: 11.12.2026
				QSharedPointer<ClockPin> _ClockPin;
				//! SDC Source_Idx. Added: 10.12.2026
				int _SourceIdx;
				//! Port-map componentRef. Added: 10.12.2026
				QString _ComponentRef;
				//! Port-map busRef. Added: 10.12.2026
				QString _BusRef;
				//! Port-map logicalPort. Added: 10.12.2026
				QString _LogicalPort;
				// Changed: 14.12.2026 — Stored physicalPort is the path relative to the TOP design root.
				//! Port-map physicalPort. Added: 10.12.2026
				QString _PhysicalPort;
				//! IP_INST_LIST IP_CLK_KEY. Added: 16.12.2026
				QString _IpClkKey;
			};

		}
	}
}
