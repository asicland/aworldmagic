#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentWizardDependencyPage.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 06.06.2013
//
// Description:
// Dependency analysis page for the component wizard.
//-----------------------------------------------------------------------------
#include "ComponentWizardDependencyPage.h"
#include "ComponentWizardPages.h"

#include <UI/Editor/ComponentEditor/fileSet/FileSetsDelegate.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardDependencyPage::ComponentWizardDependencyPage()
    //-----------------------------------------------------------------------------
    ComponentWizardDependencyPage::ComponentWizardDependencyPage(QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QString const& componentPath,
        AL_KactusAPI::FileSetInterface* fileSetInterface, QWidget* parent):
    QWizardPage(parent),
    component_(component),
    splitter_(Qt::Vertical, this),
    view_(&splitter_),
    model_(fileSetInterface, parameterFinder, this),
    proxy_(this),
    editor_(component_, componentPath, &splitter_),
    fileSetInterface_(fileSetInterface),
    availableFileSets_(component->getFileSets())
    {
        fileSetInterface_->setFileSets(availableFileSets_);

        setTitle(tr("File Sets & Dependency Analysis"));
        setSubTitle(tr("Add files to the component by specifying the source directories, check "
            "file dependencies and create file sets."));
        setFinalPage(true);

        // Set file set view and editor settings.
        proxy_.setSourceModel(&model_);

        view_.setModel(&proxy_);
        view_.setItemDelegate(new FileSetsDelegate(this));
        view_.setItemsDraggable(false);
        view_.setAllowImportExport(false);

        editor_.setCompact(true);
        editor_.setDependenciesEditable(false);

        // Create a container widget for the file set view and its label.
        QWidget* container = new QWidget(this);
    
        QVBoxLayout* containerLayout = new QVBoxLayout(container);
        containerLayout->addWidget(new QLabel(tr("File sets:"), container));
        containerLayout->addWidget(&view_, 1);
        containerLayout->setContentsMargins(0, 0, 0, 0);

        QWidget* container2 = new QWidget(this);

        QVBoxLayout* containerLayout2 = new QVBoxLayout(container2);
        containerLayout2->addWidget(new QLabel(tr("Dependency analysis:"), container2));
        containerLayout2->addWidget(&editor_, 1);
        containerLayout2->setContentsMargins(0, 0, 0, 0);

        // Configure the splitter.
        splitter_.addWidget(container);
        splitter_.addWidget(container2);
        splitter_.setStretchFactor(1, 1);

        QList<int> sizes;
        sizes << 150 << 300;
        splitter_.setSizes(sizes);

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(&splitter_);

        connect(&editor_, SIGNAL(fileSetAdded(FileSet*)),
                &model_, SLOT(onFileSetAdded(FileSet*)), Qt::UniqueConnection);

        connect(&model_, SIGNAL(contentChanged()), &editor_, SLOT(refresh()), Qt::UniqueConnection);

        connect(&editor_, SIGNAL(scanStarted()), this, SIGNAL(completeChanged()), Qt::UniqueConnection);
        connect(&editor_, SIGNAL(scanCompleted()), this, SIGNAL(completeChanged()), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&view_, &AL_UI_BASE::EditableTableView::signalAddItem, &model_, &FileSetsModel::onAddItem, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, &model_, &FileSetsModel::onRemoveItem, Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardDependencyPage::~ComponentWizardDependencyPage()
    //-----------------------------------------------------------------------------
    ComponentWizardDependencyPage::~ComponentWizardDependencyPage()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardDependencyPage::nextId()
    //-----------------------------------------------------------------------------
    int ComponentWizardDependencyPage::nextId() const
    {
        if (component_->getImplementation() == AL_IPXACTModels::KactusAttribute::HW)
        {
            return ComponentWizardPages::IMPORT;
        }
        else
        {
            return ComponentWizardPages::CONCLUSION;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardDependencyPage::initializePage()
    //-----------------------------------------------------------------------------
    void ComponentWizardDependencyPage::initializePage()
    {
        // Clear file sets.
        component_->getFileSets()->clear();

        fileSetInterface_->setFileSets(availableFileSets_);

        model_.refresh();

        // Start the scan.
        editor_.scan();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizardDependencyPage::isComplete()
    //-----------------------------------------------------------------------------
    bool ComponentWizardDependencyPage::isComplete() const
    {
        return !editor_.isScanning();
    }

}; // end of 'namespace AL_UI'