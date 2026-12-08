#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: DocumentValidator.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 09.02.2018
//
// Description:
// <Short description of the class/file contents>
//-----------------------------------------------------------------------------

#include "DocumentValidator.h"














namespace AL_KactusAPI
{
namespace Validator
{

    //-----------------------------------------------------------------------------
    // Function: DocumentValidator::DocumentValidator()
    //-----------------------------------------------------------------------------
    DocumentValidator::DocumentValidator(LibraryInterface* library) :
        library_(library),
        abstractionValidator_(library_, QSharedPointer<ExpressionParser>(new SystemVerilogExpressionParser())),
        busValidator_(library_, QSharedPointer<ExpressionParser>(new SystemVerilogExpressionParser())),
        catalogValidator_(),
        componentValidatorFinder_(new ParameterCache(QSharedPointer<AL_IPXACTModels::Component>())),
        componentValidator_(QSharedPointer<ExpressionParser>(new IPXactSystemVerilogParser(componentValidatorFinder_)),
            library_),
        designValidatorFinder_(new ListParameterFinder()),
        designValidator_(QSharedPointer<ExpressionParser>(new IPXactSystemVerilogParser(designValidatorFinder_)), library_),
        designConfigurationValidator_(QSharedPointer<ExpressionParser>(new SystemVerilogExpressionParser()), library_),
        systemDesignConfigurationValidator_(QSharedPointer<ExpressionParser>(new SystemVerilogExpressionParser()), library_)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: DocumentValidator::validate()
    //-----------------------------------------------------------------------------
    bool DocumentValidator::validate(QSharedPointer<AL_IPXACTModels::Document> document)
    {
        VLNV::IPXactType documentType = document->getVlnv().getType();
        if (documentType == VLNV::ABSTRACTIONDEFINITION)
        {        
            return abstractionValidator_.validate(document.dynamicCast<AL_IPXACTModels::AbstractionDefinition>());
        }
        else if (documentType == VLNV::BUSDEFINITION)
        {
            return busValidator_.validate(document.dynamicCast<AL_IPXACTModels::BusDefinition>());
        } 
        else if (documentType == VLNV::CATALOG)
        {
            return catalogValidator_.validate(document.dynamicCast<AL_IPXACTModels::Catalog>());
        }
        else if (documentType == VLNV::COMPONENT)
        {
            QSharedPointer<AL_IPXACTModels::Component> currentComponent = document.dynamicCast<AL_IPXACTModels::Component>();
            changeComponentValidatorParameterFinder(currentComponent);

            return componentValidator_.validate(currentComponent);
        }
        else if (documentType == VLNV::DESIGN)
        {
            QSharedPointer<AL_IPXACTModels::Design> currentDesign = document.dynamicCast<AL_IPXACTModels::Design>();
            designValidatorFinder_->setParameterList(currentDesign->getParameters());

            return designValidator_.validate(currentDesign);
        }
        else if (documentType == VLNV::DESIGNCONFIGURATION)
        {
            QSharedPointer<AL_IPXACTModels::DesignConfiguration> configuration = document.dynamicCast<AL_IPXACTModels::DesignConfiguration>();

            if (configuration->getImplementation() == AL_IPXACTModels::KactusAttribute::Implementation::SYSTEM)
            {
                return systemDesignConfigurationValidator_.validate(configuration);
            }
            else
            {
                return designConfigurationValidator_.validate(configuration);
            }
        }
        else if (documentType == VLNV::APIDEFINITION || documentType == VLNV::COMDEFINITION)
        {
            return true;
        }
    
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: DocumentValidator::findErrorsInDocument()
    //-----------------------------------------------------------------------------
    void DocumentValidator::findErrorsIn(QSharedPointer<AL_IPXACTModels::Document> document, QVector<QString>& errorList)
    {
        // Check if the document XML is valid and if not then print errors of the document..
        VLNV::IPXactType documentType = document->getVlnv().getType();
        if (documentType == VLNV::BUSDEFINITION)
        {
            findErrorsInBusDefinition(document.dynamicCast<AL_IPXACTModels::BusDefinition>(), errorList);
        }
        else if (documentType == VLNV::ABSTRACTIONDEFINITION)
        {
            findErrorsInAbstractionDefinition(document.dynamicCast<AL_IPXACTModels::AbstractionDefinition>(), errorList);
        }
        else if (documentType == VLNV::COMPONENT)
        {
            findErrorsInComponent(document.dynamicCast<AL_IPXACTModels::Component>(), errorList);
        }
        else if (documentType == VLNV::DESIGN)
        {
            findErrorsInDesign(document.dynamicCast<AL_IPXACTModels::Design>(), errorList);
        }
        else if (documentType == VLNV::DESIGNCONFIGURATION)
        {
            findErrorsInDesignConfiguration(document.dynamicCast<AL_IPXACTModels::DesignConfiguration>(), errorList);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DocumentValidator::changeComponentValidatorParameterFinder()
    //-----------------------------------------------------------------------------
    void DocumentValidator::changeComponentValidatorParameterFinder(QSharedPointer<AL_IPXACTModels::Component> targetComponent)
    {
        componentValidatorFinder_->setComponent(targetComponent);
    }

    //-----------------------------------------------------------------------------
    // Function: DocumentValidator::findErrorsInBusDefinition()
    //-----------------------------------------------------------------------------
    void DocumentValidator::findErrorsInBusDefinition(QSharedPointer<AL_IPXACTModels::BusDefinition> busDefinition,
        QVector<QString>& errorList)
    {
        BusDefinitionValidator validator(
            library_, QSharedPointer<ExpressionParser>(new SystemVerilogExpressionParser()));
        validator.findErrorsIn(errorList, busDefinition);
    }

    //-----------------------------------------------------------------------------
    // Function: DocumentValidator::findErrorsInAbstractionDefinition()
    //-----------------------------------------------------------------------------
    void DocumentValidator::findErrorsInAbstractionDefinition(QSharedPointer<AL_IPXACTModels::AbstractionDefinition> abstraction,
        QVector<QString>& errorList)
    {
        AbstractionDefinitionValidator validator(library_,
            QSharedPointer<ExpressionParser>(new SystemVerilogExpressionParser()));
        validator.findErrorsIn(errorList, abstraction);
    }

    //-----------------------------------------------------------------------------
    // Function: DocumentValidator::findErrorsInComponent()
    //-----------------------------------------------------------------------------
    void DocumentValidator::findErrorsInComponent(QSharedPointer<AL_IPXACTModels::Component> component, QVector<QString>& errorList)
    {
        changeComponentValidatorParameterFinder(component);

        componentValidator_.findErrorsIn(errorList, component);
    }

    //-----------------------------------------------------------------------------
    // Function: DocumentValidator::findErrorsInDesign()
    //-----------------------------------------------------------------------------
    void DocumentValidator::findErrorsInDesign(QSharedPointer<AL_IPXACTModels::Design> design, QVector<QString>& errorList)
    {
        designValidatorFinder_->setParameterList(design->getParameters());
        designValidator_.findErrorsIn(errorList, design);
    }

    //-----------------------------------------------------------------------------
    // Function: DocumentValidator::findErrorsInDesignConfiguration()
    //-----------------------------------------------------------------------------
    void DocumentValidator::findErrorsInDesignConfiguration(QSharedPointer<AL_IPXACTModels::DesignConfiguration> configuration,
        QVector<QString>& errorList)
    {
        if (configuration->getImplementation() == AL_IPXACTModels::KactusAttribute::Implementation::SYSTEM)
        {
            systemDesignConfigurationValidator_.findErrorsIn(errorList, configuration);
        }
        else
        {
            designConfigurationValidator_.findErrorsIn(errorList, configuration);
        }
    }


} // namespace Validator
} // namespace AL_KactusAPI