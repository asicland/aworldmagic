#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ConfigurationEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 19.08.2011
//
// Description:
// Editor to edit the design configurations for component.
//-----------------------------------------------------------------------------

#include "ConfigurationEditor.h"
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>















#include <UI/Common/DesignWidget.h>
#include <UI/Common/DesignDiagram.h>

#include <UI/Dialogs/createConfigurationDialog/CreateConfigurationDialog.h>

#include <UI/Widgets/vlnvDisplayer/VLNVDisplayer.h>

#include <UI/Widgets/ParameterGroupBox/ParameterGroupBox.h>













namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ConfigurationEditor::ConfigurationEditor()
    //-----------------------------------------------------------------------------
    ConfigurationEditor::ConfigurationEditor(AL_KactusAPI::LibraryInterface* handler, QWidget *parent):
    QWidget(parent),
        library_(handler),
        addNewButton_(new QPushButton(QIcon(":resources/Res/add.png"), "Add...", this)),
        configurationSelector_(new QComboBox(this)),
        configurationDisplay_(new VLNVDisplayer(this, VLNV(), true)),    
        activeViewEditor_(new ActiveViewEditor(this)),
        topComponent_(nullptr),
        designWidget_(nullptr)
    {
        configurationDisplay_->setFlat(true);
        configurationDisplay_->setTitle(tr("Design Configuration VLNV"));
        configurationDisplay_->setToolTip(tr("Add new Design Configuration"));

        activeViewEditor_->setFlat(true);

	    setuplayout();
	    setupConnections();
	    clear();
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurationEditor::setConfiguration()
    // Changed: 13.10.2026 — Previous designWidget_ is a QPointer, so disconnect is
    // skipped after the design tab was deleted with DrawingBoard signals blocked.
    //-----------------------------------------------------------------------------
    void ConfigurationEditor::setConfiguration(DesignWidget* designWidget)
    {
        // Changed: 13.10.2026 — Skip disconnect when the previous design was deleted
        // while DrawingBoard signals were blocked. QPointer is null in that case.
        if (designWidget_)
        {
            designWidget_->disconnect(this);
        }

        designWidget_ = designWidget;
        topComponent_ = designWidget_->getEditedComponent();

        connect(designWidget_, SIGNAL(refreshed()),	this, SLOT(onRefresh()), Qt::UniqueConnection);
        // Changed: 14.10.2026 — ActiveViewEditor keeps contentChanged. The receiver is TabDocument::signalContentChanged.
        connect(activeViewEditor_, &ActiveViewEditor::contentChanged,
            designWidget_, &DesignWidget::signalContentChanged, Qt::UniqueConnection);

        addNewButton_->setDisabled(designWidget_->isProtected());

        configurationSelector_->disconnect(this);
        configurationSelector_->clear();
        configurationSelector_->addItems(findPossibleViews());
        configurationSelector_->setCurrentText(designWidget_->getOpenViewName());

        connect(configurationSelector_, SIGNAL(currentTextChanged(QString const&)),
            this, SIGNAL(configurationChanged(QString const&)), Qt::UniqueConnection);
        connect(configurationSelector_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onConfigurationChanged(QString const&)), Qt::UniqueConnection);

        activeViewEditor_->setDesign(designWidget_);

        bool hasConfiguration = designWidget_->getDiagram()->getDesignConfiguration().isNull() == false;

        configurationDisplay_->setVisible(hasConfiguration);
        if (hasConfiguration)
        {
            configurationDisplay_->setVLNV(designWidget_->getDiagram()->getDesignConfiguration()->getVlnv());
        }

        // Display this widget.
        //parentWidget()->raise();
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurationEditor::clear()
    // Changed: 13.10.2026 — Skip disconnect when designWidget_ was already deleted.
    //-----------------------------------------------------------------------------
    void ConfigurationEditor::clear()
    {
        // Changed: 13.10.2026 — Skip disconnect when the design was already deleted.
        // QPointer is null after that delete.
        if (designWidget_)
        {
            designWidget_->disconnect(this);
            designWidget_ = nullptr;
        }

        configurationSelector_->clear();

        addNewButton_->setDisabled(true);

        activeViewEditor_->clear();
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurationEditor::onRefresh()
    //-----------------------------------------------------------------------------
    void ConfigurationEditor::onRefresh()
    {
        setConfiguration(designWidget_);
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurationEditor::setLocked()
    //-----------------------------------------------------------------------------
    void ConfigurationEditor::setLocked(bool locked)
    {
        addNewButton_->setDisabled(locked);

        activeViewEditor_->setLocked(locked);
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurationEditor::onAdd()
    //-----------------------------------------------------------------------------
    void ConfigurationEditor::onAdd()
    {
	    askSave();
	
        const AL_IPXACTModels::KactusAttribute::Implementation designImplementation = designWidget_->getImplementation();

	    // Create dialog to input the settings for the new configuration.
	    CreateConfigurationDialog dialog(library_, topComponent_, designImplementation, this);
	    if (dialog.exec() == QDialog::Rejected)
        {
		    return;
	    }

	    QApplication::setOverrideCursor(Qt::WaitCursor);

        createAndSaveConfiguration(dialog);

        createTopLevelReferenceToConfiguration(dialog.getConfigurationVLNV(), dialog.getConfigurationName(), 
            designImplementation);

	    designWidget_->setDesign(topComponent_->getVlnv(), dialog.getConfigurationName());
        designWidget_->setProtection(false);

	    setConfiguration(designWidget_);

        emit(designConfigurationChanged(designWidget_->getDiagram()->getDesignConfiguration()));

        QApplication::restoreOverrideCursor();
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurationEditor::createAndSaveConfiguration()
    //-----------------------------------------------------------------------------
    void ConfigurationEditor::createAndSaveConfiguration(CreateConfigurationDialog const& dialog)
    {
        QString directoryPath = QFileInfo(library_->getPath(topComponent_->getVlnv())).absolutePath();

        VLNV designVLNV = dialog.getDesignVLNV();
        VLNV const& configurationVLNV = dialog.getConfigurationVLNV();

        // Create the configuration.
        QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConfiguration(new AL_IPXACTModels::DesignConfiguration(configurationVLNV));
        designConfiguration->setDesignConfigImplementation(AL_IPXACTModels::KactusAttribute::HW);
        designConfiguration->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());

        // Set the configuration to reference the same design.
        if (dialog.designSelection() == CreateConfigurationDialog::USE_EXISTING)
        {        
            designConfiguration->setDesignRef(designWidget_->getDiagram()->getDesign()->getVlnv());
        }

        // Create a new design.
        else if (dialog.designSelection() == CreateConfigurationDialog::CREATE_EMPTY)
        {
            QSharedPointer<AL_IPXACTModels::Design> design = QSharedPointer<AL_IPXACTModels::Design>(new AL_IPXACTModels::Design(designVLNV));
            library_->writeModelToFile(directoryPath, design);

            designConfiguration->setDesignRef(designVLNV);
        }

        // Copy the design.
        else // CreateConfigurationDialog::CREATE_COPY
        {
            QSharedPointer<AL_IPXACTModels::Design> design = designWidget_->getDiagram()->getDesign();
            design->setVlnv(designVLNV);
            library_->writeModelToFile(directoryPath, design);

            designConfiguration->setDesignRef(designVLNV);
        }

        library_->writeModelToFile(directoryPath, designConfiguration);
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurationEditor::createTopLevelReferenceToConfiguration()
    //-----------------------------------------------------------------------------
    void ConfigurationEditor::createTopLevelReferenceToConfiguration(VLNV const& configurationVLNV, 
        QString const& viewName, const AL_IPXACTModels::KactusAttribute::Implementation designImplementation)
    {    
        // create new view for the component and set it to reference to the configuration
        if (designImplementation == AL_IPXACTModels::KactusAttribute::HW || designImplementation == AL_IPXACTModels::KactusAttribute::SW)
        {
            QSharedPointer<AL_IPXACTModels::View> view (new AL_IPXACTModels::View(viewName));
            view->setDesignConfigurationInstantiationRef(viewName);
            topComponent_->getViews()->append(view);

            QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> instantiation(
                new AL_IPXACTModels::DesignConfigurationInstantiation(viewName));
            QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> configurationReference(
                new AL_IPXACTModels::ConfigurableVLNVReference(configurationVLNV));
            instantiation->setDesignConfigurationReference(configurationReference);
            topComponent_->getDesignConfigurationInstantiations()->append(instantiation);
        }
        else if (designImplementation == AL_IPXACTModels::KactusAttribute::Implementation::SYSTEM)
        {
            QSharedPointer<AL_IPXACTModels::SystemView> view (new AL_IPXACTModels::SystemView(viewName));
            view->setHierarchyRef(configurationVLNV);

            QList<QSharedPointer<AL_IPXACTModels::SystemView> > componentSystemViews = topComponent_->getSystemViews();
            componentSystemViews.append(view);
            topComponent_->setSystemViews(componentSystemViews);
        }

        library_->writeModelToFile(topComponent_);
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurationEditor::onConfigurationChanged()
    //-----------------------------------------------------------------------------
    void ConfigurationEditor::onConfigurationChanged(QString const& newConfigName)
    {
	    askSave();

	    if (designWidget_)
        {
		    bool wasLocked = designWidget_->isProtected();

		    designWidget_->setDesign(topComponent_->getVlnv(), newConfigName);
		    designWidget_->setProtection(wasLocked);

		    setConfiguration(designWidget_);
    
            emit(designConfigurationChanged(designWidget_->getDiagram()->getDesignConfiguration()));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurationEditor::findPossibleViews()
    //-----------------------------------------------------------------------------
    QStringList ConfigurationEditor::findPossibleViews()
    {
        QStringList hierViewNames;

        const AL_IPXACTModels::KactusAttribute::Implementation designImplementation = designWidget_->getImplementation();
        if (designImplementation == AL_IPXACTModels::KactusAttribute::HW || designImplementation == AL_IPXACTModels::KactusAttribute::SW)
        {
            hierViewNames = topComponent_->getHierViews();
        }
        else if (designImplementation == AL_IPXACTModels::KactusAttribute::Implementation::SYSTEM)
        {
            hierViewNames = topComponent_->getSystemViewNames();
        } 

        VLNV currentDesign = designWidget_->getIdentifyingVLNV();

        QStringList possibleViews;
        for (QString const& viewName : hierViewNames)
        {
            // the vlnv that the component references
            VLNV viewDesign;
            if (designImplementation == AL_IPXACTModels::KactusAttribute::HW || designImplementation == AL_IPXACTModels::KactusAttribute::SW)
            {
                viewDesign = topComponent_->getHierRef(viewName);
            }
            else if (designImplementation ==  AL_IPXACTModels::KactusAttribute::Implementation::SYSTEM)
            {
                viewDesign = topComponent_->getHierSystemRef(viewName);
            }

            if (library_->getDesignVLNV(viewDesign) == currentDesign)
            {
                possibleViews.append(viewName);
            }
        }

        return possibleViews;
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurationEditor::setuplayout()
    //-----------------------------------------------------------------------------
    void ConfigurationEditor::setuplayout()
    {
        QHBoxLayout* buttonLayout = new QHBoxLayout();
        buttonLayout->addWidget(new QLabel(tr("Select configuration:")));
        buttonLayout->addWidget(configurationSelector_, 1);
        buttonLayout->addWidget(addNewButton_);

        QVBoxLayout* topLayout = new QVBoxLayout(this);    
        topLayout->addLayout(buttonLayout);
        topLayout->addWidget(configurationDisplay_);
        topLayout->addWidget(activeViewEditor_);
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurationEditor::setupConnections()
    //-----------------------------------------------------------------------------
    void ConfigurationEditor::setupConnections()
    {
        connect(addNewButton_, SIGNAL(clicked(bool)), this, SLOT(onAdd()), Qt::UniqueConnection);

        connect(configurationSelector_, SIGNAL(currentTextChanged(QString const&)),
            this, SIGNAL(configurationChanged(QString const&)), Qt::UniqueConnection);
        connect(configurationSelector_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onConfigurationChanged(QString const&)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurationEditor::askSave()
    // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
    //-----------------------------------------------------------------------------
    void ConfigurationEditor::askSave()
    {
	    if (designWidget_ && designWidget_->isModified())
        {
            QWidget* const owner = window() != nullptr ? window() : this;
            // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
		    if (MetroMessageDialog::ShowYesNo(
                owner,
			    tr("Do you want to save changes to %1?").arg(designWidget_->getDocumentName()),
                QString()) == EMessageDialogResult::Affirmative)
            {
			    designWidget_->save();
            }
	    }
    }

}; // end of 'namespace AL_UI'