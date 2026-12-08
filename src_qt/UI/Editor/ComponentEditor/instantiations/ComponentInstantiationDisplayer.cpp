#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentInstantiationDisplayer.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 26.01.2016
//
// Description:
// Display widget for component instantiations.
//-----------------------------------------------------------------------------

#include "ComponentInstantiationDisplayer.h"



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationDisplayer::ComponentInstantiationDisplayer()
    //-----------------------------------------------------------------------------
    ComponentInstantiationDisplayer::ComponentInstantiationDisplayer(QWidget* parent):
    QGroupBox(tr("Implementation details"), parent), 
        instantiation_(QSharedPointer<AL_IPXACTModels::ComponentInstantiation>()),
        languageLabel_(new QLabel(this)),
        libraryLabel_(new QLabel(this)),
        packageLabel_(new QLabel(this)),
        moduleNameLabel_(new QLabel(this)),
        architectureLabel_(new QLabel(this)),
        configurationLabel_(new QLabel(this)),
        filesetsLabel_(new QLabel(this))
    {
        setupLayout();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationDisplayer::~ComponentInstantiationDisplayer()
    //-----------------------------------------------------------------------------
    ComponentInstantiationDisplayer::~ComponentInstantiationDisplayer()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationDisplayer::refresh()
    //-----------------------------------------------------------------------------
    void ComponentInstantiationDisplayer::refresh()
    {    
        if (instantiation_)
        {
            QString language = instantiation_->getLanguage();
            if (instantiation_->isLanguageStrict())
            {
                language.append(" (strict)");
            }

            languageLabel_->setText(language);
            libraryLabel_->setText(instantiation_->getLibraryName());
            packageLabel_->setText(instantiation_->getPackageName());
            moduleNameLabel_->setText(instantiation_->getModuleName());
            architectureLabel_->setText(instantiation_->getArchitectureName());
            configurationLabel_->setText(instantiation_->getConfigurationName());
            filesetsLabel_->setText(instantiation_->getFileSetReferences()->join(", "));
        }

        setVisible(instantiation_.isNull() == false);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationDisplayer::setInstantiation()
    //-----------------------------------------------------------------------------
    void ComponentInstantiationDisplayer::setInstantiation(QSharedPointer<AL_IPXACTModels::ComponentInstantiation> instantiation)
    {
        instantiation_ = instantiation;
        refresh();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationDisplayer::setupLayout()
    //-----------------------------------------------------------------------------
    void ComponentInstantiationDisplayer::setupLayout()
    {
        QFormLayout* implementationLayout = new QFormLayout(this);

        implementationLayout->addRow(tr("Language:"), languageLabel_);
        implementationLayout->addRow(tr("Library:"), libraryLabel_);
        implementationLayout->addRow(tr("Package:"), packageLabel_);
        implementationLayout->addRow(tr("Module name:"), moduleNameLabel_);
        implementationLayout->addRow(tr("Architecture:"), architectureLabel_);
        implementationLayout->addRow(tr("Configuration:"), configurationLabel_);
        implementationLayout->addRow(tr("File sets:"), filesetsLabel_);
    }

}; // end of 'namespace AL_UI'