#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

//-----------------------------------------------------------------------------
// File: FileSetsEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 25.5.2012
//
// Description:
// The editor to add/remove/edit file sets of a component.
//-----------------------------------------------------------------------------

#include "FileSetsEditor.h"
#include "FileSetsDelegate.h"








#include <UI/Widgets/summaryLabel/SummaryLabel.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: FileSetsEditor::FileSetsEditor()
    //-----------------------------------------------------------------------------
    FileSetsEditor::FileSetsEditor(QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* libInterface,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, AL_KactusAPI::FileSetInterface* fileSetInterface):
    ItemEditor(component, libInterface),
    splitter_(Qt::Vertical, this),
    view_(&splitter_),
    model_(fileSetInterface, parameterFinder, this),
    proxy_(this),
    // Changed: 08.12.2026 — Global Library passes the component XML so REPO_* is [IP Root]/repo.
    dependencyEditor_(component, QFileInfo(libInterface->getPath(component->getVlnv())).path(), &splitter_,
        libInterface->AL_WorkType() == EWorkType::Design_GlobalLibaray
            ? libInterface->getPath(component->getVlnv())
            : QString()),
    firstShow_(true),
    fileSetInterface_(fileSetInterface),
    availableFileSets_(component->getFileSets())
    {
        fileSetInterface_->setFileSets(availableFileSets_);

        proxy_.setSourceModel(&model_);

        view_.setModel(&proxy_);
        view_.setItemDelegate(new FileSetsDelegate(this));
        view_.setItemsDraggable(false);
        view_.setAllowImportExport(true);

        QString defPath = libInterface->getDirectoryPath(ItemEditor::component()->getVlnv()) + 
            QStringLiteral("/fileSetList.csv");

        view_.SetDefaultCsvExportPath(defPath);

        setupLayout();

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&model_, &FileSetsModel::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&model_, &FileSetsModel::fileSetAdded, this, &ItemEditor::signalChildAdded, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&model_, &FileSetsModel::fileSetRemoved, this, &ItemEditor::signalChildRemoved, Qt::UniqueConnection);

        connect(&model_, SIGNAL(contentChanged()), &dependencyEditor_, SLOT(refresh()), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&dependencyEditor_, &FileDependencyEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        connect(&dependencyEditor_, SIGNAL(dependenciesChanged()),
            this, SIGNAL(dependenciesChanged()), Qt::UniqueConnection);
        connect(&dependencyEditor_, SIGNAL(fileSetAdded(AL_IPXACTModels::FileSet*)),
            &model_, SLOT(onFileSetAdded(AL_IPXACTModels::FileSet*)), Qt::UniqueConnection);
        connect(&dependencyEditor_, SIGNAL(fileAdded(File*)), this, SIGNAL(fileAdded(File*)), Qt::UniqueConnection);
        connect(&dependencyEditor_, SIGNAL(filesUpdated()), this, SIGNAL(filesUpdated()), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&view_, &AL_UI_BASE::EditableTableView::signalAddItem, &model_, &FileSetsModel::onAddItem, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, &model_, &FileSetsModel::onRemoveItem, Qt::UniqueConnection);

        connect(&model_, SIGNAL(decreaseReferences(QString)), this,
            SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetsEditor::refresh()
    //-----------------------------------------------------------------------------
    void FileSetsEditor::refresh()
    {
        fileSetInterface_->setFileSets(availableFileSets_);

        view_.update();
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetsEditor::showEvent()
    //-----------------------------------------------------------------------------
    void FileSetsEditor::showEvent( QShowEvent* event )
    {
        QWidget::showEvent(event);
        emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/filesets.html");
        
        if (firstShow_)
        {
            dependencyEditor_.scan();
            firstShow_ = false;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetsEditor::refreshDependencyModel()
    //-----------------------------------------------------------------------------
    void FileSetsEditor::refreshDependencyModel()
    {
        dependencyEditor_.refresh();
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetsEditor::setupLayout()
    //-----------------------------------------------------------------------------
    void FileSetsEditor::setupLayout()
    {
        SummaryLabel* summaryLabel = new SummaryLabel(tr("File sets summary"), this);

        QGroupBox* dependencyWidget = new QGroupBox(tr("File dependencies"), this);

        QVBoxLayout* dependencyLayout = new QVBoxLayout(dependencyWidget);
        dependencyLayout->addWidget(&dependencyEditor_);

        splitter_.addWidget(&view_);
        splitter_.addWidget(dependencyWidget);

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(summaryLabel, 0, Qt::AlignCenter);
        layout->addWidget(&splitter_, 1);
        layout->setContentsMargins(0, 0, 0, 0);
    }

}; // end of 'namespace AL_UI'