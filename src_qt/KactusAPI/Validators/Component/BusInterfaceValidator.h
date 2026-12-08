//-----------------------------------------------------------------------------
// File: BusInterfaceValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 01.12.2015
//
// Description:
// Validator for the ipxact:busInterface.
//-----------------------------------------------------------------------------

#pragma once















namespace AL_KactusAPI
{
namespace Validator
{
    class AbstractionTypeValidator;
    class PortMapValidator;

    //-----------------------------------------------------------------------------
    //! Validator for the ipxact:busInterface.
    //-----------------------------------------------------------------------------
    //class IPXACTMODELS_EXPORT BusInterfaceValidator
    class AL_KactusAPI_EXPORT BusInterfaceValidator
    {
    public:

        /*!
         *  The constructor.
         *
         *      @param [in] expressionParser    The parse to use for solving expressions.
         *      @param [in] choices             List of available choices.
         *      @param [in] views               List of available views.
         *      @param [in] ports               List of available ports.
         *      @param [in] addressSpaces       List of available address spaces.
         *      @param [in] memoryMaps          List of available memory maps.
         *      @param [in] busInterfaces       List of available bus interfaces.
         *      @param [in] fileSets            List of available file sets.
         *      @param [in] remapStates         List of available remap states.
         *      @param [in] portMapValidator    Validator used for port maps.
         *      @param [in] parameterValidator  Validator used for parameters.
         *      @param [in] libraryHandler      The library interface.
         */
        BusInterfaceValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Choice> > > choices,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::View> > > views,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > ports,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AddressSpace> > > addressSpaces,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::MemoryMap> > > memoryMaps,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > > busInterfaces,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileSet> > > fileSets,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::RemapState> > > remapStates,
            QSharedPointer<PortMapValidator> portMapValidator,
            QSharedPointer<ParameterValidator> parameterValidator,
            AL_KactusAPI::LibraryInterface* libraryHandler);

	    //! The destructor.
	    virtual ~BusInterfaceValidator();
    
        /*!
         *  Change the available component elements.
         *
         *      @param [in] newChoices          The new choices.
         *      @param [in] newViews            The new views.
         *      @param [in] newPorts            The new ports.
         *      @param [in] newAddressSpaces    The new address spaces.
         *      @param [in] newMemoryMaps       The new memory maps.
         *      @param [in] newBusInterfaces    The new bus interfaces.
         *      @param [in] newFileSets         The new file sets.
         *      @param [in] newRemapStates      The new remap states.
         */
        void componentChange(QSharedPointer<AL_IPXACTModels::Component> newComponent,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Choice> > > newChoices,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::View> > > newViews,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > newPorts,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AddressSpace> > > newAddressSpaces,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::MemoryMap> > > newMemoryMaps,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > > newBusInterfaces,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileSet> > > newFileSets,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::RemapState> > > newRemapStates);

        /*!
         *  Get the used abstraction type validator.
         *
         *      @return The used abstraction type validator.
         */
        QSharedPointer<AbstractionTypeValidator> getAbstractionValidator() const;

        /*!
         *  Validates the given bus interface.
         *
         *      @param [in] busInterface    The selected bus interface.
         *
         *      @return True, if the bus interface is valid IP-XACT, otherwise false.
         */
        virtual bool validate(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface) const;

        /*!
         *  Check if the name is valid.
         *
         *      @param [in] busInterface    The selected bus interface.
         *
         *      @return True, if the name is valid, otherwise false.
         */
        bool hasValidName(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface) const;

        /*!
         *  Check if the is present value is valid.
         *
         *      @param [in] isPresent   The selected is present value.
         *
         *      @return True, if the is present is valid, otherwise false.
         */
        bool hasValidIsPresent(QString const& isPresent) const;

        /*!
         *  Check if the bus type is valid.
         *
         *      @param [in] busInterface    The selected bus interface.
         *
         *      @return True, if the bus type is valid, otherwise false.
         */
        bool hasValidBusType(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface) const;

        /*!
         *  Check if the abstraction types are valid.
         *
         *      @param [in] busInterface    The selected bus interface.
         *
         *      @return True, if the abstraction types are valid, otherwise false.
         */
        bool hasValidAbstractionTypes(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface) const;

        /*!
         *  Check if the bus interface mode is valid.
         *
         *      @param [in] busInterface    The selected bus interface.
         *
         *      @return True, if the bus interface mode is valid, otherwise false.
         */
        bool hasValidInterfaceMode(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface) const;

        /*!
         *  Check if the bits in LAU value is valid.
         *
         *      @param [in] busInterface    The selected bus interface.
         *
         *      @return True, if the bits in LAU value is valid, otherwise false.
         */
        bool hasValidBitsInLAU(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface) const;

        /*!
         *  Check if the bit steering is valid.
         *
         *      @param [in] busInterface    The selected bus interface.
         *
         *      @return True, if the bit steering is valid, otherwise false.
         */
        bool hasValidBitSteering(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface) const;

        /*!
         *  Check if the bus interface contains valid parameters.
         *
         *      @param [in] busInterface    The selected bus interface.
         *
         *      @return True, if the parameters are valid, otherwise false.
         */
        bool hasValidParameters(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface) const;

        /*!
         *  Locate errors within a bus interface.
         *
         *      @param [in] errors          List of found errors.
         *      @param [in] busInterface    The selected busInterface.
         *      @param [in] context         Context to help locate the error.
         */
        virtual void findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
            QString const& context) const;

        /*!
         *  Check if the selected transparent bridges are valid.
         *
         *      @param [in] bridges     The selected transparent bridges.
         *
         *      @return True, if the bridges are valid, otherwise false.
         */
        bool slaveInterfaceHasValidBridges(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::TransparentBridge> > > bridges) const;

    private:

	    // Disable copying.
	    BusInterfaceValidator(BusInterfaceValidator const& rhs);
	    BusInterfaceValidator& operator=(BusInterfaceValidator const& rhs);

        /*!
         *  Check if the master interface is valid.
         *
         *      @param [in] master  The selected master interface.
         *
         *      @return True, if the master interface is valid, otherwise false.
         */
        bool hasValidMasterInterface(QSharedPointer<AL_IPXACTModels::MasterInterface> master) const;

        /*!
         *  Check if the slave interface is valid.
         *
         *      @param [in] busInterface    The containing bus interface.
         *      @param [in] slave           The selected slave interface.
         *
         *      @return True, if the slave interface is valid, otherwise false.
         */
        bool hasValidSlaveInterface(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface, QSharedPointer<AL_IPXACTModels::SlaveInterface> slave)
            const;

        /*!
         *  Check if the slave interface has a valid memory map reference.
         *
         *      @param [in] busInterface    The containing bus interface
         *      @param [in] slave           The selected slave interface.
         *
         *      @return True, if the memory map reference is valid, otherwise false.
         */
        bool slaveInterfaceHasValidMemoryMapRef(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
            QSharedPointer<AL_IPXACTModels::SlaveInterface> slave) const;

        /*!
         *  Check if a slave interface bridge have a valid master interface reference.
         *
         *      @param [in] bridge  The selected bridge.
         *
         *      @return True, if the master interface reference is valid, otherwise false.
         */
        bool slaveBridgeReferencesValidMaster(QSharedPointer<AL_IPXACTModels::TransparentBridge> bridge) const;

        /*!
         *  Check if the slave interface file set reference group is valid.
         *
         *      @param [in] slave   The selected slave interface.
         *
         *      @return True, if the slave interface file set reference group is valid, otherwise false.
         */
        bool slaveInterfaceFileSetRefGroupsAreValid(QSharedPointer<AL_IPXACTModels::SlaveInterface> slave) const;

        /*!
         *  Check if a file set reference is valid.
         *
         *      @param [in] fileSet reference   The selected file set reference.
         *
         *      @return True, if the file set reference is valid, otherwise false.
         */
        bool slaveFileSetReferenceIsValid(QString const& fileSetReference) const;

        /*!
         *  Check if the system interface is valid.
         *
         *      @param [in] busInterface    The containing bus interface.
         *      @param [in] systemGroup     The selected system group
         *
         *      @return True, if the system interface is valid, otherwise false.
         */
        // Changed: 14.09.2026 — Accept system groups inherited via BusDefinition extends.
        bool hasValidSystemInterface(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface, QString const& systemGroup) const;

        /*!
         *  Check if the mirrored slave interface is valid.
         *
         *      @param [in] mirroredSlave   The selected mirrored slave interface.
         *
         *      @return True, if the mirrored slave interface is valid, otherwise false.
         */
        bool hasValidMirroredSlaveInterface(QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> mirroredSlave) const;

        /*!
         *  Check if the mirrored slave interface range is valid.
         *
         *      @param [in] mirroredSlave   The selected mirrored slave interface.
         *
         *      @return True, if the range is valid, otherwise false.
         */
        bool mirroredSlaveRangeIsValid(QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> mirroredSlave) const;

        /*!
         *  Check if the mirrored slave interface remap address is valid.
         *
         *      @param [in] remapAddress    The selected remap address.
         *
         *      @return True, if the remap address is valid, otherwise false.
         */
        bool mirroredSlaveRemapAddressIsValid(QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface::RemapAddress> remapAddress) const;

        /*!
         *  Check if the mirrored slave interface remap address remap state is valid.
         *
         *      @param [in] remapAddress    The selected mirrored slave interface remap address.
         *
         *      @return True, if the mirrored slave interface remap address is valid, otherwise false.
         */
        bool mirroredSlaveStateIsValid(QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface::RemapAddress> remapAddress) const;

        /*!
         *  Check if the monitor interface is valid.
         *
         *      @param [in] busInterface        The containing bus interface.
         *      @param [in] monitorInterface    The selected monitor interface.
         *
         *      @return True, if the monitor interface is valid, otherwise false.
         */
        bool hasValidMonitorInterface(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
            QSharedPointer<AL_IPXACTModels::BusInterface::MonitorInterface> monitorInterface) const;

        /*!
         *  Check if the interface reference has a valid presence.
         *
         *      @param [in] interfacePresence   The presence of the original interface.
         *      @param [in] targetPresence      The presence of the target interface.
         *
         *      @return True, if the interface reference has a valid presence, otherwise false.
         */
        bool interfaceReferenceHasValidPresence(QString const& interfacePresence, QString const& targetPresence) const;

        /*!
         *  Find errors within name.
         *
         *      @param [in] errors          List of found errors.
         *      @param [in] busInterface    The selected bus interface.
         *      @param [in] context         Context to help locate the error.
         */
        void findErrorsInName(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
            QString const& context) const;

        /*!
         *  Find errors within isPresent.
         *
         *      @param [in] errors          List of found errors.
         *      @param [in] busInterface    The selected bus interface.
         *      @param [in] context         Context to help locate the error.
         */
        void findErrorsInIsPresent(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
            QString const& context) const;

        /*!
         *  Find errors within bus type.
         *
         *      @param [in] errors          List of found errors.
         *      @param [in] busInterface    The selected bus interface.
         *      @param [in] context         Context to help locate the error.
         */
        void findErrorsInBusType(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
            QString const& context) const;

        /*!
         *  Find errors within parameters.
         *
         *      @param [in] errors          List of found errors.
         *      @param [in] busInterface    The selected bus interface.
         *      @param [in] context         Context to help locate the error.
         */
        void findErrorsInParameters(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
            QString const& context) const;

        /*!
         *  Find errors within abstraction types.
         *
         *      @param [in] errors          List of found errors.
         *      @param [in] busInterface    The selected bus interface.
         *      @param [in] context         Context to help locate the error.
         */
        void findErrorsInAbstractionTypes(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
            QString const& context) const;

        /*!
         *  Find errors within interface mode.
         *
         *      @param [in] errors                  List of found errors.
         *      @param [in] busInterface            The selected bus interface.
         *      @param [in] busInterfaceContext     Context information of the bus interface
         *      @param [in] containingContext       Context to help locate the error.
         */
        void findErrorsInInterfaceMode(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
            QString const& busInterfaceContext, QString const& containingContext) const;

        /*!
         *  Find errors within master interface.
         *
         *      @param [in] errors      List of found errors.
         *      @param [in] master      The selected master interface.
         *      @param [in] context     Context to help locate the error.
         */
        void findErrorsInMasterInterface(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::MasterInterface> master,
            QString const& context) const;

        /*!
         *  Find errors within slave interface.
         *
         *      @param [in] errors          List of found errors.
         *      @param [in] busInterface    The containing bus interface.
         *      @param [in] slave           The selected slave interface.
         *      @param [in] context         Context to help locate the error.
         */
        void findErrorsInSlaveInterface(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
            QSharedPointer<AL_IPXACTModels::SlaveInterface> slave, QString const& context) const;

        /*!
         *  Find errors within system mode.
         *
         *      @param [in] errors          List of found errors.
         *      @param [in] systemGroup     The selected system group.
         *      @param [in] busInterface    The containing bus interface.
         *      @param [in] context         Context to help locate the error.
         */
        // Changed: 14.09.2026 — Accept system groups inherited via BusDefinition extends.
        void findErrorsInSystemInterface(QVector<QString>& errors, QString const& systemGroup,
            QSharedPointer<AL_IPXACTModels::BusInterface> busInterface, QString const& context) const;

        /*!
         *  Find errors within mirrored slave interface.
         *
         *      @param [in] errors          List of found errors.
         *      @param [in] mirroredSlave   The selected mirrored slave interface.
         *      @param [in] context         Context to help locate the error.
         */
        void findErrorsInMirroredSlaveInterface(QVector<QString>& errors,
            QSharedPointer<AL_IPXACTModels::MirroredSlaveInterface> mirroredSlave, QString const& context) const;

        /*!
         *  Find errors within monitor interface.
         *
         *      @param [in] errors      List of found errors.
         *      @param [in] monitor     The selected monitor interface.
         *      @param [in] context     Context to help locate the error.
         */
        void findErrorsInMonitorInterface(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
            QSharedPointer<AL_IPXACTModels::BusInterface::MonitorInterface> monitor, QString const& context) const;

        /*!
         *  Find errors within bis in LAU.
         *
         *      @param [in] errors          List of found errors.
         *      @param [in] busInterface    The selected bus interface.
         *      @param [in] context         Context to help locate the error.
         */
        void findErrorsInBitsInLAU(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
            QString const& context) const;

        /*!
         *  Find errors within bit steering.
         *
         *      @param [in] errors          List of found errors.
         *      @param [in] busInterface    The selected bus interface.
         *      @param [in] context         Context to help locate the error.
         */
        void findErrorsInBitSteering(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
            QString const& context) const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The expression parser to use.
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

        //! The currently available choices.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Choice> > > availableChoices_;

        //! The currently available views.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::View> > > availableViews_;

        //! The currently available ports.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > availablePorts_;

        //! The currently available address spaces.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AddressSpace> > > availableAddressSpaces_;

        //! The currently available memory maps.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::MemoryMap> > > availableMemoryMaps_;

        //! The currently available bus interfaces.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > > availableBusInterfaces_;
    
        //! The currently available file sets.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileSet> > > availableFileSets_;

        //! The currently available remap states.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::RemapState> > > availableRemapStates_;

        //! The library interface.
        AL_KactusAPI::LibraryInterface* libraryHandler_;

        //! Validator for parameters.
        QSharedPointer<ParameterValidator> parameterValidator_;

        //! Validator for abstraction types.
        QSharedPointer<AbstractionTypeValidator> abstractionValidator_;
    };


} // namespace Validator
} // namespace AL_KactusAPI

