//-----------------------------------------------------------------------------
// File: PortMapValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 04.12.2015
//
// Description:
// Validator for the ipxact:portMap.
//-----------------------------------------------------------------------------

#pragma once

namespace AL_KactusAPI
{
namespace Validator
{

    //-----------------------------------------------------------------------------
    //! Validator for the ipxact:portMap.
    //-----------------------------------------------------------------------------
    //class IPXACTMODELS_EXPORT PortMapValidator
    class AL_KactusAPI_EXPORT PortMapValidator
    {
    private:
        QSharedPointer<AL_IPXACTModels::Component> _CurrentComponent;

    public:

        /*!
         *  The constructor.
         *
         *      @param [in] parser                  The parse to use for solving expressions.
         *      @param [in] ports                   The available ports.
         *      @param [in] libraryHandler          The library interface.
         */
        PortMapValidator(
            QSharedPointer<AL_KactusAPI::ExpressionParser> parser,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > ports,
            AL_KactusAPI::LibraryInterface* libraryHandler);

	    /*!
         *  The destructor.
         */
	    ~PortMapValidator();
    
        // Disable copying.
        PortMapValidator(PortMapValidator const& rhs) = delete;
        PortMapValidator& operator=(PortMapValidator const& rhs) = delete;

        /*!
         *  Handle the change in bus interface.
         *
         *      @param [in] newAbstractionReference     Abstraction definition of the new bus interface.
         *      @param [in] newInterfaceMode            Interface mode of the new bus interface.
         *      @param [in] newSystemGroup              Used system group of the new bus interface.
         */
        void busInterfaceChanged(QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> newAbstractionReference,
            General::InterfaceMode newInterfaceMode,
            QString const& newSystemGroup);

        /*!
         *  Handle the change of abstraction definition.
         *
         *      @param [in] newDefinition       The new abstraction definition.
         *      @param [in] newInterfaceMode    The new interface mode.
         */
        void abstractionDefinitionChanged(QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> newDefinition,
            General::InterfaceMode newInterfaceMode);

        /*!
         *  Handle the change in component.
         *
         *      @param [in] newPorts    List of new ports.
         */
        void componentChanged(QSharedPointer<AL_IPXACTModels::Component> newComponent, QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > newPorts);

        /*!
         *  Update the containing bus interface name used for port map error context.
         *  Added: 05.06.2026
         *
         *  PortMapValidator is a long-lived session object; the bus interface name is
         *  stored here so validate() and hasValid*() can emit detailed error logs
         *  (component VLNV, busIF name, abstraction VLNV, logical port) without
         *  passing containingBusName on every call.
         *
         *  Call when the user selects a bus interface (setupSubInterfaces), when the
         *  bus name is renamed (setName, only if this bus is the active context), or
         *  before bulk validation in AbstractionTypeValidator.
         *
         *      @param [in] containingBusName   Name of the bus interface currently being edited or validated.
         */
        void ContainingBusNameChanged(QString const& containingBusName);

        /*!
         *  Get the bus interface name currently stored for error log context.
         *  Added: 05.06.2026
         *
         *  Used by BusInterfaceInterface::setName() to update the stored name only
         *  when the renamed bus matches the active containing bus (avoid stale context
         *  when another bus interface is renamed).
         *
         *      @return The stored containing bus interface name (may be empty).
         */
        QString Get_ContainingBusName() const;

        /*!
         *  Validates the given port map.
         *
         *      @param [in] portMap     The selected port map.
         *
         *      @return True, if the port map is valid IP-XACT, otherwise false.
         */
        // 05.06.2026: Removed validate(containingBusName, absBusVlnv, portMap) overload;
        //   context is provided by ContainingBusNameChanged() and abstractionDefinition_.
        bool validate(QSharedPointer<AL_IPXACTModels::PortMap> const& portMap) const;

        /*!
         *  Check if the is present value is valid.
         *
         *      @param [in] portMap     The selected port map.
         *
         *      @return True, if the is present is valid, otherwise false.
         */
        bool hasValidIsPresent(QSharedPointer<AL_IPXACTModels::PortMap> const& portMap) const;

        /*!
         *  Check if the selected logical port is valid.
         *
         *      @param [in] logical     The selected logical port of a port map.
         *
         *      @return True, if the logical port is valid, otherwise false.
         */
        bool hasValidLogicalPort(QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> const& logical) const;

        /*!
         *  Check if the port map has a valid physical port or a valid tie off.
         *
         *      @param [in] portMap     The selected port map.
         *
         *      @return True, if the physical mapping is valid, otherwise false.
         */
        // 05.06.2026: Single overload; uses _ContainingBusName and getAbsBusVlnv() for error logs.
        bool hasValidPhysicalMapping(QSharedPointer<AL_IPXACTModels::PortMap> const& portMap) const;

        /*!
         *  Check if the selected physical port is valid.
         *
	     *      @param [in] physical        The selected physical port of a port map.
         *      @param [in] logicalPortName Optional logical port name for error log context.
         *
         *      @return True, if the physical port is valid, otherwise false.
         */
        // 05.06.2026: Drop containingBusName/absBusVlnv; read from validator session context.
        bool hasValidPhysicalPort(
            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> const& physical,
            QString const& logicalPortName = QString()) const;

        /*!
         *  Check if the tie off value is valid for the current port map mapping mode.
         *
         *  When a physical port is mapped, tie-off must be empty. When no physical port
         *  is mapped, tie-off must be a Verilog sized hex literal (e.g. 32'h1, 16'h10).
         *
         *      @param [in] tieOff                    The selected tie off value.
         *      @param [in] logicalPortName           Logical port name for error log context.
         *      @param [in] hasPhysicalPortConnected  True when the port map maps a physical port.
         *
         *      @return True, if the tie off state is valid, otherwise false.
         */
        // Changed: 05.06.2026 — Add hasPhysicalPortConnected; validate tie-off vs physical mapping rules.
        bool hasValidTieOff(
            QString const& tieOff,
            QString const& logicalPortName,
            bool hasPhysicalPortConnected) const;

        /*!
         *  Check if the connected ports have valid port types.
         *
         *      @param [in] logicalPort     The logical port to check.
         *      @param [in] physicalPort    The physical port to check.
         *
         *      @return True, if the port types are valid, otherwise false.
         */
        bool connectedPortsHaveValidPortTypes(QSharedPointer<AL_IPXACTModels::PortAbstraction> const& logicalPort,
            QSharedPointer<AL_IPXACTModels::Port> const& physicalPort) const;

        /*!
         *  Check if the connected ports have valid directions.
         *
	     *      @param [in] logicalPort     The logical port to check.
	     *      @param [in] physicalPort    The physical port to check.
         *
         *      @return True, if the directions are valid, otherwise false.
         */
	    bool connectedPortsHaveValidDirections(QSharedPointer<AL_IPXACTModels::PortAbstraction> const& logicalPort,
		    QSharedPointer<AL_IPXACTModels::Port> const& physicalPort) const;

        /*!
         *  Check if the connected ports have valid initiatives.
         *
         *      @param [in] logicalPort     The logical port to check.
         *      @param [in] physicalPort    The physical port to check.
         *
         *      @return True, if the initiatives are valid, otherwise false.
         */
        bool connectedPortsHaveValidInitiatives(QSharedPointer<AL_IPXACTModels::PortAbstraction> const& logicalPort,
            QSharedPointer<AL_IPXACTModels::Port> const& physicalPort) const;

        /*!
         * Checks if the logical port has a valid range.
         *
         *     @param [in] logicalRange     The logical port range to check.
         *     @param [in] referencedPort   The logical signal in the referenced abstraction.
         *
         *     @return True, if the range is valid, otherwise false.
         */
        bool logicalPortHasValidRange(QSharedPointer<AL_IPXACTModels::Range> const & logicalRange,
            QSharedPointer<AL_IPXACTModels::PortAbstraction> const & referencedPort) const;

        /*!
         *  Check if the physical port has a valid part select.
         *
         *      @param [in] physicalPart    The selected part select.
         *      @param [in] referencedPort  Port referenced by the physical port.
         *
         *      @return True, if the part select is valid, otherwise false.
         */
        bool physicalPortHasValidPartSelect(QSharedPointer<AL_IPXACTModels::PartSelect> const& physicalPart,
            QSharedPointer<AL_IPXACTModels::Port> const& referencedPort) const;

        /*!
         *  Resolve the mapped logical bit bounds.
         *  Added: 22.12.2026
         *
         *  When the port map has a logical range, those left and right values are used.
         *  When the range is omitted, the abstraction width for the current interface
         *  mode is the mapped span: left is width-1 and right is 0. An empty width
         *  means one bit. The port must exist on the abstraction, including ports
         *  inherited through extends, and it must define the current interface mode.
         *
         *      @param [in]  logical    The mapped logical port.
         *      @param [out] left       Resolved left bound.
         *      @param [out] right      Resolved right bound.
         *
         *      @return True when the bounds were resolved, otherwise false.
         */
        bool ResolveMappedLogicalBounds(
            QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> const& logical,
            quint64& left,
            quint64& right) const;

        /*!
         *  Resolve the mapped physical bit bounds.
         *  Added: 22.12.2026
         *
         *  When the port map has a part select with range values, those left and
         *  right values are used. When the part select is omitted, the component
         *  port left and right bounds are used. An empty bound means bit 0.
         *
         *      @param [in]  physical   The mapped physical port.
         *      @param [out] left       Resolved left bound.
         *      @param [out] right      Resolved right bound.
         *
         *      @return True when the bounds were resolved, otherwise false.
         */
        bool ResolveMappedPhysicalBounds(
            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> const& physical,
            quint64& left,
            quint64& right) const;

        /*!
         *  Check whether two resolved bounds cover the same number of bits.
         *  Added: 22.12.2026
         *
         *      @param [in] logicalLeft     Resolved logical left bound.
         *      @param [in] logicalRight    Resolved logical right bound.
         *      @param [in] physicalLeft    Resolved physical left bound.
         *      @param [in] physicalRight   Resolved physical right bound.
         *
         *      @return True when both spans have the same bit count.
         */
        bool MappedBoundsHaveSameSize(
            quint64 logicalLeft,
            quint64 logicalRight,
            quint64 physicalLeft,
            quint64 physicalRight) const;

        // Changed: 22.12.2026 — Compare resolved logical and physical bounds so an
        // omitted range uses the abstraction width or the component port bounds.
        /*!
         *  Check if the connected ports have the same range.
         *
         *      @param [in] logical     The mapped logical port.
         *      @param [in] physical    The mapped physical port.
         *
         *      @return True, if the connected ports have the same range, otherwise false.
         */
        bool connectedPortsHaveSameRange(
            QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> const& logical,
            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> const& physical) const;

        /*!
         *  Locate errors within a port map.
         *
         *      @param [in] errors      List of found errors.
         *      @param [in] portMap     The selected port map.
         *      @param [in] context     Context to help locate the error.
         */
        // 05.06.2026: Drop containingBusName/absBusVlnv; read from validator session context.
        virtual void findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::PortMap> portMap, QString const& context) const;

    private:

        /*!
         *  Resolve abstraction definition VLNV from the current validator context.
         *  Added: 05.06.2026
         *
         *  Replaces per-call absBusVlnv arguments; derived from abstractionDefinition_
         *  set by busInterfaceChanged() / abstractionDefinitionChanged().
         *
         *      @return VLNV of the active abstraction definition, or default VLNV if unset.
         */
        VLNV getAbsBusVlnv() const;

        /*!
         *  Emit a port map validation error with component and bus interface context.
         *  Added: 05.06.2026
         *
         *  Message format: "<description>  comp=[...] busIF=[busName,absDefVlnv,logicalPort]".
         *
         *      @param [in] description       Human-readable error description.
         *      @param [in] logicalPortName   Logical port name for busIF context (may be empty).
         */
        void LogPortMapError(QString const& description, QString const& logicalPortName = QString()) const;

        /*!
         *  Check whether tieOff matches Verilog sized hex literal syntax.
         *  Added: 05.06.2026
         *
         *  Accepts forms such as 32'h1 and 16'h10 (width, 'h/'H, hex digits).
         *
         *      @param [in] tieOff   The tie-off string to check.
         *
         *      @return True if the string matches sized hex literal syntax.
         */
        bool isValidVerilogSizedHexTieOff(QString const& tieOff) const;

        /*!
         *  Checks if both of the given range values exist.
         *
         *      @param [in] leftRange   The selected left range.
         *      @param [in] rightRange  The selected right range.
         *
         *      @return True, if both of the range values exist.
         */
        bool bothRangeValuesExist(QString const& leftRange, QString const& rightRange) const;

        // Changed: 22.12.2026 — Parse the width expression. An empty width is one bit.
        /*!
         *  Get the bus width of a logical signal.
         *
         *      @param [in] logicalPort     The selected logical signal.
         *
         *      @return The bus width of the selected logical signal.
         */
        quint64 getLogicalPortWidth(QSharedPointer<AL_IPXACTModels::PortAbstraction> const& logicalPort) const;

        /*!
         *  Check if the range is within the selected width.
         *
         *      @param [in] rangeLeft   Left range value.
         *      @param [in] rangeRight  Right range value.
         *      @param [in] width       The selected width.
         *
         *      @return True, if the range is within the selected width, false otherwise.
         */
        bool rangeIsWithinWidth(quint64 const& rangeLeft, quint64 const& rangeRight, quint64 const& width) const;

        /*!
         *  Check if the range is valid in a wire port.
         *
         *      @param [in] rangeLeft   Left range value.
         *      @param [in] rangeRight  Right range value.
         *      @param [in] wireLeft    Left limit of the wire.
         *      @param [in] wireRight   Right limit of the wire.
         *
         *      @return True, if the range is valid in the wire limits, false otherwise.
         */
        bool rangeIsValidInWire(quint64 const& rangeLeft, quint64 const& rangeRight, quint64 const& wireLeft,
            quint64 const& wireRight) const;

        /*!
         *  Find errors within port map isPresent.
         *
         *      @param [in] errors      List of found errors.
         *      @param [in] portMap     The selected port map.
         *      @param [in] context     Context to help locate the error.
         */
        void findErrorsInIsPresent(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::PortMap> portMap, QString const& context)
            const;

        /*!
         *  Find errors within the logical port.
         *
         *      @param [in] errors          List of found errors.
         *      @param [in] logicalPort     The selected logical port.
	     *      @param [in] referencedPort  The abstraction for the logical port.
         *      @param [in] context         Context to help locate the error.
         */
        void findErrorsInLogicalPort(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort,
            QSharedPointer<AL_IPXACTModels::PortAbstraction> referencedPort, QString const& context) const;

        /*!
         *  Find errors within the logical tie off.
         *
         *      @param [in] errors                    List of found errors.
         *      @param [in] tieOff                    The selected tie off value.
         *      @param [in] context                   Context to help locate the error.
         *      @param [in] logicalPortName           Logical port name for error log context.
         *      @param [in] hasPhysicalPortConnected  True when the port map maps a physical port.
         */
        // Changed: 05.06.2026 — Pass hasPhysicalPortConnected to hasValidTieOff().
        void findErrorsInTieOff(QVector<QString>& errors, QString const& tieOff, QString const& context,
            QString const& logicalPortName, bool hasPhysicalPortConnected) const;

        /*!
         *  Find errors within the physical port.
         *
         *      @param [in] errors          List of found errors.
	     *      @param [in] physicalPort    The physical port to check.
         *      @param [in] referencedPort  The component port referenced by the physical port.
         *      @param [in] context         Context to help locate the error.
         */
        void findErrorsInPhysicalPort(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physicalPort,
            QSharedPointer<AL_IPXACTModels::Port> referencedPort, QString const& context) const;

        /*!
         *  Find errors within the mapping.
         *
         *      @param [in] errors          List of found errors.
         *      @param [in] logical         The mapped logical port.
         *      @param [in] physical        The mapped physical port.
	     *      @param [in] logicalPort     The logical port abstraction.
	     *      @param [in] physicalPort    The physical port to check.
         *      @param [in] context         Context to help locate the error.
         */
        void findErrorsInPortConnection(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logical,
            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physical, QSharedPointer<AL_IPXACTModels::PortAbstraction> logicalPort,
            QSharedPointer<AL_IPXACTModels::Port> physicalPort, QString const& context) const;

        /*!
         * Parse expression and check if it is valid.
         *
         *     @param [in] expression  The expression to parse
         *
         *     @return Indication if the expression is valid and the parsed value.
         */
         std::pair<bool, quint64> checkAndParseExpression(QString const & expression) const;

        /*!
         *  Get the referenced logical port.
         *
         *      @param [in] portName    The name of the referenced logical port.
         *
         *      @return The referenced logical port.
         */
        QSharedPointer<AL_IPXACTModels::PortAbstraction> findLogicalPort(QString const& portName) const;

        /*!
         *  Find the referenced physical port.
         *
         *      @param [in] portName    The name of the referenced physical port.
         *
         *      @return The referenced physical port.
         */
        QSharedPointer<AL_IPXACTModels::Port> findPhysicalPort(QString const& portName) const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The expression parser to use.
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

        //! The currently available ports.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > availablePorts_;

	    //! The used abstraction definition.
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> abstractionDefinition_;

        //! Interface mode of the containing bus interface.
        General::InterfaceMode interfaceMode_;

        //! The system group name in case of system mode.
        QString systemGroup_;

        //! The library interface.
        AL_KactusAPI::LibraryInterface* libraryHandler_;

        //! Name of the bus interface for port map validation error context. Added: 05.06.2026
        QString _ContainingBusName;
    };


} // namespace Validator
} // namespace AL_KactusAPI

