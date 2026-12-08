//-----------------------------------------------------------------------------
// File: SystemDesignConfigurationValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 09.02.2016
//
// Description:
// Validator for the kactus2:systemDesignConfiguration.
//-----------------------------------------------------------------------------

#pragma once












namespace AL_KactusAPI
{
namespace Validator
{
    class SystemViewConfigurationValidator;

//-----------------------------------------------------------------------------
//! Validator for the kactus2:systemDesignConfiguration.
//-----------------------------------------------------------------------------
//class IPXACTMODELS_EXPORT SystemDesignConfigurationValidator : public DesignConfigurationValidator
class AL_KactusAPI_EXPORT SystemDesignConfigurationValidator : public DesignConfigurationValidator
{
public:

    /*!
     *  The constructor.
     *
     *      @param [in] parser      The used expression parser.
     *      @param [in] library     The used library interface.
     */
    SystemDesignConfigurationValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> parser, AL_KactusAPI::LibraryInterface* library);

	//! The destructor.
	~SystemDesignConfigurationValidator();
    
    /*!
     *  Check if the view configurations are valid.
     *
     *      @param [in] designConfiguration     The selected design configuration.
     *
     *      @return True, if the view configurations are valid, otherwise false.
     */
    virtual bool hasValidViewConfigurations(QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConfiguration) const;

private:

	// Disable copying.
	SystemDesignConfigurationValidator(SystemDesignConfigurationValidator const& rhs);
	SystemDesignConfigurationValidator& operator=(SystemDesignConfigurationValidator const& rhs);

    /*!
     *  Check if the view configuration references a hw component instances.
     *
     *      @param [in] viewConfiguration   The view configuration to check.
     *      @param [in] hwInstances         The currently available hw component instances.
     */
    bool viewConfigurationReferencesHWInstance(QSharedPointer<AL_IPXACTModels::ViewConfiguration> viewConfiguration,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > > hwInstances) const;

    /*!
     *  Find errors in view configurations.
     *
     *      @param [in] errors                  List of found errors.
     *      @param [in] designConfiguration     The selected design configuration.
     *      @param [in] context                 Context to help locate the errors.
     */
    virtual void findErrorsInViewConfigurations(QVector<QString>& errors,
        QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConfiguration, QString const& context) const;

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

    //! The used system view configuration validator.
    QSharedPointer<SystemViewConfigurationValidator> systemViewConfigurationValidator_;
};


} // namespace Validator
} // namespace AL_KactusAPI

