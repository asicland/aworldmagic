#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/SDC/Property_in_DesignXml/RstSyncFfObj.h>

namespace AL_Sim
{
	namespace SDC
	{
		namespace Property_in_DesignXml
		{
			//-----
			// Function: RstSyncFfObj::RstSyncFfObj()
			// Date: 12.12.2026
			// Stores one RST_SYNC_FF_OBJ pin and its port-map keys.
			//-----
			RstSyncFfObj::RstSyncFfObj(
				const QString& objectInstanceHier,
				const QString& componentRef,
				const QString& busRef,
				const QString& logicalPort,
				const QString& physicalPort)
				: _ObjectInstanceHier(objectInstanceHier)
				, _ComponentRef(componentRef)
				, _BusRef(busRef)
				, _LogicalPort(logicalPort)
				, _PhysicalPort(physicalPort)
			{
			}

			//-----
			// Function: RstSyncFfObj::GetObjectInstanceHier()
			// Date: 12.12.2026
			// Returns the stored SDC pin path.
			//-----
			QString RstSyncFfObj::GetObjectInstanceHier() const
			{
				return _ObjectInstanceHier;
			}

			//-----
			// Function: RstSyncFfObj::SetObjectInstanceHier()
			// Date: 12.12.2026
			// Stores the pin path written for this physical port.
			//-----
			void RstSyncFfObj::SetObjectInstanceHier(const QString& objectInstanceHier)
			{
				_ObjectInstanceHier = objectInstanceHier;
			}

			QString RstSyncFfObj::GetComponentRef() const { return _ComponentRef; }
			QString RstSyncFfObj::GetBusRef() const { return _BusRef; }
			QString RstSyncFfObj::GetLogicalPort() const { return _LogicalPort; }
			QString RstSyncFfObj::GetPhysicalPort() const { return _PhysicalPort; }

			//-----
			// Function: RstSyncFfObj::DebugPrint()
			// Date: 12.12.2026
			// ALOGDs the RST_SYNC_FF_OBJ path and the port-map keys.
			//-----
			void RstSyncFfObj::DebugPrint() const
			{
				ALOGD(QStringLiteral("RST_SYNC_FF_OBJ objectInstanceHier=%1 componentRef=%2 busRef=%3 logicalPort=%4 physicalPort=%5")
					.arg(_ObjectInstanceHier, _ComponentRef, _BusRef, _LogicalPort, _PhysicalPort));
			}

		}
	}
}
