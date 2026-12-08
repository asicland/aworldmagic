//-----------------------------------------------------------------------------
// File: RemapStateValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 27.11.2015
//
// Description:
// Validator for the ipxact:remapState.
//-----------------------------------------------------------------------------

#pragma once








namespace AL_KactusAPI
{
namespace Validator
{

    //-----------------------------------------------------------------------------
    //! Validator for the ipxact:remapState.
    //-----------------------------------------------------------------------------
    //class IPXACTMODELS_EXPORT RemapStateValidator
    class AL_KactusAPI_EXPORT RemapStateValidator
{
public:

	/*!
	 *  The constructor.
	 *
	 *      @param [in] expressionParser    The parser to use for solving expressions.
     *      @param [in] ports               The available component ports.
	 */
    RemapStateValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > ports);

	//! The destructor.
	~RemapStateValidator() = default;
    
    /*!
     *  Change the available ports.
     *
     *      @param [in] newPorts    The new ports.
     */
    void componentChange(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > newPorts);

    /*!
     *  Validates the given remap state.
     *
     *      @param [in] remapState  The remap state to validate.
     *
     *      @return True, if the remap state is valid IP-XACT, otherwise false.
     */
    bool validate(QSharedPointer<AL_IPXACTModels::RemapState> remapState) const;

    /*!
     *  Check if the remap state has a valid name.
     *
     *      @param [in] remapState  The selected remap state.
     *
     *      @return True, if the name is valid IP-XACT, otherwise false.
     */
    bool hasValidName(QSharedPointer<AL_IPXACTModels::RemapState> remapState) const;

    /*!
     *  Check if the remap state has valid remap ports.
     *
     *      @param [in] remapState  The selected remap state.
     *
     *      @return True, if the remap ports are valid IP-XACT, otherwise false.
     */
    bool hasValidRemapPorts(QSharedPointer<AL_IPXACTModels::RemapState> remapState) const;

    /*!
     *  Locate errors within a remap state.
     *
     *      @param [in] errors      List of found errors.
     *      @param [in] remapState  The selected remap state.
     *      @param [in] context     Context to help locate the error.
     */
    void findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::RemapState> remapState, QString const& context)
        const;

private:

	// Disable copying.
	RemapStateValidator(RemapStateValidator const& rhs);
	RemapStateValidator& operator=(RemapStateValidator const& rhs);
    
    /*!
     *  Check if the remap port has a valid port reference.
     *
     *      @param [in] remapPort   The selected remap port.
     *
     *      @return True, if the port reference is valid IP-XACT, otherwise false.
     */
    bool remapPortHasValidPortReference(QSharedPointer<AL_IPXACTModels::RemapPort> remapPort) const;

    /*!
     *  Check if the remap port has a valid port index.
     *
     *      @param [in] remapPort       The selected remap port.
     *      @param [in] referencedPort  The port referenced by the remap port.
     *
     *      @return True, if the port index is valid IP-XACT, otherwise false.
     */
    bool remapPortHasValidIndex(QSharedPointer<AL_IPXACTModels::RemapPort> remapPort, QSharedPointer<AL_IPXACTModels::Port> referencedPort) const;

    /*!
     *  Check if the remap port has a valid value.
     *
     *      @param [in] remapPort   The selected remap port.
     *
     *      @return True, if the value is valid IP-XACT, otherwise false.
     */
    bool remapPortHasValidValue(QSharedPointer<AL_IPXACTModels::RemapPort> remapPort) const;

    /*!
     *  Find errors within a name.
     *
     *      @param [in] errors      List of found errors.
     *      @param [in] remapState  The selected remap state.
     *      @param [in] context     Context to help locate the error.
     */
    void findErrorsInName(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::RemapState> remapState, QString const& context)
        const;

    /*!
     *  Find errors within remap ports.
     *
     *      @param [in] errors      List of found errors.
     *      @param [in] remapState  The selected remap state.
     *      @param [in] context     Context to help locate the error.
     */
    void findErrorsInRemapPorts(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::RemapState> remapState,
        QString const& context) const;

    /*!
     *  Find errors within remap port port reference.
     *
     *      @param [in] errors      List of found errors.
     *      @param [in] remapPort   The selected remap port.
     *      @param [in] context     Context to help locate the error.
     */
    void findErrorsInRemapPortPortReference(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::RemapPort> remapPort,
        QString const& context) const;

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

    //! The used expression parser.
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

    //! A list of available remap ports.
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > availablePorts_;
};


} // namespace Validator
} // namespace AL_KactusAPI

