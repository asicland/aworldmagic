#pragma once

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			/*!
			 * One IDEAL_NET_OBJ pin for one physical port.
			 * Added: 12.12.2026
			 *
			 * Object type and pin path stay on this row. This pin is not a clock, so it has no ClockPin.
			 */
			class AL_SIM_EXPORT IdealNetObj
			{
			public:
				/*!
				 * Store one ideal-network pin.
				 * Added: 12.12.2026
				 *
				 * @param [in] objectType get_pins or get_ports.
				 * @param [in] objectInstanceHier SDC pin path relative to the TOP design. Empty until the design XML assigns one.
				 * @param [in] componentRef Design instance name, or @top.
				 * @param [in] busRef Bus interface name.
				 * @param [in] logicalPort Logical port name.
				 * @param [in] physicalPort Physical port path relative to the TOP design.
				 */
				IdealNetObj(
					const QString& objectType = QString(),
					const QString& objectInstanceHier = QString(),
					const QString& componentRef = QString(),
					const QString& busRef = QString(),
					const QString& logicalPort = QString(),
					const QString& physicalPort = QString());

				/*!
				 * SDC object type.
				 * Added: 12.12.2026
				 *
				 * @return get_pins or get_ports, or empty.
				 */
				QString GetObjectType() const;

				/*!
				 * SDC pin path.
				 * Added: 12.12.2026
				 *
				 * @return objectInstanceHier. Not the port-map physicalPort alone.
				 */
				QString GetObjectInstanceHier() const;

				/*!
				 * Store the pin path built from the instance name and physical port.
				 * Added: 12.12.2026
				 *
				 * @param [in] objectInstanceHier SDC pin path.
				 */
				void SetObjectInstanceHier(const QString& objectInstanceHier);

				QString GetComponentRef() const;
				QString GetBusRef() const;
				QString GetLogicalPort() const;
				QString GetPhysicalPort() const;
				void DebugPrint() const;

			private:
				//! SDC object type. Added: 12.12.2026
				QString _ObjectType;
				// Changed: 14.12.2026 — Path is relative to the TOP design root.
				//! SDC pin path. Added: 12.12.2026
				QString _ObjectInstanceHier;
				//! Port-map componentRef. Added: 12.12.2026
				QString _ComponentRef;
				//! Port-map busRef. Added: 12.12.2026
				QString _BusRef;
				//! Port-map logicalPort. Added: 12.12.2026
				QString _LogicalPort;
				// Changed: 14.12.2026 — Stored physicalPort is the path relative to the TOP design root.
				//! Port-map physicalPort. Added: 12.12.2026
				QString _PhysicalPort;
			};

		}
	}
}
