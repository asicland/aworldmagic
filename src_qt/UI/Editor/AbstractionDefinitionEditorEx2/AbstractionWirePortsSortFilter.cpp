#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AbstractionWirePortsSortFilter.cpp
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Author: Mikko Teuho
// Date: 27.11.2019
//
// Description:
// Sort filter proxy model for abstraction definition wire ports.
//-----------------------------------------------------------------------------

#include "AbstractionWirePortsSortFilter.h"
#include "AbstractionPortsModel.h"

#include <AL_Comm/Utils/String/Filter.h>

#include "LogicalPortColumns.h"

namespace AL_UI_ABSDEF_EDITOR
{

    // Changed: 30.10.2026 — Refilter on any column so a presence edit moves the row between wire tabs.
    //-----------------------------------------------------------------------------
    // Function: AbstractionWirePortsSortFilter::AbstractionWirePortsSortFilter()
    //-----------------------------------------------------------------------------
    AbstractionWirePortsSortFilter::AbstractionWirePortsSortFilter(AL_KactusAPI::PortAbstractionInterface* portInterface,
        QObject *parent):
        AbstractionDefinitionPortsSortFilter(portInterface, parent),
        _WirePortScope(WirePortScope::Local)
    {
        // Presence is not the name column, so any cell edit must reclassify the row. Added: 30.10.2026
        setDynamicSortFilter(true);
        setFilterKeyColumn(-1);
    }

    //-----
    // Function: AbstractionWirePortsSortFilter::SetNameFilter()
    // Date: 29.10.2026
    // Store the logical-name wildcard and refresh the wire-port rows.
    //-----
    void AbstractionWirePortsSortFilter::SetNameFilter(QString const& filterString)
    {
        _NameFilter = filterString;
        invalidateFilter();
    }

    //-----
    // Function: AbstractionWirePortsSortFilter::SetWirePortScope()
    // Date: 30.10.2026
    // Store which wire rows this tab shows and refresh the proxy.
    //-----
    void AbstractionWirePortsSortFilter::SetWirePortScope(WirePortScope wirePortScope)
    {
        _WirePortScope = wirePortScope;
        invalidateFilter();
    }

    //-----
    // Function: AbstractionWirePortsSortFilter::ContainsLogicalPort()
    // Date: 30.10.2026
    // Report whether this scope has the logical port when the name filter is ignored.
    //-----
    bool AbstractionWirePortsSortFilter::ContainsLogicalPort(QString const& logicalPortName) const
    {
        if (!sourceModel() || logicalPortName.isEmpty())
        {
            return false;
        }

        const int rowCount = sourceModel()->rowCount();
        for (int sourceRow = 0; sourceRow < rowCount; ++sourceRow)
        {
            if (!AcceptsWireScope(sourceRow))
            {
                continue;
            }

            const QString logicalName = QString::fromStdString(portInterface_->getIndexedItemName(sourceRow));
            if (logicalName == logicalPortName)
            {
                return true;
            }
        }

        return false;
    }

    //-----
    // Function: AbstractionWirePortsSortFilter::filterAcceptsRow()
    // Changed: 30.10.2026 — Accept a wire row only when it is in _WirePortScope and
    // its logical name matches _NameFilter.
    // Changed: 29.10.2026 — After the wire check, accept the row only when its
    // logical name matches _NameFilter (Physical Ports wildcard rules).
    //-----
    bool AbstractionWirePortsSortFilter::filterAcceptsRow(int source_row, const QModelIndex &source_parent) const
    {
        if (source_parent.isValid())
        {
            return false;
        }

        if (!AcceptsWireScope(source_row))
        {
            return false;
        }

        // Logical name shared by master, slave, and system rows of one port. Added: 29.10.2026
        const QString logicalName = QString::fromStdString(portInterface_->getIndexedItemName(source_row));
        return AL_Comm::Utils::String::Filter::IsAvail(_NameFilter, logicalName);
    }

    //-----
    // Function: AbstractionWirePortsSortFilter::AcceptsWireScope()
    // Date: 30.10.2026
    // Classify a source row as local, inherited usable, or inherited illegal.
    //-----
    bool AbstractionWirePortsSortFilter::AcceptsWireScope(int sourceRow) const
    {
        const std::string portName = portInterface_->getIndexedItemName(sourceRow);
        if (!portInterface_->portIsWire(portName))
        {
            return false;
        }

        const AbstractionPortsModel* portsModel = qobject_cast<const AbstractionPortsModel*>(sourceModel());
        if (!portsModel)
        {
            return false;
        }

        const bool extended = portsModel->isExtendedRow(sourceRow);
        const bool illegal = portInterface_->getPresence(sourceRow) == AL_IPXACTModels::PresenceTypes::ILLEGAL;

        if (_WirePortScope == WirePortScope::Local)
        {
            return !extended;
        }
        else if (_WirePortScope == WirePortScope::Inherit)
        {
            return extended && !illegal;
        }
        else
        {
            return extended && illegal;
        }
    }

} // namespace AL_UI_ABSDEF_EDITOR