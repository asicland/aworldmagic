//-----------------------------------------------------------------------------
// File: FileSetEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 10.05.2012
//
// Description:
// The item for a single file set in the component editor's navigation tree.
//-----------------------------------------------------------------------------
#include <UI/BuildOptions.h>
#include <AL_Comm/Props/RepoMacroPathResolve.h>

#include <UI/Editor/ComponentEditor/fileSet/FileSetEditor.h>

#include "ComponentEditorFileSetItem.h"
#include "ComponentEditorFileItem.h"
#include "ComponentEditorTreeModel.h"




namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileSetItem::ComponentEditorFileSetItem()
    //-----------------------------------------------------------------------------
ComponentEditorFileSetItem::ComponentEditorFileSetItem(QSharedPointer<AL_IPXACTModels::FileSet> fileSet,
    ComponentEditorTreeModel* model, AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
    QSharedPointer<ReferenceCounter> referenceCounter, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
    QSharedPointer<AL_KactusAPI::Validator::FileSetValidator> validator, QSharedPointer<AL_KactusAPI::Validator::FileValidator> fileValidator,
    AL_KactusAPI::FileSetInterface* fileSetInterface, ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
    fileSet_(fileSet),
    files_(fileSet->getFiles()),
    filesetValidator_(validator),
    fileValidator_(fileValidator),
    expressionParser_(expressionParser),
    fileSetInterface_(fileSetInterface)
    {
        setReferenceCounter(referenceCounter);
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);

        int childCount = files_->size();
        for (int i = 0; i < childCount; i++)
        {
            createChild(i);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileSetItem::~ComponentEditorFileSetItem()
    //-----------------------------------------------------------------------------
    ComponentEditorFileSetItem::~ComponentEditorFileSetItem()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileSetItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorFileSetItem::text() const
    {
        return fileSet_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileSetItem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorFileSetItem::isValid() const
    {
        if (!filesetValidator_->validate(fileSet_))
        {
            return false;
        }

        // check that the dependent directories exist
        QString xmlPath = libHandler_->getPath(component_->getVlnv());

        foreach (QString const& relDirPath, *fileSet_->getDependencies())
        {
            // Changed: 08.12.2026 — Global Library REPO_* uses the component XML directory.
            QString absPath;
            if (libHandler_->AL_WorkType() == EWorkType::Design_GlobalLibaray)
            {
                absPath = AL_Comm::Props::ResolveGlobalLibraryRepoMacroFilePath(xmlPath, relDirPath);
            }
            else
            {
                absPath = AL_Comm::Props::ResolveRepoMacroFilePath(relDirPath);
            }
            if (absPath.isEmpty())
            {
                absPath = General::getAbsolutePath(xmlPath, relDirPath);
            }

            if (!QFileInfo(absPath).exists())
            {
                return false;
            }
        }

        return ComponentEditorItem::isValid();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileSetItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorFileSetItem::editor()
    {
        if (!editor_)
        {
            editor_ = new FileSetEditor(libHandler_, component_, fileSet_, parameterFinder_, expressionParser_,
                expressionFormatter_, fileSetInterface_, NULL);
            editor_->setProtection(locked_);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalContentChanged, this, &ComponentEditorFileSetItem::slotEditorChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalChildAdded, this, &ComponentEditorFileSetItem::slotAddChild, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalChildRemoved, this, &ComponentEditorFileSetItem::slotRemoveChild, Qt::UniqueConnection);
            connect(editor_, SIGNAL(childMoved(int, int)), this, SLOT(onMoveChild(int, int)), Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalChildRemoved, this, &ComponentEditorFileSetItem::childRemoved, Qt::UniqueConnection);
            connect(editor_, SIGNAL(fileRenamed(std::string const&, std::string const&)),
                this, SIGNAL(fileRenamed(std::string const&, std::string const&)), Qt::UniqueConnection);

            connectItemEditorToReferenceCounter();
        }

        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileSetItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorFileSetItem::getTooltip() const
    {
        return tr("Contains a list of files and their build commands");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileSetItem::createChild()
    //-----------------------------------------------------------------------------
    void ComponentEditorFileSetItem::createChild(int index)
    {
        QSharedPointer<ComponentEditorFileItem> fileItem(new ComponentEditorFileItem(
            files_->at(index), files_, fileSetInterface_->getFileInterface(), model_, libHandler_, component_,
            fileValidator_, parameterFinder_, expressionParser_, referenceCounter_, this));

        connect(fileItem.data(), SIGNAL(openCSource(QString const&, QSharedPointer<AL_IPXACTModels::Component>)),
                model_, SIGNAL(openCSource(QString const&, QSharedPointer<AL_IPXACTModels::Component>)), Qt::UniqueConnection);
        connect(this, SIGNAL(fileRenamed(std::string const&, std::string const&)),
            fileItem.data(), SIGNAL(fileRenamed(std::string const&, std::string const&)), Qt::UniqueConnection);

        fileItem->setLocked(locked_);
        childItems_.insert(index, fileItem);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileSetItem::onFileAdded()
    //-----------------------------------------------------------------------------
    void ComponentEditorFileSetItem::onFileAdded(AL_IPXACTModels::File* file)
    {
        if (files_->at(files_->size() - 1) != file)
        {
            Q_ASSERT(false);
        }

        slotAddChild(files_->size() - 1);
        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileSetItem::getFileSet()
    //-----------------------------------------------------------------------------
    AL_IPXACTModels::FileSet const* ComponentEditorFileSetItem::getFileSet() const
    {
        return fileSet_.data();
    }

}; // end of 'namespace AL_UI'
