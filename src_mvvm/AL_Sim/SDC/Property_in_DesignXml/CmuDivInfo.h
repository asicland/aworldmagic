#pragma once

#include <AL_Sim/SDC/Property_in_DesignXml/ClockPin.h>

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			/*!
			 * One CMU_DIV_INFO row. The pin fields live on ClockPin.
			 * Added: 10.12.2026
			 *
			 * sourceIdx is the CMU_DIV_SRC_INFO element position. 0 is the first source.
			 */
			class AL_SIM_EXPORT CmuDivInfo
			{
			public:
				// Changed: 11.12.2026 — clockName and objectInstanceHier are the ClockPin argument.
				/*!
				 * Store one clock-divider row.
				 * Added: 10.12.2026
				 *
				 * @param [in] clockPin Shared pin. Null leaves the pin fields empty.
				 * @param [in] sourceIdx SDC Source_Idx.
				 * @param [in] divide SDC Divide.
				 * @param [in] componentRef Design instance name, or @top.
				 * @param [in] busRef Bus interface name.
				 * @param [in] logicalPort Logical port name.
				 * @param [in] physicalPort Physical port path relative to the TOP design.
				 */
				CmuDivInfo(
					const QSharedPointer<ClockPin>& clockPin,
					int sourceIdx = 0,
					int divide = 0,
					const QString& componentRef = QString(),
					const QString& busRef = QString(),
					const QString& logicalPort = QString(),
					const QString& physicalPort = QString());

				QSharedPointer<ClockPin> GetClockPin() const;
				int GetSourceIdx() const;
				QString GetClockName() const;
				QString GetObjectInstanceHier() const;
				int GetDivide() const;
				QString GetComponentRef() const;
				QString GetBusRef() const;
				QString GetLogicalPort() const;
				QString GetPhysicalPort() const;
				void DebugPrint() const;

			private:
				//! Shared awm:clockPin. Added: 11.12.2026
				QSharedPointer<ClockPin> _ClockPin;
				//! SDC Source_Idx. Added: 10.12.2026
				int _SourceIdx;
				//! SDC Divide. Added: 10.12.2026
				int _Divide;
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
