#pragma once

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			/*!
			 * One awm:clockPin: id, clock name, object type, and pin path.
			 * Added: 11.12.2026
			 *
			 * Rows that name this pin keep a shared pointer to this object.
			 * freqMHz, sourceIdx, divide, and the port-map keys stay on those rows.
			 */
			class AL_SIM_EXPORT ClockPin
			{
			public:
				/*!
				 * Store one clock pin.
				 * Added: 11.12.2026
				 *
				 * Empty strings are kept. id may be empty until the design XML assigns one.
				 *
				 * @param [in] id Unique id inside one awm:sdc.
				 * @param [in] clockName SDC clock name.
				 * @param [in] objectType get_pins or get_ports.
				 * @param [in] objectInstanceHier SDC pin path.
				 */
				ClockPin(
					const QString& id = QString(),
					const QString& clockName = QString(),
					const QString& objectType = QString(),
					const QString& objectInstanceHier = QString());

				/*!
				 * awm:clockPin id.
				 * Added: 11.12.2026
				 *
				 * @return Stored id. Empty until XML assigns one.
				 */
				QString GetId() const;

				/*!
				 * Replace the id after the design XML assigns one.
				 * Added: 11.12.2026
				 *
				 * @param [in] id Unique id inside one awm:sdc.
				 */
				void SetId(const QString& id);

				/*!
				 * SDC clock name.
				 * Added: 11.12.2026
				 *
				 * @return Stored clock name.
				 */
				QString GetClockName() const;

				/*!
				 * SDC object type.
				 * Added: 11.12.2026
				 *
				 * @return get_pins or get_ports, or empty.
				 */
				QString GetObjectType() const;

				/*!
				 * Store the object type edited on an enabled table tab.
				 * Added: 11.12.2026
				 *
				 * @param [in] objectType get_pins or get_ports.
				 */
				void SetObjectType(const QString& objectType);

				/*!
				 * SDC pin path.
				 * Added: 11.12.2026
				 *
				 * @return objectInstanceHier. Not the port-map physicalPort.
				 */
				QString GetObjectInstanceHier() const;

				/*!
				 * Store the pin path built from the instance name and physical port.
				 * Added: 11.12.2026
				 *
				 * @param [in] objectInstanceHier SDC pin path.
				 */
				void SetObjectInstanceHier(const QString& objectInstanceHier);

				/*!
				 * Write this clock pin to the debug output.
				 * Added: 11.12.2026
				 */
				void DebugPrint() const;

			private:
				//! awm:clockPin id. Added: 11.12.2026
				QString _Id;
				//! SDC clock name. Added: 11.12.2026
				QString _ClockName;
				//! SDC object type. Added: 11.12.2026
				QString _ObjectType;
				//! SDC pin path. Added: 11.12.2026
				QString _ObjectInstanceHier;
			};

		}
	}
}
