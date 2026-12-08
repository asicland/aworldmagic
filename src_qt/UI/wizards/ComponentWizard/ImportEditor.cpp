#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ImportEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 10.6.2013
//
// Description:
// Used to parse source files and generating IP-XACT packages of them.
//-----------------------------------------------------------------------------


#include <UI/Widgets/FileSelector/FileSelector.h>
#include <UI/Editor/ComponentEditor/ports/PortsEditor.h>

#include <AL_Theme/Widgets/Dialogs/MetroBusyDialog.h>
#include <AL_Theme/Widgets/MetroComboBox.h>

#include "ImportEditor.h"
#include <UI/Common/AwmFileDialog.h>

namespace AL_UI
{
    namespace
    {
        // Match New Project square browse height. Added: 10.09.2026
        constexpr int kImportBrowseButtonPx = 32;

        // Shrink Edit file / Refresh to 2/3 of their default text width. Added: 10.09.2026
        void ShrinkImportActionButtonWidth(QPushButton* button)
        {
            if (!button)
            {
                return;
            }
            int const defaultWidth = button->sizeHint().width();
            int const shrunkWidth = qMax(1, (defaultWidth * 2) / 3);
            // Override theme min-width so fixed width sticks. Changed: 10.09.2026
            button->setStyleSheet(QStringLiteral(
                "QPushButton {"
                "  min-width: %1px;"
                "  max-width: %1px;"
                "  padding-left: 6px;"
                "  padding-right: 6px;"
                "}")
                .arg(shrunkWidth));
            button->setFixedWidth(shrunkWidth);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ImportEditor::ImportEditor()
    // Changed: 10.09.2026 — MetroCombo watermarks; square "..." browse; text-only
    // Edit/Refresh; ApplyPrjDockTabStyle on ports; stronger source pane border.
    //-----------------------------------------------------------------------------
    ImportEditor::ImportEditor(QSharedPointer<AL_IPXACTModels::Component> component,
                               AL_KactusAPI::LibraryInterface* designInterface,
                               AL_KactusAPI::LibraryInterface* libraryInterface,
                               QSharedPointer<AL_KactusAPI::ComponentParameterFinder> parameterFinder,
                               QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
                               AL_KactusAPI::BusInterfaceInterface* busInterface,
                               QWidget *parent):
    QWidget(parent),
    splitter_(Qt::Vertical, this),
    componentXmlPath_(libraryInterface->getPath(component->getVlnv())),
    component_(component),
    importComponent_(new AL_IPXACTModels::Component(*component_)),
    selectedSourceFile_(),
      selectedSourceAbsolutePath_(),
      portEditor_(0),
    fileSelector_(new FileSelector(component, this)),
    editButton_(new QPushButton(tr("Edit file"), this)),
    refreshButton_(new QPushButton(tr("Refresh"), this)),
    browseButton_(new QPushButton(QStringLiteral("..."), this)),
    componentSelector_(new MetroComboBox(this)),
    sourceDisplayTabs_(new QTabWidget(this)),
    runner_(new AL_KactusAPI::ImportRunner(designInterface, libraryInterface, parameterFinder, sourceDisplayTabs_, this)),
    messageBox_(new QLabel(this)),
    componentViews_(component->getViews()),
    _ParseWatcher(this),
    _ParseBusy(nullptr),
    _ParseInProgress(false)
    {
        // Changed: 10.09.2026 — Floating watermarks replace side labels (New Project style).
        fileSelector_->SetWatermark(tr("Select top-level file to import"));
        fileSelector_->SetFloatingWatermark(true);
        fileSelector_->SetClearButton(false);
        // Changed: 10.09.2026 — Resolve file-set paths to absolute for combo display.
        fileSelector_->SetComponentXmlPath(componentXmlPath_);

        componentSelector_->SetWatermark(tr("Select component to import"));
        componentSelector_->SetFloatingWatermark(true);
        componentSelector_->SetClearButton(false);
        componentSelector_->ComboBox()->setDisabled(true);

        // Changed: 10.09.2026 — Square "..." browse; Edit/Refresh text-only (no icons).
        browseButton_->setProperty(QByteArrayLiteral("awmRole"), QStringLiteral("square"));
        browseButton_->setStyleSheet(QStringLiteral(
            "QPushButton {"
            "  min-width: %1px;"
            "  max-width: %1px;"
            "  min-height: %1px;"
            "  max-height: %1px;"
            "  padding: 0px;"
            "}")
            .arg(kImportBrowseButtonPx));
        browseButton_->setFixedSize(kImportBrowseButtonPx, kImportBrowseButtonPx);
        browseButton_->setToolTip(tr("Browse"));
        // Changed: 10.09.2026 — Edit file / Refresh at 2/3 of default text button width.
        ShrinkImportActionButtonWidth(editButton_);
        ShrinkImportActionButtonWidth(refreshButton_);

        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder));

        QSharedPointer<AL_KactusAPI::Validator::PortValidator> portValidator (new AL_KactusAPI::Validator::PortValidator(expressionParser, componentViews_));

        portEditor_ = new PortsEditor(importComponent_, libraryInterface, parameterFinder, expressionFormatter, portValidator,
            busInterface, &splitter_);

        // CSV import/export is disabled in the wizard.
	    portEditor_->setAllowImportExport(false);
        // Changed: 10.09.2026 — Wire/Transactional tabs match left Prj-Design dock style.
        portEditor_->ApplyPrjDockTabStyle();

        runner_->setExpressionParser(expressionParser);
        runner_->loadPlugins(AL_KactusAPI::PluginManager::getInstance());

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(portEditor_, &ItemEditor::signalContentChanged, this, &ImportEditor::contentChanged, Qt::UniqueConnection);

        connect(fileSelector_, SIGNAL(fileSelected(const QString&, QSharedPointer<AL_IPXACTModels::FileSet>)), this,
            SLOT(slotFileSelectedFromSelector(const QString&, QSharedPointer<AL_IPXACTModels::FileSet>)), Qt::UniqueConnection);

        connect(refreshButton_, SIGNAL(clicked()),this, SLOT(onRefresh()), Qt::UniqueConnection);
        connect(editButton_, SIGNAL(clicked()), this, SLOT(onOpenEditor()), Qt::UniqueConnection);
        connect(browseButton_, SIGNAL(clicked()), this, SLOT(onBrowseFile()), Qt::UniqueConnection);

        connect(runner_, SIGNAL(noticeMessage(QString const&)), 
            messageBox_, SLOT(setText(QString const&)), Qt::UniqueConnection);

        connect(componentSelector_->ComboBox(), SIGNAL(currentIndexChanged(int)),
            this, SLOT(onChangeSelectedComponent(int)), Qt::UniqueConnection);
        // Changed: 10.09.2026 — Keep tooltip / min-width in sync with the selected name.
        connect(componentSelector_->ComboBox(), &QComboBox::currentTextChanged,
            this, [this](QString const&) { UpdateComponentSelectorChrome(); });

        connect(portEditor_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
        connect(portEditor_, SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);

        connect(&_ParseWatcher, &QFutureWatcher<RtlImportParseResult>::finished,
            this, &ImportEditor::slotRtlImportParseFinished);

        setupLayout();
    }

    //-----------------------------------------------------------------------------
    // Function: ImportEditor::~ImportEditor()
    // Changed: 10.09.2026 — Wait for an in-flight Verilog parse worker before destroying.
    //-----------------------------------------------------------------------------
    ImportEditor::~ImportEditor()
    {
        if (_ParseWatcher.isRunning())
        {
            _ParseWatcher.waitForFinished();
        }
        if (_ParseBusy)
        {
            _ParseBusy->Close();
            _ParseBusy = nullptr;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ImportEditor::initializeFileSelection()
    //-----------------------------------------------------------------------------
    void ImportEditor::initializeFileSelection()
    {
        QStringList possibleFileTypes = runner_->importFileTypes();

        fileSelector_->clearFilters();

        QStringList possibleSuffixes = fileExtensionsForTypes(possibleFileTypes);
        foreach(QString possibleFileSuffix, possibleSuffixes)
        {
            fileSelector_->addFilter(possibleFileSuffix);
        }

        onRefresh();
    }

    //-----------------------------------------------------------------------------
    // Function: ImportEditor::checkEditorValidity()
    //-----------------------------------------------------------------------------
    bool ImportEditor::checkEditorValidity() const
    {
        return portEditor_->isValid();
    }

    //-----------------------------------------------------------------------------
    // Function: ImportEditor::onFileSelected()
    // Changed: 10.09.2026 — Prefer absolute path for display/state when provided.
    //-----------------------------------------------------------------------------
    void ImportEditor::onFileSelected(QString const& filePath, QString const& absolutePath, QSharedPointer<AL_IPXACTModels::FileSet> fileSet)
    {
        // Prefer absolute for selectedSourceFile_ so the combo and runner see the same path.
        selectedSourceFile_ = absolutePath.isEmpty() ? filePath : absolutePath;
	    selectedFileSet_ = fileSet;

        selectedSourceAbsolutePath_ = absolutePath.isEmpty()
            ? General::getAbsolutePath(componentXmlPath_, filePath)
            : absolutePath;

        onRefresh();
    }

    //-----
    // Function: ImportEditor::slotFileSelectedFromSelector()
    // Date: 10.09.2026
    // FileSelector emits path + file set; resolve absolute for ImportEditor state.
    //-----
    void ImportEditor::slotFileSelectedFromSelector(QString const& filePath,
        QSharedPointer<AL_IPXACTModels::FileSet> fileSet)
    {
        if (filePath.isEmpty())
        {
            onFileSelected(QString(), QString(), fileSet);
            return;
        }

        QString const absolutePath = QFileInfo(filePath).isAbsolute()
            ? filePath
            : General::getAbsolutePath(componentXmlPath_, filePath);
        onFileSelected(filePath, absolutePath, fileSet);
    }

    //-----------------------------------------------------------------------------
    // Function: ImportEditor::onOpenEditor()
    //-----------------------------------------------------------------------------
    void ImportEditor::onOpenEditor() 
    {
        if (!selectedSourceFile_.isEmpty())
        {
            QDesktopServices::openUrl(QUrl::fromLocalFile(selectedFileAbsolutePath()));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ImportEditor::onBrowseFile()
    // Changed: 10.09.2026 — Show absolute path in the file combo (not relative to XML).
    //-----------------------------------------------------------------------------
    void ImportEditor::onBrowseFile()
    {
        QString path = selectedSourceAbsolutePath_;
        if (path.isEmpty())
        {
            path = selectedSourceFile_;
        }
        if (path.isEmpty())
        {
            path = QFileInfo(componentXmlPath_).absolutePath();
        }
        else if (QFileInfo(path).isFile())
        {
            path = QFileInfo(path).absolutePath();
        }

        QFileDialog browseDialog(this, tr("Select file to import"), path, getFileBrowsingFilters());
        // Changed: 13.09.2026 — Windows native file dialog; Linux Qt dialog with nav icons.
        AL_UI::AwmFileDialog::ApplyPlatformPolicy(browseDialog);
        if (browseDialog.exec() == QDialog::Accepted)
        {
            QStringList selectedFiles = browseDialog.selectedFiles();
            if (!selectedFiles.isEmpty())
            {
                QString absolutePath = QFileInfo(selectedFiles.first()).absoluteFilePath();

                if (!fileExistsInFileSelector(absolutePath))
                {
                    fileSelector_->addItem(absolutePath);
                }

                fileSelector_->selectFile(absolutePath);
                onFileSelected(absolutePath, absolutePath, QSharedPointer<AL_IPXACTModels::FileSet>());
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ImportEditor::getFileBrowsingFilters()
    //-----------------------------------------------------------------------------
    QString ImportEditor::getFileBrowsingFilters() const
    {
        QStringList possibleFileTypes = runner_->importFileTypes();
        QStringList possibleSuffixes = fileExtensionsForTypes(possibleFileTypes);

        QStringList filters;
        for (auto suffix : possibleSuffixes)
        {
            if (!suffix.isEmpty())
            {
                filters.append(suffix.prepend(QLatin1String("*.")));
            }
        }

        return filters.join(' ');
    }

    //-----------------------------------------------------------------------------
    // Function: ImportEditor::fileExistsInFileSelector()
    //-----------------------------------------------------------------------------
    bool ImportEditor::fileExistsInFileSelector(QString const& filePath) const
    {
        for (int i = 0; i < fileSelector_->count(); ++i)
        {
            if (fileSelector_->itemText(i).compare(filePath) == 0)
            {
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ImportEditor::onRefresh()
    // Changed: 10.09.2026 — Parse on a worker with MetroBusyDialog.
    //-----------------------------------------------------------------------------
    void ImportEditor::onRefresh() 
    {
        changeAvailableComponents();
    }


    //-----------------------------------------------------------------------------
    // Function: ImportEditor::changeAvailableComponents()
    // Changed: 10.09.2026 — constructComponentDataFromFile + run on QtConcurrent.
    //-----------------------------------------------------------------------------
    void ImportEditor::changeAvailableComponents()
    {
        StartRtlImportParse(true);
    }

    //-----------------------------------------------------------------------------
    // Function: ImportEditor::onChangeSelectedComponent()
    // Changed: 10.09.2026 — Combo change re-imports on a worker (list already built).
    //-----------------------------------------------------------------------------
    void ImportEditor::onChangeSelectedComponent(int index)
    {
        Q_UNUSED(index)
        if (_ParseInProgress)
        {
            return;
        }
        StartRtlImportParse(false);
    }

    //-----
    // Function: ImportEditor::StartRtlImportParse()
    // Date: 10.09.2026
    // Show MetroBusyDialog and run ImportRunner construct/run off the GUI thread
    // so the hatch bar keeps moving.
    //-----
    void ImportEditor::StartRtlImportParse(bool rebuildComponentList)
    {
        if (_ParseInProgress)
        {
            return;
        }

        if (selectedSourceFile_.isEmpty())
        {
            QComboBox* componentCombo = componentSelector_->ComboBox();
            QSignalBlocker blocker(componentCombo);
            componentCombo->clear();
            componentCombo->setDisabled(true);
            ApplyImportedComponent(runner_->run(QString(), selectedSourceFile_, componentXmlPath_, component_, false));
            runner_->FillSourceDisplay(selectedSourceFile_, componentXmlPath_, QString());
            return;
        }

        _ParseInProgress = true;
        SetParseUiEnabled(false);

        MetroDialogSettings busySettings;
        busySettings.ColorScheme = EMetroDialogColorScheme::Theme;
        busySettings.AnimateShow = false;
        busySettings.AnimateHide = false;
        busySettings.ContentSideMarginPx = 10;

        _ParseBusy = MetroBusyDialog::ShowBusy(
            window(),
            QStringLiteral("Import from RTL"),
            QStringLiteral("Parsing Verilog..."),
            busySettings);

        AL_KactusAPI::ImportRunner* runner = runner_;
        QString const filePath = selectedSourceFile_;
        QString const xmlPath = componentXmlPath_;
        QSharedPointer<AL_IPXACTModels::Component> targetComponent = component_;
        QString const currentName = componentSelector_->ComboBox()->currentText();

        QFuture<RtlImportParseResult> future = QtConcurrent::run(
            [runner, filePath, xmlPath, targetComponent, currentName, rebuildComponentList]() {
                RtlImportParseResult result;
                result.RebuildComponentList = rebuildComponentList;
                QString selectedName = currentName;
                if (rebuildComponentList)
                {
                    result.ComponentNames = runner->constructComponentDataFromFile(
                        filePath, xmlPath, targetComponent);
                    if (!result.ComponentNames.contains(selectedName) && !result.ComponentNames.isEmpty())
                    {
                        selectedName = result.ComponentNames.first();
                    }
                }
                result.SelectedComponentName = selectedName;
                result.ImportComponent = runner->run(
                    selectedName, filePath, xmlPath, targetComponent, false);
                return result;
            });
        _ParseWatcher.setFuture(future);
    }

    //-----
    // Function: ImportEditor::slotRtlImportParseFinished()
    // Date: 10.09.2026
    // Close Busy, fill the module combo, apply ports, then fill source tabs on the GUI.
    //-----
    void ImportEditor::slotRtlImportParseFinished()
    {
        RtlImportParseResult const result = _ParseWatcher.result();

        if (_ParseBusy)
        {
            _ParseBusy->Close();
            _ParseBusy = nullptr;
        }
        _ParseInProgress = false;
        SetParseUiEnabled(true);

        if (result.RebuildComponentList)
        {
            QComboBox* componentCombo = componentSelector_->ComboBox();
            QSignalBlocker blocker(componentCombo);
            componentCombo->clear();
            if (result.ComponentNames.isEmpty())
            {
                componentCombo->setDisabled(true);
            }
            else
            {
                componentCombo->setDisabled(false);
                componentCombo->addItems(result.ComponentNames);
                int const comboIndex = componentCombo->findText(result.SelectedComponentName);
                componentCombo->setCurrentIndex(comboIndex >= 0 ? comboIndex : 0);
            }
            // Changed: 10.09.2026 — Fit min-width to longest name; tooltip shows full text.
            UpdateComponentSelectorChrome();
        }

        ApplyImportedComponent(result.ImportComponent);
        runner_->FillSourceDisplay(selectedSourceFile_, componentXmlPath_, result.SelectedComponentName);
    }

    //-----
    // Function: ImportEditor::ApplyImportedComponent()
    // Date: 10.09.2026
    // Same PortsEditor / file-set / emit path as the former onChangeSelectedComponent body.
    //-----
    void ImportEditor::ApplyImportedComponent(QSharedPointer<AL_IPXACTModels::Component> importedComponent)
    {
        importComponent_ = importedComponent;
        portEditor_->setComponent(importComponent_);

        if (importComponent_)
        {
            componentViews_ = importComponent_->getViews();
        }

        if (selectedFileSet_ && importComponent_)
        {
            foreach(QSharedPointer<AL_IPXACTModels::ComponentInstantiation> componentInstantiation,
                *importComponent_->getComponentInstantiations())
            {
                if (!componentInstantiation->getFileSetReferences()->contains(selectedFileSet_->name()))
                {
                    componentInstantiation->getFileSetReferences()->append(selectedFileSet_->name());
                }
            }
        }

        emit componentChanged(importComponent_);
        emit contentChanged();
    }

    //-----
    // Function: ImportEditor::SetParseUiEnabled()
    // Date: 10.09.2026
    // Block source selection while the worker holds ImportRunner.
    //-----
    void ImportEditor::SetParseUiEnabled(bool enabled)
    {
        fileSelector_->setEnabled(enabled);
        editButton_->setEnabled(enabled);
        refreshButton_->setEnabled(enabled);
        browseButton_->setEnabled(enabled);
        QComboBox* componentCombo = componentSelector_->ComboBox();
        if (enabled)
        {
            componentCombo->setDisabled(componentCombo->count() == 0);
        }
        else
        {
            componentCombo->setDisabled(true);
        }
        if (portEditor_)
        {
            portEditor_->setEnabled(enabled);
        }

        if (QDialog* dialog = qobject_cast<QDialog*>(window()))
        {
            if (QDialogButtonBox* box = dialog->findChild<QDialogButtonBox*>())
            {
                box->setEnabled(enabled);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ImportEditor::fileSuffixesForTypes()
    //-----------------------------------------------------------------------------
    QStringList ImportEditor::fileExtensionsForTypes(QStringList possibleFileTypes) const
    {
        QStringList fileSuffixes;

        QSettings settings;
        settings.beginGroup("FileTypes");

        foreach (QString const& fileType, possibleFileTypes)
        {
            settings.beginGroup(fileType);

            QStringList fileTypeExtensions = settings.value("Extensions").toString().split(';');
            foreach (QString const& extension, fileTypeExtensions)
            {
                if (!fileSuffixes.contains(extension))
                {
                    fileSuffixes.append(extension);
                }
            }
            settings.endGroup();
        }

        settings.endGroup();

        return fileSuffixes;
    }

    //-----------------------------------------------------------------------------
    // Function: ImportEditor::selectedFileAbsolutePath()
    //-----------------------------------------------------------------------------
    QString ImportEditor::selectedFileAbsolutePath() const
    {
        return General::getAbsolutePath(componentXmlPath_, selectedSourceFile_);
    }

    //-----------------------------------------------------------------------------
    // Function: ImportEditor::setupLayout()
    // Changed: 10.09.2026 — One row: component (1/4) | file (3/4) | ... | Edit | Refresh.
    // Changed: 10.09.2026 — Source file tabs use Prj-Design top-radius chrome; selectors
    // stay above splitter so editor can shrink to ~half and Ports grow (~30:70).
    // Changed: 10.09.2026 — Drop side labels (watermarks on MetroCombo); square browse;
    // stronger source pane border; browse aligned to Metro field bottom.
    //-----------------------------------------------------------------------------
    void ImportEditor::setupLayout()
    {
        // Changed: 10.09.2026 — Halved vs prior 300 so Ports can claim the freed space.
        sourceDisplayTabs_->setMinimumHeight(150);
        // Changed: 10.09.2026 — Top-radius tabs (same as Prj-Design / Wire ports); clear pane border.
        sourceDisplayTabs_->setDocumentMode(false);
        sourceDisplayTabs_->setStyleSheet(QStringLiteral(
            "QTabWidget::pane {"
            "  border: 1px solid #666666;"
            "  background: white;"
            "  top: -1px;"
            "}"
            "QTabBar::tab {"
            "  background: #f0f0f0;"
            "  color: #333333;"
            "  border: 1px solid #c0c0c0;"
            "  border-bottom: 1px solid #c0c0c0;"
            "  padding: 6px 12px;"
            "  margin-left: 1px;"
            "  margin-right: 1px;"
            "  margin-top: 3px;"
            "  margin-bottom: 0px;"
            "  border-top-left-radius: 8px;"
            "  border-top-right-radius: 8px;"
            "  border-bottom-left-radius: 2px;"
            "  border-bottom-right-radius: 2px;"
            "  min-width: 60px;"
            "  font-weight: 500;"
            "}"
            "QTabBar::tab:selected {"
            "  background: white;"
            "  color: #000000;"
            "  border-left: 1px solid #222222;"
            "  border-right: 1px solid #222222;"
            "  border-top: 1px solid #222222;"
            "  font-weight: 600;"
            "}"
            "QTabBar::tab:hover:!selected {"
            "  background: #e8e8e8;"
            "  color: #0066cc;"
            "}"
            "QTabBar::tab:first {"
            "  margin-left: 10;"
            "}"
            "QTabBar::tab:last {"
            "  margin-right: 0;"
            "}"));

        // Changed: 10.09.2026 — Component stretch 2, file 3 (~40%/60%); min-width from names.
        componentSelector_->setMinimumWidth(0);
        fileSelector_->setMinimumWidth(0);

        QHBoxLayout* upperLayout = new QHBoxLayout();
        upperLayout->setContentsMargins(0, 0, 0, 0);
        upperLayout->setSpacing(8);
        upperLayout->addWidget(componentSelector_, 2, Qt::AlignBottom);
        upperLayout->addWidget(fileSelector_, 3, Qt::AlignBottom);
        upperLayout->addWidget(browseButton_, 0, Qt::AlignBottom);
        upperLayout->addWidget(editButton_, 0, Qt::AlignBottom);
        upperLayout->addWidget(refreshButton_, 0, Qt::AlignBottom);

        // Changed: 10.09.2026 — Splitter is editor vs Ports only (selectors fixed above).
        splitter_.addWidget(sourceDisplayTabs_);
        splitter_.addWidget(portEditor_);
        splitter_.setStretchFactor(0, 30);
        splitter_.setStretchFactor(1, 70);

	    QVBoxLayout* topLayout = new QVBoxLayout(this);
        topLayout->setContentsMargins(0, 0, 0, 0);
        topLayout->setSpacing(0);
        topLayout->addLayout(upperLayout);
        // Changed: 10.09.2026 — Push source TabControl + Ports table 20px below the selectors.
        topLayout->addSpacing(20);
        topLayout->addWidget(&splitter_, 1);
        topLayout->addWidget(messageBox_);
    }

    //-----
    // Function: ImportEditor::UpdateComponentSelectorChrome()
    // Date: 10.09.2026
    // Min-width from the longest module name (plus arrow/chrome); tooltip = full text.
    //-----
    void ImportEditor::UpdateComponentSelectorChrome()
    {
        QComboBox* componentCombo = componentSelector_->ComboBox();
        if (!componentCombo)
        {
            return;
        }

        QString const currentText = componentCombo->currentText();
        componentSelector_->setToolTip(currentText);
        componentCombo->setToolTip(currentText);

        QFontMetrics const metrics(componentCombo->font());
        int longestTextPx = 0;
        for (int i = 0; i < componentCombo->count(); ++i)
        {
            longestTextPx = qMax(longestTextPx, metrics.horizontalAdvance(componentCombo->itemText(i)));
        }
        if (longestTextPx == 0 && !currentText.isEmpty())
        {
            longestTextPx = metrics.horizontalAdvance(currentText);
        }

        // left pad 6 + drop-down 20 + borders/margins. Added: 10.09.2026
        constexpr int kComponentChromePx = 6 + 20 + 16;
        int const minWidth = qMax(140, longestTextPx + kComponentChromePx);
        componentSelector_->setMinimumWidth(minWidth);
    }

}; // end of 'namespace AL_UI'