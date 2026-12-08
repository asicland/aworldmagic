//-----------------------------------------------------------------------------
// File: SystemViewConfigurationValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 09.02.2016
//
// Description:
// Validator for the kactus2:SystemViewConfiguration.
//-----------------------------------------------------------------------------

#pragma once









namespace AL_KactusAPI
{

class SystemView;

} // namespace AL_KactusAPI

class SWInstance;




namespace AL_KactusAPI
{
namespace Validator
{

//-----------------------------------------------------------------------------
//! Validator for the kactus2:SystemViewConfiguration.
//-----------------------------------------------------------------------------
//class IPXACTMODELS_EXPORT SystemViewConfigurationValidator: public ViewConfigurationValidator
class AL_KactusAPI_EXPORT SystemViewConfigurationValidator: public ViewConfigurationValidator
{
public:

    /*!
     *  The constructor.
     *
     *      @param [in] library     The used library interface.
     *      @param [in] parser      The used expression parser.
     */
    SystemViewConfigurationValidator(AL_KactusAPI::LibraryInterface* library, QSharedPointer<AL_KactusAPI::ExpressionParser> parser);

	//! The destructor.
	~SystemViewConfigurationValidator();

    /*!
     *  Check if the view reference is valid.
     *
     *      @param [in] configuration   The selected view configuration.
     *
     *      @return True, if the view reference is valid, otherwise false.
     */
    virtual bool hasValidViewReference(QSharedPointer<AL_IPXACTModels::ViewConfiguration> configuration);

private:

	// Disable copying.
	SystemViewConfigurationValidator(SystemViewConfigurationValidator const& rhs);
	SystemViewConfigurationValidator& operator=(SystemViewConfigurationValidator const& rhs);

    /*!
     *  Change the currently available views.
     *
     *      @param [in] configuration   The selected view configuration.
     */
    void changeAvailableSystemViews(QSharedPointer<AL_IPXACTModels::ViewConfiguration> configuration);

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

    //! The currently available system views.
    QStringList availableViews_;
};


} // namespace Validator
} // namespace AL_KactusAPI

