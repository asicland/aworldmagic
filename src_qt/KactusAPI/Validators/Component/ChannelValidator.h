//-----------------------------------------------------------------------------
// File: ChannelValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Janne Virtanen
// Date: 19.11.2015
//
// Description:
// Validator for ipxact:Channel.
//-----------------------------------------------------------------------------

#pragma once










namespace AL_KactusAPI
{
namespace Validator
{

    //-----------------------------------------------------------------------------
    //! Validator for ipxact:Channel.
    //-----------------------------------------------------------------------------
    //class IPXACTMODELS_EXPORT ChannelValidator
    class AL_KactusAPI_EXPORT ChannelValidator
{
public:

	/*!
	 *  The constructor.
	 *
	 */
    ChannelValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > > componentBusInterfaces);

	//! The destructor.
	~ChannelValidator() = default;
    
    /*!
     *  Change the available bus interfaces.
     *
     *      @param [in] newBusInterfaces    The new bus interfaces.
     */
    void componentChange(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > > newBusInterfaces);

    /*!
     *  Validates the given Channel.
     *
     *      @param [in] Channel           The Channel to validate.
     *
     *      @return True, if the Channel is valid IP-XACT, otherwise false.
     */
    virtual bool validate(QSharedPointer<AL_IPXACTModels::Channel> channel) const;

    bool hasValidBusInterfaceReferences(QSharedPointer<AL_IPXACTModels::Channel> channel) const;

    /*!
     *  Finds possible errors in a Channel and creates a list of them.
     *
     *      @param [in] errors      List of found errors.
     *      @param [in] Channel   The Channel whose errors to find.
     *      @param [in] context     Context to help locate the errors.
     */
    virtual void findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Channel> channel,
		QString const& context) const;

private:

    /*!
     *  Check if the name is valid.
     *
     *      @param [in] name    The name to be evaluated.
     *
     *      @return True, if the name is valid, otherwise false.
     */
    bool hasValidName(QString const& name) const;

	// Disable copying.
	ChannelValidator(ChannelValidator const& rhs);
	ChannelValidator& operator=(ChannelValidator const& rhs);
    
    /*!
     *  Checks if the given name for referencing a bus interface is valid.
     *
     *      @param [in] interfaceName   The name of the bus interface to check.
     *
     *      @return True, if the reference is valid, otherwise false.
     */
    bool isValidBusIntefaceReference(QString const& interfaceName) const;
        
    /*!
     *  Checks if the given name for referencing a bus interface is for a mirrored interface.
     *
     *      @param [in] interfaceName   The name of the bus interface to check.
     *
     *      @return True, if the reference is for a mirrored interface, otherwise false.
     */ 
    bool isReferenceToMirroredInterface(QString const& interfaceName) const;

    //! The bus interfaces of the containing component.
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > > busInterfaces_;

    //! The expression parser to use.
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;
};


} // namespace Validator
} // namespace AL_KactusAPI

