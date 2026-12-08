//-----------------------------------------------------------------------------
// File: ComponentEditorFileItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 16.05.2012
//
// Description:
// The item for a single file in component editor's navigation tree.
//-----------------------------------------------------------------------------
#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/Props/RepoMacroPathResolve.h>
#include <AL_Comm/Utils/OpenContainingFolder.h>

#include <UI/Common/AwmFileDialog.h>
#include <UI/Editor/ComponentEditor/fileSet/file/FileEditor.h>

#include "ComponentEditorFileItem.h"


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::ComponentEditorFileItem()
    //-----------------------------------------------------------------------------
    ComponentEditorFileItem::ComponentEditorFileItem(QSharedPointer<AL_IPXACTModels::File> file,
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::File>>> availableFiles, AL_KactusAPI::FileInterface* fileInterface,
    ComponentEditorTreeModel* model, AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
    QSharedPointer<AL_KactusAPI::Validator::FileValidator> validator, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, QSharedPointer<ReferenceCounter> referenceCounter,
    ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
    file_(file),
    availableFiles_(availableFiles),
    fileInterface_(fileInterface),
    validator_(validator),
    editAction_(new QAction(tr("Edit"), this)),
    editWithAction_(new QAction(tr("Edit/Run with..."), this)),
    runAction_(new QAction(tr("Run"), this)),
    openContainingFolderAction_(new QAction(tr("Open Containing Folder"), this) ),
    expressionParser_(expressionParser)
    {
        setParameterFinder(parameterFinder);
        setReferenceCounter(referenceCounter);

        connect(editAction_, SIGNAL(triggered(bool)), this, SLOT(openItem()), Qt::UniqueConnection);
        connect(editWithAction_, SIGNAL(triggered(bool)), this, SLOT(openWith()), Qt::UniqueConnection);
        connect(runAction_, SIGNAL(triggered(bool)), this, SLOT(run()), Qt::UniqueConnection);
        connect(openContainingFolderAction_, SIGNAL(triggered(bool)),
            this, SLOT(onOpenContainingFolder()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::~ComponentEditorFileItem()
    //-----------------------------------------------------------------------------
    ComponentEditorFileItem::~ComponentEditorFileItem()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorFileItem::text() const
    {
        return file_->getFileName();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorFileItem::isValid() const
    {
        if (!validator_->validate(file_))
        {
            return false;
        }

        QString filePath = file_->name();

        return isValidPath(filePath) || isValidURI(filePath);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorFileItem::editor()
    {
        if (!editor_)
        {
            editor_ = new FileEditor(libHandler_, component_, file_->name().toStdString(), parameterFinder_,
                expressionParser_, fileInterface_, availableFiles_);
            editor_->setProtection(locked_);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalContentChanged, this, &ComponentEditorFileItem::slotEditorChanged, Qt::UniqueConnection);
            connect(editor_, SIGNAL(editFile()), this, SLOT(openItem()), Qt::UniqueConnection);
            connect(editor_, SIGNAL(runFile()), this, SLOT(run()), Qt::UniqueConnection);
            connect(editor_, SIGNAL(openContainingFolder()), this, SLOT(onOpenContainingFolder()), Qt::UniqueConnection);

            connect(this, SIGNAL(fileRenamed(std::string const&, std::string const&)),
                editor_, SLOT(fileRenamed(std::string const&, std::string const&)), Qt::UniqueConnection);

            connectItemEditorToReferenceCounter();
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorFileItem::getTooltip() const
    {
        return tr("Specifies a single file associated with the file set");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::canBeOpened()
    //-----------------------------------------------------------------------------
    bool ComponentEditorFileItem::canBeOpened() const
    {
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::openItem()
    //-----------------------------------------------------------------------------
    void ComponentEditorFileItem::openItem()
    {
        if (useKactusCSourceEditor())
        {
#ifdef __AL_AWM_MODIFY__
            QString path = fileAbsolutePath();
            emit AwmSignal::GetInst()->signalOpenTextEditor(path, 0, 0);
#else
            emit openCSource(fileAbsolutePath(), component_);
#endif

        }
        else
        {
            QDesktopServices::openUrl(QUrl::fromLocalFile(fileAbsolutePath()));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::openWith()
    // Changed: 13.09.2026 — Linux Qt file dialog via PlatformOptions; Windows native.
    //-----------------------------------------------------------------------------
    void ComponentEditorFileItem::openWith()
    {
        QString applicationPath = QFileDialog::getOpenFileName(
            0, tr("Select Application"), QString(), QString(), nullptr,
            AL_UI::AwmFileDialog::PlatformOptions());

        if (QFileInfo(applicationPath).isExecutable())
        {
            runInApplication(applicationPath);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::run()
    //-----------------------------------------------------------------------------
    void ComponentEditorFileItem::run()
    {
        if (runExecutableSet())
        {
            runInApplication(executablePath()); 
        }
        else
        {
    //        emit errorMessage(tr("No executable set for file type(s)."));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::actions()
    //-----------------------------------------------------------------------------
    QList<QAction*> ComponentEditorFileItem::actions() const
    {
        QList<QAction*> actionList;
        actionList.append(editAction_);
        actionList.append(editWithAction_);
        actionList.append(runAction_);
        actionList.append(openContainingFolderAction_);

        runAction_->setEnabled(runExecutableSet());

        return actionList;
    }

    //-----------------------------------------------------------------------------
    // Changed: 14.10.2026 — Renamed from onEditorChanged to match the slot prefix rule.
    // Function: ComponentEditorFileItem::slotEditorChanged()
    //-----------------------------------------------------------------------------
    void ComponentEditorFileItem::slotEditorChanged()
    {
        // on file also the grand parent must be updated
        if (parent() && parent()->parent())
        {
            emit contentChanged(parent()->parent());
        }

        // call the base class to update this and parent
        ComponentEditorItem::slotEditorChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::absolutePath()
    //-----------------------------------------------------------------------------
    QString ComponentEditorFileItem::fileAbsolutePath() const
    {
        const QString relPath = file_->name().trimmed();
        if (relPath.isEmpty())
        {
            return QString();
        }

        const QString xmlPath = libHandler_->getPath(component_->getVlnv());
        // Changed: 08.12.2026 — Global Library REPO_* uses the component XML directory.
        QString repoMacroPath;
        if (libHandler_->AL_WorkType() == EWorkType::Design_GlobalLibaray)
        {
            repoMacroPath = AL_Comm::Props::ResolveGlobalLibraryRepoMacroFilePath(xmlPath, relPath);
        }
        else
        {
            repoMacroPath = AL_Comm::Props::ResolveRepoMacroFilePath(relPath);
        }
        if (!repoMacroPath.isEmpty())
        {
            return repoMacroPath;
        }

        return General::getAbsolutePath(xmlPath, relPath);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::runInApplication()
    //-----------------------------------------------------------------------------
    void ComponentEditorFileItem::runInApplication(QString const& applicationPath)
    {
        QApplication::setOverrideCursor(Qt::WaitCursor);

        QStringList arguments(fileAbsolutePath());
        QProcess::startDetached(applicationPath, arguments);

        QApplication::restoreOverrideCursor();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::useKactusCSourceEditor()
    // Changed: 08.12.2026 — Also open systemVerilogSource and *.sv in the AWM
    // text editor when FileTypes/.../EditInKactus is missing from user QSettings.
    // Changed: 13.09.2026 — Always open SDC / *.sdc in the AWM text editor even
    // when FileTypes/SDC/EditInKactus is missing from user QSettings.
    //-----------------------------------------------------------------------------
    bool ComponentEditorFileItem::useKactusCSourceEditor() const
    {
        QSettings settings;

        foreach(QString fileType, *file_->getFileTypes())
        {
            QString key = "FileTypes/" + fileType + "/EditInKactus";

            if (settings.value(key).toBool())
            {
                return true;
            }
#ifdef __AL_AWM_MODIFY__
            if (fileType.compare(QStringLiteral("SDC"), Qt::CaseInsensitive) == 0)
            {
                return true;
            }
            // Changed: 08.12.2026 — systemVerilogSource and its IP-XACT revisions
            // open in the built-in editor without an EditInKactus setting.
            if (fileType.compare(QStringLiteral("systemVerilogSource"), Qt::CaseInsensitive) == 0
                || fileType.compare(QStringLiteral("systemVerilogSource-3.0"), Qt::CaseInsensitive) == 0
                || fileType.compare(QStringLiteral("systemVerilogSource-3.1"), Qt::CaseInsensitive) == 0
                || fileType.compare(QStringLiteral("systemVerilogSource-3.1a"), Qt::CaseInsensitive) == 0)
            {
                return true;
            }
#endif
        }

#ifdef __AL_AWM_MODIFY__
        if (file_->name().endsWith(QStringLiteral(".sdc"), Qt::CaseInsensitive))
        {
            return true;
        }
        // Changed: 08.12.2026 — A .sv name opens in the built-in editor even when
        // the file set has no systemVerilogSource type.
        if (file_->name().endsWith(QStringLiteral(".sv"), Qt::CaseInsensitive))
        {
            return true;
        }
#endif

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::runExecutableSet()
    //-----------------------------------------------------------------------------
    bool ComponentEditorFileItem::runExecutableSet() const
    {
        return !executablePath().isEmpty();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::executablePath()
    //-----------------------------------------------------------------------------
    QString ComponentEditorFileItem::executablePath() const
    {
        QSettings settings;

        foreach(QString fileType, *file_->getFileTypes())
        {
            QString key = "FileTypes/" + fileType + "/Executable";
            QString executableName = settings.value(key).toString();

            executableName = resolveEnvironmentVariables(executableName);

            if (QFileInfo(executableName).isExecutable())
            {
                return executableName;
            }
        }

        return QString();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::resolveEnvironmentVariables()
    //-----------------------------------------------------------------------------
    QString ComponentEditorFileItem::resolveEnvironmentVariables(QString const& text) const
    {    
        QSettings settings; 
        QString parsed = text;

        QRegularExpression environmental("(\\$\\(?\\w+\\)?)");
        QRegularExpressionMatchIterator iter = environmental.globalMatch(text);
       
        while (iter.hasNext())
        {
            QRegularExpressionMatch match = iter.next();

            const QString variable = match.captured();

            QString variableName = variable;
            variableName.remove("$");
            
            // Remove enclosing parenthesis.
            if (variableName.startsWith("("))
            {
                variableName = variableName.mid(1);
                variableName.chop(1);
            }

            QString key = "K2Variables/" + variableName + "/value";
            QString variableValue = settings.value(key).toString();

            parsed.replace(variable, variableValue);
        }

        return parsed;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::onOpenContainingFolder()
    // Changed: 05.10.2026 — Open the file parent folder via OpenContainingFolder.
    //-----------------------------------------------------------------------------
    void ComponentEditorFileItem::onOpenContainingFolder()
    {
        AL_Comm::Utils::OpenContainingFolder(fileAbsolutePath());
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::isValidPath()
    //-----------------------------------------------------------------------------
    bool ComponentEditorFileItem::isValidPath(QString const& filePath) const
    {
        // Changed: 08.12.2026 — Global Library REPO_* uses the component XML directory.
        QString absolutePath;
        const QString xmlPath = libHandler_->getPath(component_->getVlnv());
        if (libHandler_->AL_WorkType() == EWorkType::Design_GlobalLibaray)
        {
            absolutePath = AL_Comm::Props::ResolveGlobalLibraryRepoMacroFilePath(xmlPath, filePath);
        }
        else
        {
            absolutePath = AL_Comm::Props::ResolveRepoMacroFilePath(filePath);
        }
        if (absolutePath.isEmpty())
        {
            QFileInfo originalInfo(filePath);
            if (originalInfo.isRelative())
            {
                absolutePath = General::getAbsolutePath(xmlPath, filePath);
            }
            else
            {
                absolutePath = filePath;
            }
        }

        return QFileInfo(absolutePath).exists();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorFileItem::isValidURI()
    //-----------------------------------------------------------------------------
    bool ComponentEditorFileItem::isValidURI(QString const& fileURI) const
    {                     
        return AL_KactusAPI::Utils::URL_VALIDITY_REG_EXP.match(fileURI).hasMatch();
    }

}; // end of 'namespace AL_UI'
