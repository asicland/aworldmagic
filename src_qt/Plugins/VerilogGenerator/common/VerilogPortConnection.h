//-----------------------------------------------------------------------------
// VerilogPortConnection.h
//-----------------------------------------------------------------------------
// AWorldMagic: helpers for Verilog netlist port connection policy.
//-----------------------------------------------------------------------------

#pragma once

#include <Plugins/common/HDLParser/MetaDesign.h>
#include <IPXACTModels/common/DirectionTypes.h>

namespace AL_Plugins
{

/**
 * True when any up-assignment wire connects this port to a hierarchical (top) INOUT port.
 * Such connections are emitted as direct instance-to-top port hooks without intermediate wires.
 */
inline bool ConnectsToHierarchicalInoutPort(const QSharedPointer<MetaPort>& mPort)
{
    if (!mPort)
    {
        return false;
    }

    for (const QSharedPointer<MetaPortAssignment>& assignment : mPort->upAssignments_)
    {
        if (!assignment || !assignment->wire_)
        {
            continue;
        }

        for (const QSharedPointer<MetaPort>& hierPort : assignment->wire_->hierPorts_)
        {
            if (hierPort && hierPort->port_
                && hierPort->port_->getDirection() == AL_IPXACTModels::DirectionTypes::INOUT)
            {
                return true;
            }
        }
    }

    return false;
}

} // namespace AL_Plugins

