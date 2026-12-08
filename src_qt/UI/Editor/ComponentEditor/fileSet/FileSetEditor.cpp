#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

//-----------------------------------------------------------------------------
// File: FileSetEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 03.02.2011
//
// Description:
// FileSetEditor is an editor used to edit the details of a FileSet.
//-----------------------------------------------------------------------------

#include "FileSetEditor.h"










namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: FileSetEditor::FileSetEditor()
    //-----------------------------------------------------------------------------
    FileSetEditor::FileSetEditor(AL_KactusAPI::LibraryInterface* handler, QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::FileSet> fileSet, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        AL_KactusAPI::FileSetInterface* fileSetInterface, QWidget *parent):
    ItemEditor(component, handler, parent),
    baseLocation_(handler->getPath(component->getVlnv())),
    nameEditor_(fileSet, this),
    groupsEditor_(tr("Group identifiers"), this),
    fileBuilderEditor_(fileSetInterface->getFileBuilderInterface(), parameterFinder, expressionParser,
        expressionFormatter, fileSet->getDefaultFileBuilders(), this),
#ifdef __AL_AWM_MODIFY__
    files_(fileSet->name(), fileSet->getFiles(), fileSetInterface->getFileInterface(), component, handler, this),
#else
    files_(fileSet->getFiles(), fileSetInterface->getFileInterface(), component, handler, this),
#endif
    dependencies_(tr("Dependent directories"), handler->getDirectoryPath(component->getVlnv()), this),
    fileSetInterface_(fileSetInterface),
    availableFileSets_(component->getFileSets())
    {
#ifdef __AL_AWM_MODIFY__
#ifdef _DEBUG
        nameEditor_.setTitle("File set name and description  [AL]");
#else
        nameEditor_.setTitle("File set name and description");
#endif
#else
        nameEditor_.setTitle("File set name and description");
#endif

        setupLayout();

        connectSignals();
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetEditor::~FileSetEditor()
    //-----------------------------------------------------------------------------
    FileSetEditor::~FileSetEditor()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: FileSetEditor::refresh()
    //-----------------------------------------------------------------------------
    void FileSetEditor::refresh()
    {
        fileSetInterface_->setFileSets(availableFileSets_);

	    // set the values for the nameGroupBox
	    nameEditor_.refresh();

        QStringList fileSetGroups;
        for (auto singleGroup : fileSetInterface_->getGroups(nameEditor_.name().toStdString()))
        {
            fileSetGroups.append(QString::fromStdString(singleGroup));
        }

	    // initialize groups 
        groupsEditor_.initialize(fileSetGroups);

	    files_.refresh();

	    fileBuilderEditor_.refresh();

	    // initialize dependencies
        QStringList fileSetDependencies;
        for (auto singleDependency : fileSetInterface_->getDependencies(nameEditor_.name().toStdString()))
        {
            fileSetDependencies.append(QString::fromStdString(singleDependency));
        }


        dependencies_.initialize(fileSetDependencies);
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetEditor::onGroupsChange()
    //-----------------------------------------------------------------------------
    void FileSetEditor::onGroupsChange()
    {
        std::vector<std::string> newGroups;
        for (auto group : groupsEditor_.items())
        {
            newGroups.push_back(group.toStdString());
        }

        fileSetInterface_->setGroups(nameEditor_.name().toStdString(), newGroups);

	    // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
	    emit signalContentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetEditor::onDependenciesChange()
    //-----------------------------------------------------------------------------
    void FileSetEditor::onDependenciesChange()
    {
        std::vector<std::string> newDependencies;
        for (auto dependency : dependencies_.items())
        {
            newDependencies.push_back(dependency.toStdString());
        }

        fileSetInterface_->setDependencies(nameEditor_.name().toStdString(), newDependencies);

	    // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
	    emit signalContentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetEditor::showEvent()
    //-----------------------------------------------------------------------------
    void FileSetEditor::showEvent(QShowEvent* event)
    {
	    QWidget::showEvent(event);
	    emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/fileset.html");
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetEditor::setupLayout()
    //-----------------------------------------------------------------------------
    void FileSetEditor::setupLayout()
    {
        QScrollArea* scrollArea = new QScrollArea(this);
        scrollArea->setWidgetResizable(true);
        scrollArea->setFrameShape(QFrame::NoFrame);
        scrollArea->setContentsMargins(0, 0, 0, 0);

        QVBoxLayout* scrollLayout = new QVBoxLayout(this);
        scrollLayout->addWidget(scrollArea);
        scrollLayout->setContentsMargins(0, 0, 0, 0);

        QWidget* topWidget = new QWidget(scrollArea);

        QGridLayout* topLayout = new QGridLayout(topWidget);
        topLayout->setContentsMargins(0, 0, 0, 0);

        topLayout->addWidget(&nameEditor_, 0, 0, 1, 1);
        topLayout->addWidget(&groupsEditor_, 0, 1, 1, 1);
        topLayout->addWidget(&files_, 1, 0, 1, 2);    
        topLayout->addWidget(&dependencies_, 2, 0, 1, 1);
        topLayout->addWidget(&fileBuilderEditor_, 2, 1, 1, 1);
        topLayout->setRowStretch(0, 1);
        topLayout->setRowStretch(1, 10);
        topLayout->setRowStretch(2, 2);

        scrollArea->setWidget(topWidget);
    }

    //-----------------------------------------------------------------------------
    // Function: fileseteditor::connectSignals()
    //-----------------------------------------------------------------------------
    void FileSetEditor::connectSignals()
    {
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&nameEditor_, &NameGroupEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&files_, &FilesEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&files_, &FilesEditor::fileAdded, this, &ItemEditor::signalChildAdded, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&files_, &FilesEditor::fileRemoved, this, &ItemEditor::signalChildRemoved, Qt::UniqueConnection);
        connect(&files_, SIGNAL(fileMoved(int, int)), this, SIGNAL(childMoved(int, int)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&fileBuilderEditor_, &FileBuildersEditor::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);

        connect(&groupsEditor_, SIGNAL(contentChanged()),	this, SLOT(onGroupsChange()), Qt::UniqueConnection);

        connect(&dependencies_, SIGNAL(contentChanged()), this, SLOT(onDependenciesChange()), Qt::UniqueConnection);

        connect(&fileBuilderEditor_, SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(&fileBuilderEditor_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        connect(&files_, SIGNAL(fileRenamed(std::string const&, std::string const&)),
            this, SIGNAL(fileRenamed(std::string const&, std::string const&)), Qt::UniqueConnection);
    }

}; // end of 'namespace AL_UI'