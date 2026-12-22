#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/SDC/Property_in_DesignXml/IdealNetObj.h>

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			//-----
			// Function: IdealNetObj::IdealNetObj()
			// Date: 12.12.2026
			// Stores one IDEAL_NET_OBJ pin and its port-map keys.
			//-----
			IdealNetObj::IdealNetObj(
				const QString& objectType,
				const QString& objectInstanceHier,
				const QString& componentRef,
				const QString& busRef,
				const QString& logicalPort,
				const QString& physicalPort)
				: _ObjectType(objectType)
				, _ObjectInstanceHier(objectInstanceHier)
				, _ComponentRef(componentRef)
				, _BusRef(busRef)
				, _LogicalPort(logicalPort)
				, _PhysicalPort(physicalPort)
			{
			}

			//-----
			// Function: IdealNetObj::GetObjectType()
			// Date: 12.12.2026
			// Returns SDC object type.
			//-----
			QString IdealNetObj::GetObjectType() const
			{
				return _ObjectType;
			}

			//-----
			// Function: IdealNetObj::GetObjectInstanceHier()
			// Date: 12.12.2026
			// Returns the stored SDC pin path.
			//-----
			QString IdealNetObj::GetObjectInstanceHier() const
			{
				return _ObjectInstanceHier;
			}

			//-----
			// Function: IdealNetObj::SetObjectInstanceHier()
			// Date: 12.12.2026
			// Stores the pin path written for this physical port.
			//-----
			void IdealNetObj::SetObjectInstanceHier(const QString& objectInstanceHier)
			{
				_ObjectInstanceHier = objectInstanceHier;
			}

			QString IdealNetObj::GetComponentRef() const { return _ComponentRef; }
			QString IdealNetObj::GetBusRef() const { return _BusRef; }
			QString IdealNetObj::GetLogicalPort() const { return _LogicalPort; }
			QString IdealNetObj::GetPhysicalPort() const { return _PhysicalPort; }

			//-----
			// Function: IdealNetObj::DebugPrint()
			// Date: 12.12.2026
			// ALOGDs the IDEAL_NET_OBJ type, path, and the port-map keys.
			//-----
			void IdealNetObj::DebugPrint() const
			{
				ALOGD(QStringLiteral("IDEAL_NET_OBJ objectType=%1 objectInstanceHier=%2 componentRef=%3 busRef=%4 logicalPort=%5 physicalPort=%6")
					.arg(_ObjectType, _ObjectInstanceHier, _ComponentRef, _BusRef, _LogicalPort, _PhysicalPort));
			}

		}
	}
}
