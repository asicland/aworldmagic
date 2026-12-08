#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorFileSetsItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 09.05.2012
//
// Description:
// The file sets-item in the component editor navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorFileSetsItem.h"
#include "ComponentEditorFileSetItem.h"














#include <UI/Editor/ComponentEditor/fileSet/FileSetsEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: componenteditorfilesetsitem::ComponentEditorFileSetsItem()
    //-----------------------------------------------------------------------------
ComponentEditorFileSetsItem::ComponentEditorFileSetsItem(ComponentEditorTreeModel* model,
        AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<ReferenceCounter> referenceCounter, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
    fileSets_(component->getFileSets()),
    expressionParser_(expressionParser),
    fileValidator_(new AL_KactusAPI::Validator::FileValidator(expressionParser_)),
    fileSetValidator_(new AL_KactusAPI::Validator::FileSetValidator(fileValidator_, expressionParser_)),
    fileSetInterface_(0)
    {
        setReferenceCounter(referenceCounter);
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);

        constructFileSetInterface();

        foreach (QSharedPointer<AL_IPXACTModels::FileSet> fileSet, *fileSets_)
        {
            QSharedPointer<ComponentEditorFileSetItem> fileSetItem(new ComponentEditorFileSetItem(
                fileSet, model, libHandler, component, referenceCounter, parameterFinder, expressionParser_,
                expressionFormatter, fileSetValidator_, fileValidator_, fileSetInterface_, this));

            connect(fileSetItem.data(), SIGNAL(childRemoved(int)),
                    this, SIGNAL(refreshDependencyModel()), Qt::UniqueConnection);

            childItems_.append(fileSetItem);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorfilesetsitem::~ComponentEditorFileSetsItem()
    //-----------------------------------------------------------------------------
    ComponentEditorFileSetsItem::~ComponentEditorFileSetsItem()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorfilesetsitem::getFont()
    //-----------------------------------------------------------------------------
    QFont ComponentEditorFileSetsItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(!fileSets_->isEmpty());
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorfilesetsitem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorFileSetsItem::text() const
    { 
        return tr("File sets");
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorfilesetsitem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorFileSetsItem::editor()
    {
        if (!editor_)
        {
            editor_ = new FileSetsEditor(component_, libHandler_, parameterFinder_, fileSetInterface_);
            editor_->setProtection(locked_);
            connect(editor_, SIGNAL(fileAdded(AL_IPXACTModels::File*)), this, SLOT(onFileAdded(AL_IPXACTModels::File*)), Qt::UniqueConnection);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
            connect(editor_, &ItemEditor::signalContentChanged, this, &ComponentEditorFileSetsItem::slotEditorChanged, Qt::UniqueConnection);
            connect(editor_, SIGNAL(dependenciesChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
            connect(editor_, &ItemEditor::signalChildAdded, this, &ComponentEditorFileSetsItem::slotAddChild, Qt::UniqueConnection);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
            connect(editor_, &ItemEditor::signalChildRemoved, this, &ComponentEditorFileSetsItem::slotRemoveChild, Qt::UniqueConnection);
            connect(this, SIGNAL(refreshDependencyModel()),
                editor_, SLOT(refreshDependencyModel()), Qt::UniqueConnection);

            connectItemEditorToReferenceCounter();
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorfilesetsitem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorFileSetsItem::getTooltip() const
    {
        return tr("Contains the file sets of the component");
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorfilesetsitem::createChild()
    //-----------------------------------------------------------------------------
    void ComponentEditorFileSetsItem::createChild(int index)
    {
        QSharedPointer<ComponentEditorFileSetItem> fileSetItem(new ComponentEditorFileSetItem(
            fileSets_->at(index), model_, libHandler_, component_, referenceCounter_, parameterFinder_,
            expressionParser_, expressionFormatter_, fileSetValidator_, fileValidator_, fileSetInterface_, this));

        connect(fileSetItem.data(), SIGNAL(childRemoved(int)),
            this, SIGNAL(refreshDependencyModel()), Qt::UniqueConnection);

        fileSetItem->setLocked(locked_);
        childItems_.insert(index, fileSetItem);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileSetsItem::onFileAdded()
    //-----------------------------------------------------------------------------
    void ComponentEditorFileSetsItem::onFileAdded(AL_IPXACTModels::File* file)
    {
        foreach (QSharedPointer<ComponentEditorItem> item, childItems_)
        {
            QSharedPointer<ComponentEditorFileSetItem> fileSetItem = item.dynamicCast<ComponentEditorFileSetItem>();
            Q_ASSERT(fileSetItem != 0);

            if (isParentFileSet(file, fileSetItem->getFileSet()))
            {
                fileSetItem->onFileAdded(file);
                break;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorfilesetsitem::isParentFileSet()
    //-----------------------------------------------------------------------------
    bool ComponentEditorFileSetsItem::isParentFileSet(AL_IPXACTModels::File* file, const AL_IPXACTModels::FileSet* fileset) const
    {
        foreach (QSharedPointer<AL_IPXACTModels::File> containedFile, *fileset->getFiles())
        {
            if (file == containedFile.data())
            {
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileSetsItem::constructFileSetInterface()
    //-----------------------------------------------------------------------------
    void ComponentEditorFileSetsItem::constructFileSetInterface()
    {
        AL_KactusAPI::FileInterface* fileInterface = new AL_KactusAPI::FileInterface(fileValidator_, expressionParser_, expressionFormatter_);
        AL_KactusAPI::FileBuilderInterface* fileBuilderInterface = new AL_KactusAPI::FileBuilderInterface(expressionParser_, expressionFormatter_);

        fileSetInterface_ = new AL_KactusAPI::FileSetInterface(
            fileSetValidator_, expressionParser_, expressionFormatter_, fileInterface, fileBuilderInterface);
    }

}; // end of 'namespace AL_UI'
