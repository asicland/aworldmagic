#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: SystemDesignConfigurationValidator.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 09.02.2016
//
// Description:
// Validator for the kactus2:systemDesignConfiguration.
//-----------------------------------------------------------------------------


#include "SystemDesignConfigurationValidator.h"











namespace AL_KactusAPI
{
namespace Validator
{

//-----------------------------------------------------------------------------
// Function: SystemDesignConfigurationValidator::SystemDesignConfigurationValidator()
//-----------------------------------------------------------------------------
SystemDesignConfigurationValidator::SystemDesignConfigurationValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> parser,
    AL_KactusAPI::LibraryInterface* library):
DesignConfigurationValidator(parser, library),
systemViewConfigurationValidator_()
{
    systemViewConfigurationValidator_ =
        QSharedPointer<SystemViewConfigurationValidator>(new SystemViewConfigurationValidator(library, parser));
}

//-----------------------------------------------------------------------------
// Function: SystemDesignConfigurationValidator::~DesignConfigurationValidator()
//-----------------------------------------------------------------------------
SystemDesignConfigurationValidator::~SystemDesignConfigurationValidator()
{

}

//-----------------------------------------------------------------------------
// Function: SystemDesignConfigurationValidator::hasValidViewConfigurations()
//-----------------------------------------------------------------------------
bool SystemDesignConfigurationValidator::hasValidViewConfigurations(
    QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConfiguration) const
{
    if (!designConfiguration->getViewConfigurations()->isEmpty())
    {
        if (designConfiguration->getDesignRef().isValid())
        {
            QSharedPointer<AL_IPXACTModels::Design> referencedDesign =
                getLibraryHandler()->getDesign(designConfiguration->getDesignRef());

            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > > hwInstances =
                referencedDesign->getComponentInstances();

            getViewConfigurationValidator()->changeComponentInstances(hwInstances);
            systemViewConfigurationValidator_->changeComponentInstances(hwInstances);

            QVector<QString> instanceNames;
            foreach (QSharedPointer<AL_IPXACTModels::ViewConfiguration> viewConfiguration,
                *designConfiguration->getViewConfigurations())
            {
				if ( instanceNames.contains(viewConfiguration->getInstanceName() ) )
				{
					return false;
				}
					
				if ( viewConfigurationReferencesHWInstance(viewConfiguration, hwInstances) )
				{
					if ( !getViewConfigurationValidator()->validate(viewConfiguration) )
					{
						return false;
					}
				}
				else if ( !systemViewConfigurationValidator_->validate(viewConfiguration) )
                {
                    return false;
                }

                instanceNames.append(viewConfiguration->getInstanceName());
            }
        }
        else
        {
            return false;
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: SystemDesignConfigurationValidator::viewConfigurationReferencesHWInstance()
//-----------------------------------------------------------------------------
bool SystemDesignConfigurationValidator::viewConfigurationReferencesHWInstance(
    QSharedPointer<AL_IPXACTModels::ViewConfiguration> viewConfiguration,
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > > hwInstances) const
{
    foreach (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance, *hwInstances)
    {
        if (viewConfiguration->getInstanceName() == instance->getInstanceName())
        {
            return true;
        }
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: SystemDesignConfigurationValidator::findErrorsInViewConfigurations()
//-----------------------------------------------------------------------------
void SystemDesignConfigurationValidator::findErrorsInViewConfigurations(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConfiguration, QString const& context) const
{
    if (!designConfiguration->getViewConfigurations()->isEmpty())
    {
        if (designConfiguration->getDesignRef().isValid())
        {
            QSharedPointer<AL_IPXACTModels::Design> referencedDesign =
                getLibraryHandler()->getDesign(designConfiguration->getDesignRef());

            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > > hwInstances;

            if (referencedDesign)
            {
                hwInstances = referencedDesign->getComponentInstances();

                getViewConfigurationValidator()->changeComponentInstances(hwInstances);
                systemViewConfigurationValidator_->changeComponentInstances(hwInstances);
            }

            QVector<QString> instanceNames;
            QVector<QString> duplicateNames;
            foreach (QSharedPointer<AL_IPXACTModels::ViewConfiguration> viewConfiguration,
                *designConfiguration->getViewConfigurations())
            {
                if (instanceNames.contains(viewConfiguration->getInstanceName()) &&
                    !duplicateNames.contains(viewConfiguration->getInstanceName()))
                {
                    errors.append(QObject::tr("View configuration name '%1' within %2 is not unique.")
                        .arg(viewConfiguration->getInstanceName()).arg(context));
                    duplicateNames.append(viewConfiguration->getInstanceName());
                }
                else
                {
                    instanceNames.append(viewConfiguration->getInstanceName());
                }

                if (hwInstances && viewConfigurationReferencesHWInstance(viewConfiguration, hwInstances))
                {
                    getViewConfigurationValidator()->findErrorsIn(errors, viewConfiguration, context);
                }
                else
                {
                    systemViewConfigurationValidator_->findErrorsIn(errors, viewConfiguration, context);
                }
            }
        }
    }
}


} // namespace Validator
} // namespace AL_KactusAPI
