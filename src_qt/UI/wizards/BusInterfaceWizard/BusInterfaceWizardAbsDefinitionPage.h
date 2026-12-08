//-----------------------------------------------------------------------------
// File: BusInterfaceWizardBusDefinitionPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 23.05.2023
//
// Description:
// Bus interface wizard page for editing bus and abstraction definitions.
//-----------------------------------------------------------------------------

#pragma once




#include <UI/Editor/AbstractionDefinitionEditorEx2/AbstractionDefinitionEditor.h>





class AbstractionDefinition;
class BusDefinition;
class BusInterface;




class PortAbstraction;


namespace AL_UI
{

    class BusInterfaceWizard;
    //-----------------------------------------------------------------------------
    //! Abstraction editor page for the interface wizard.
    //-----------------------------------------------------------------------------
    class BusInterfaceWizardAbsDefinitionPage : public QWizardPage
    {
    Q_OBJECT
public:

    //! Selection for signal naming source.
    enum SignalNamingPolicy
    {
        NAME = 0,
        DESCRIPTION
    };

    /*!
     *  The constructor.
     *
     *      @param [in] component       The component whose bus interface is being edited.
     *      @param [in] busIf           The bus interface being edited.
     *      @param [in] lh              The component library handler.
     *      @param [in] physicalPorts   Physical ports used in logical signal generation.
     *      @param [in] parent          The parent wizard.
     *      @param [in] absDefVLNV      VLNV of the editable abstraction defintion.
     *      @param [in] namingPolicy    Policy for naming generated logical signals.
     */
    BusInterfaceWizardAbsDefinitionPage(QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf, AL_KactusAPI::LibraryInterface* lh, 
        QStringList physicalPorts,
        BusInterfaceWizard* parent,
        VLNV& absDefVLNV,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        SignalNamingPolicy namingPolicy = NAME);

    /*!
     *  Destructor.
     */
    ~BusInterfaceWizardAbsDefinitionPage() final = default;

    // Disable copying.
    BusInterfaceWizardAbsDefinitionPage(BusInterfaceWizardAbsDefinitionPage const& rhs) = delete;
    BusInterfaceWizardAbsDefinitionPage& operator=(BusInterfaceWizardAbsDefinitionPage const& rhs) = delete;

    /*!
     *  Returns the ID of the next page.
     */
    virtual int nextId() const;

    /*!
     *  Initializes the page.
     */
    virtual void initializePage();

    /*!
     *  Validates the page.
     */
    virtual bool validatePage();

public slots:

    //! Handler for port abstraction renaming.
    virtual void portRenamed(QString const& oldName, QString const& newName);

    //! Handler for port abstraction removal.
    virtual void portRemoved(QString const& portName, const General::InterfaceMode mode);

private:

    /*!
    *  Sets the page layout.
    */
    void setupLayout();

    /*!
     *  Creates the logical ports to the abstraction definition and initial mapping of physical ports to the
     *  created logical ports. 
     *
     *      @param [in] physPorts   The physical ports from which the logical ports are generated. 
     *      @param [in] absDef      The abstraction definition to create the ports to.
     */
    void createLogicalPortsAndMappings(QStringList const& physPorts, QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef);

    /*!
     *  Creates initial mapping of physical ports to a single logical port.
     *
     *      @param [in] physPorts       The physical ports to map.
     *      @param [in] logicalPort     The logical port to map to.
     *      @param [in] logicalPort     The direction of the logical port.
     */
    void createLogicalMappings(QStringList const& physPorts, QString const& logicalPort, 
        AL_IPXACTModels::DirectionTypes::Direction logicalDirection);

    /*!
     *  Creates port maps to the bus interface based on the initial mapping.     
     */
    void createPortMaps();

    /*!
     *  Finds a logical port by name.
     *
     *      @param [in] portName    The name of the port to find.
     *      @param [in] ports       The group of ports to search.
     *
     *      @return The searched port or 0 if port was not found in the group.
     */
    QSharedPointer<AL_IPXACTModels::PortAbstraction> findPortByName(QString const& portName, 
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortAbstraction> > > ports);


    /*!
     *  Creates a port abstraction.
     *
     *      @param [in] portName        Name of the port.
     *      @param [in] portDirection   Direction of the port.
     *      @param [in] portWidth       Width of the port.
     *
     *      @return The created port.
     */
    QSharedPointer<AL_IPXACTModels::PortAbstraction> createAbsPort(QString const& portName, AL_IPXACTModels::DirectionTypes::Direction portDirection,
        int portWidth );

    /*!
     *  Get the size of a port.
     *
     *      @param [in] targetPort  The port whose size is being searched for.
     *
     *      @return The size of the port.
     */
    int getPortSize(QSharedPointer<AL_IPXACTModels::Port> targetPort) const;

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

    //! The library handler.
    AL_KactusAPI::LibraryInterface* handler_;

    //! The component whose bus interface is being edited.
    QSharedPointer<AL_IPXACTModels::Component> component_;

    //! The bus interface being edited.
    QSharedPointer<AL_IPXACTModels::BusInterface> busIf_;

    //! The abstraction definition VLNV.
    VLNV absDefVLNV_;

    //! The limited set of physical ports to show in the port maps.
    QStringList physicalPorts_;

    //! The editor for abstraction definition. Changed: 04.09.2026 — Ex2 AL_UI_ABSDEF_EDITOR.
    AL_UI_ABSDEF_EDITOR::AbstractionDefinitionEditor editor_;

    //! The source for logical signal names.
    SignalNamingPolicy portNamesPolicy_;

    //! Mapping for logic signal generation. Physical port names as keys and generated abstract signals as values.
    QMap<QString, QString > portMappings_;

    //! Flag for indicating changes on the page. 
    bool hasChanged_;

    //! Enumeration for port mapping generation.
    enum PortMapGenerationMode
    {
        NO_GENERATION = 0,
        GENERATE_SINGLE,
        GENERATE_ALL
    };

    //! The active mode for generation.
    PortMapGenerationMode mappingMode_;

    //! The used expression parser.
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

    };

}; // end of 'namespace AL_UI'

