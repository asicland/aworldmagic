//-----------------------------------------------------------------------------
// File: MetaInstance.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Janne Virtanen
// Date: 11.01.2017
//
// Description:
// An instance of a component instance within a hierarchy with its parameters and interfaces parsed.
//-----------------------------------------------------------------------------
#pragma once

#include <Plugins/common/HDLParser/MetaComponent.h>

class MessageMediator;

namespace AL_Plugins
{

    //-----------------------------------------------------------------------------
    // An instance of a component instance within a hierarchy with its parameters and interfaces parsed.
    //-----------------------------------------------------------------------------
    class MetaInstance : public MetaComponent
    {
    public:

	    /*!
	     *  The constructor.
         *
         *      @param [in] componentInstance   The instance under inspection.
         *      @param [in] library             The library which is expected to contain the parsed documents.
         *      @param [in] messages            For message output.
         *      @param [in] component           The instantiated component.
         *      @param [in] activeView          The active view for the component. May be null.
	     */
        MetaInstance(
            QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance,
                AL_KactusAPI::LibraryInterface* designInterface,
                AL_KactusAPI::LibraryInterface* libraryInterface,
                MessageMediator* messages,
                QSharedPointer<AL_IPXACTModels::Component> component,
                QSharedPointer<AL_IPXACTModels::View> activeView);

	    //! The destructor.
        virtual ~MetaInstance() = default;
    
        // Disable copying.
        MetaInstance(MetaInstance const& rhs) = delete;
        MetaInstance& operator=(MetaInstance const& rhs) = delete;

	    /*!
	     *  Parses the interfaces and ports for explicit values of this particular meta instance.
         *
         */
        void parseInstance();

        /*!
        *   Parses the expression using the parser and returns the result.
        */
        static QString parseExpression(AL_KactusAPI::IPXactSystemVerilogParser const& parser, QString const& expression);
    
        /*!
         *  Returns list of culled interfaces.
         */
        QSharedPointer<QMap<QString,QSharedPointer<MetaInterface> > > getInterfaces() { return interfaces_; }
    
    /*!
     *  Returns the associated component instance.
     */
    QSharedPointer<AL_IPXACTModels::ComponentInstance> getComponentInstance() const { return componentInstance_; }

        /*!
         *  Stores Verilog text for one instance parameter override.
         *  Added: 23.10.2026
         *
         *  The evaluated numeric parameter value stays on Parameter::getValue() for port
         *  geometry. This map keeps the hierarchical expression, such as UART_BIT_INTR_LSB,
         *  that the instance parameter assignment should print.
         *
         *  @param [in] parameterId        Parameter value id. Empty ids are ignored.
         *  @param [in] verilogExpression  Verilog expression to print inside #().
         */
        void SetVerilogParameterValue(QString const& parameterId, QString const& verilogExpression);

        /*!
         *  Returns the stored Verilog expression for an instance parameter.
         *  Added: 23.10.2026
         *
         *  @param [in] parameterId  Parameter value id.
         *
         *  @return The stored expression, or an empty string when this parameter has none.
         */
        QString VerilogParameterValue(QString const& parameterId) const;

    private:
    
        /*!
         *  Parse the interfaces of the component instance.
         */
        void parseInterfaces();
    
        /*!
         *  Culls and parses the ports of the component.
         *
         *      @param [in] parser          Used to parse expressions.
         */
        void parsePorts(AL_KactusAPI::IPXactSystemVerilogParser const& parser);
    
        /*!
         *  Creates assignments for port maps.
         *
         *      @param [in] parser          Used to parse expressions.
         */
        void parsePortAssignments(AL_KactusAPI::IPXactSystemVerilogParser const& parser);

        /*!
         *  Finds the mapped logical port bounds for a port map.
         *
         *      @param [in] parser          Used for parsing the bounds.
         *      @param [in] portMap         The port map for the which to find the logical bounds.
         *
         *      @return The logical port bounds for the port map in an instance.
         */
	    QPair<QString, QString> logicalPortBoundsInMapping(AL_KactusAPI::IPXactSystemVerilogParser const& parser,
            QSharedPointer<AL_IPXACTModels::PortMap> portMap) const;
    
        /*!
         *  Finds the mapped physical port bounds for a port map.
         *
         *      @param [in] parser          Used for parsing the bounds.
         *      @param [in] portMap         The port map for the which to find the physical bounds.
         *
         *      @return The physical port bounds for the port map in an instance.
         */
        QPair<QString, QString> physicalPortBoundsInMapping(AL_KactusAPI::IPXactSystemVerilogParser const& parser,
            QSharedPointer<AL_IPXACTModels::PortMap> portMap) const;

        /*!
         *  Unpacked array select from the physical port map, including brackets.
         *  Empty when the port map has no index. Added: 28.11.2026
         */
        QString arrayIndexInMapping(AL_KactusAPI::IPXactSystemVerilogParser const& parser,
            QSharedPointer<AL_IPXACTModels::PortMap> portMap) const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The matching IP-XACT component instance.
        QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance_;

        //! The Design interface.
        AL_KactusAPI::LibraryInterface* designInterface_;

        //! The component library.
        AL_KactusAPI::LibraryInterface* libraryInterface_;

        //! The parsed interfaces of the instance, keyed with its name.
        QSharedPointer<QMap<QString, QSharedPointer<MetaInterface> > > interfaces_;

        //! Verilog text for an instance parameter override, keyed by parameter value id. Added: 23.10.2026
        QMap<QString, QString> _VerilogParameterValues;
    };

} // namespace AL_Plugins


