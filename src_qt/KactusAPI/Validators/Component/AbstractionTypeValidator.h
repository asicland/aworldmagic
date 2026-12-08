//-----------------------------------------------------------------------------
// File: AbstractionTypeValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 19.01.2018
//
// Description:
// Validator for the ipxact:abstractionType.
//-----------------------------------------------------------------------------

#pragma once


namespace AL_KactusAPI
{
namespace Validator
{
    class PortMapValidator;

    //-----------------------------------------------------------------------------
    //! Validator for the ipxact:abstractionType.
    //-----------------------------------------------------------------------------
    //class IPXACTMODELS_EXPORT AbstractionTypeValidator
    class AL_KactusAPI_EXPORT AbstractionTypeValidator
    {
    private:
        QSharedPointer<AL_IPXACTModels::Component> _CurrentComponent;

        //! Bus interface name for error log context (validate session).
        mutable QString _ContainingBusName;

        //! Abstraction definition VLNV string for error log context (validate session).
        mutable QString _AbsDefVlnv;

    public:

        /*!
         *  The constructor.
         *
         *      @param [in] expressionParser    Expression parser.
         *      @param [in] views               Views contained within the component.
         *      @param [in] portMapValidator    Validator for port maps.
         *      @param [in] library             Interface for the VLNV library.
         */
        AbstractionTypeValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::View> > > views, QSharedPointer<PortMapValidator> portMapValidator,
            AL_KactusAPI::LibraryInterface* library);

        /*!
         *  The destructor.
         */
        virtual ~AbstractionTypeValidator();

        /*!
         *  Change the currently selected component.
         *
         *      @param [in] newViews    Views contained within the new component.
         *      @param [in] newPorts    Ports contained within the new component.
         */
        void changeComponent(QSharedPointer<AL_IPXACTModels::Component> newComponent, 
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::View>>> newViews,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port>>> newPorts);

        /*!
         *  Get the validator for port maps.
         *
         *      @return The port map validator.
         */
        QSharedPointer<PortMapValidator> getPortMapValidator() const;

        /*!
         *  Validates the given abstraction type.
         *
         *      @param [in] abstraction         The selected abstraction type.
         *      @param [in] abstractionList     List of the abstraction types contained within the bus interface.
         *      @param [in] containingBus       Bus interface containing the selected abstraction type.
         *
         *      @return True, if the selected abstraction type is valid, false otherwise.
         */
        virtual bool validate(QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType> > > abstractionList,
            QSharedPointer<AL_IPXACTModels::BusInterface> containingBus) const;

        /*!
         *  Check if the reference to the abstraction definition of the selected abstraction type is valid.
         *
         *      @param [in] abstraction     The selected abstraction type.
         *
         *      @return True, if the abstraction reference is valid, false otherwise.
         */
        bool hasValidAbstractionReference(QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction) const;

        /*!
         *  Check if the view references contained within the selected abstraction type are valid.
         *
         *      @param [in] abstraction         The selected abstraction type.
         *      @param [in] abstractionList     List of the abstraction types contained within the bus interface.
         *
         *      @return True, if the view references are valid, false otherwise.
         */
        bool hasValidViewReferences(QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType> > > abstractionList) const;

        /*!
         *  Check if the selected view reference is valid.
         *
         *      @param [in] viewReference       The selected view reference.
         *      @param [in] abstractionList     List of the abstraction types contained within the bus interface.
         *
         *      @return True, if the selected view reference is valid, false otherwise.
         */
        bool referencedViewIsValid(QString const& viewReference,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType> > > abstractionList) const;

        /*!
         *  Check if the port maps contained within the selected abstraction type are valid.
         *
         *      @param [in] abstraction     The selected abstraction type.
         *      @param [in] containingBus   Bus interface containing the selected abstraction type.
         *
         *      @return True, if the port maps are valid, false otherwise.
         */
        bool hasValidPortMaps(QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction, QSharedPointer<AL_IPXACTModels::BusInterface> containingBus)
            const;

        /*!
         *  Find errors within the selected abstraction type.
         *
         *      @param [in/out] errors          List of the found errors.
         *      @param [in] abstraction         The selected abstraction type.
         *      @param [in] abstractionList     List of the abstraction types contained within the bus interface.
         *      @param [in] containingBus       Bus interface containing the selected abstraction type.
         *      @param [in] context             Context of the errors.
         */
        virtual void findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType> > > abstractionList,
            QSharedPointer<AL_IPXACTModels::BusInterface> containingBus, QString const& context) const;

    private:

        // Disable copying.
        AbstractionTypeValidator(AbstractionTypeValidator const& rhs);
        AbstractionTypeValidator& operator=(AbstractionTypeValidator const& rhs);

        /*!
         *  Check if the selected view reference exists.
         *
         *      @param [in] viewReference   The selected view reference.
         *
         *      @return True, if the view reference exists, false otherwise.
         */
        bool referencedViewExists(QString const& viewReference) const;

        /*!
         *  Check if the selected view reference is used only once in the containing bus interface.
         *
         *      @param [in] viewReference       The selected view reference.
         *      @param [in] abstractionList     List of the abstraction types contained within the bus interface.
         *
         *      @return True, if the selected view is referenced once, false otherwise.
         */
        bool viewIsReferencedOnce(QString const& viewReference,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType> > > abstractionList) const;

        /*!
         *  Get the abstraction definition referenced by the abstraction type.
         *
         *      @param [in] abstractionReference    The VLNV reference of the selected abstraction type.
         *
         *      @return Abstraction definition matching the selected VLNV reference.
         */
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> getAbstractionDefinition(
            QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> abstractionReference) const;

        /*!
         *  Check if the required logical ports have been mapped.
         *
         *      @param [in] containingBus           Bus interface containing the abstraction type.
         *      @param [in] abstractionDefinition   Abstraction definition referenced by the abstraction type.
         *      @param [in] portMaps                List of the port maps contained within the abstraction type.
         *      @param [in] logErrors               When true, emit one log entry per failure (validate path only).
         *
         *      @return True, if the required port abstractions have been mapped, false otherwise.
         */
        bool requiredPortAbstractionsAreMapped(QSharedPointer<AL_IPXACTModels::BusInterface> containingBus,
            QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> abstractionDefinition,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap> > > portMaps,
            bool logErrors = false) const;

        /*!
         *  Update bus/abstraction context used by LogAbstractionTypeError during validate().
         *  Added: 05.06.2026
         */
        void UpdateErrorLogContext(QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction,
            QSharedPointer<AL_IPXACTModels::BusInterface> containingBus) const;

        /*!
         *  Emit an abstraction type validation error with component and bus interface context.
         *  Added: 05.06.2026
         *
         *  Message format: "<description>  comp=[...] busIF=[busName,absDefVlnv,logicalPort]".
         *
         *      @param [in] description       Human-readable error description.
         *      @param [in] logicalPortName   Logical port name for busIF context (may be empty).
         */
        void LogAbstractionTypeError(QString const& description, QString const& logicalPortName = QString()) const;

        /*!
         *  Check if the selected logical port has been referenced in any port maps.
         *
         *      @param [in] portName    Name of the selected logical port.
         *      @param [in] portMaps    List of the contained port maps.
         *
         *      @return True, if the logical port has been mapped, false otherwise.
         */
        bool logicalPortHasReferencingPortMaps(QString const& portName,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap> > > portMaps) const;

        /*!
         *  Check if the logical port has valid presence.
         *
         *      @param [in] abstractionDefinition   Abstraction definition of the abstraction type.
         *      @param [in] logicalPortName         Name of the selected logical port.
         *      @param [in] mode                    Interface mode of the containing bus interface.
         *      @param [in] systemGroup             System group used in the containing bus interface.
         *
         *      @return True, if the logical port has valid presence, false otherwise.
         */
        bool logicalPortHasValidPresence(QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> abstractionDefinition,
            QString const& logicalPortName, General::InterfaceMode mode, QString const& systemGroup) const;

        /*!
         *  Get the selected logical port from the selected abstraction definition.
         *
         *      @param [in] portName                Name of the selected logical port.
         *      @param [in] abstractionDefinition   The selected abstraction definition.
         *
         *      @return The logical port with the selected name.
         */
        QSharedPointer<AL_IPXACTModels::PortAbstraction> getLogicalPort(QString const& portName,
            QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> abstractionDefinition) const;

        /*!
         *  Find errors within the view references of the selected abstraction type.
         *
         *      @param [in/out] errors          List of found errors.
         *      @param [in] abstraction         The selected Abstraction type.
         *      @param [in] abstractionList     List of the abstraction types contained within the bus interface.
         *      @param [in] context             Context of the errors.
         */
        void findErrorsInReferencedViews(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType> > > abstractionList, QString const& context) const;

        /*!
         *  Find errors within the abstraction definition reference of the selected abstraction type.
         *
         *      @param [in/out] errors      List of found errors.
         *      @param [in] abstraction     The selected abstraction type.
         *      @param [in] context         Context of the errors.
         */
        void findErrorsInAbstractionReference(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction,
            QString const& context) const;

        /*!
         *  Find errors within the port maps of the selected abstraction type.
         *
         *      @param [in/out] errors      List of found errors.
         *      @param [in] abstraction     The selected abstraction type.
         *      @param [in] containingBus   Bus interface containing the selected abstraction type.
         *      @param [in] context         Context of the errors.
         */
        void findErrorsInPortMaps(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction,
            QSharedPointer<AL_IPXACTModels::BusInterface> containingBus, QString const& context) const;

        /*!
         *  Find errors within the required port map logical ports.
         *
         *      @param [in/out] errors              List of found errors.
         *      @param [in] context                 Context of the errors.
         *      @param [in] busInterface            Bus interface containing the abstraction definition reference.
         *      @param [in] abstractionDefinition   The selected abstraction definition.
         *      @param [in] portMaps                List of the port maps.
         */
        void findErrorsInRequiredPortAbstractions(QVector<QString>& errors, QString const& context,
            QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
            QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> abstractionDefinition,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap> > > portMaps) const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Interface for the VLNV library.
        AL_KactusAPI::LibraryInterface* library_;

        //! List of the view contained within the containing component.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::View> > > availableViews_;

        //! Validator for port maps.
        QSharedPointer<PortMapValidator> portMapValidator_;

        //! The expression validator.
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;
    };


} // namespace Validator
} // namespace AL_KactusAPI

