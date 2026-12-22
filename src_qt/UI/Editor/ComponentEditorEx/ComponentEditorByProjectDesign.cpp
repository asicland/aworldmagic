#include <UI/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorByProjectDesign.cpp
//-----------------------------------------------------------------------------
// Project: AWM
// Author: P.H.G
// Date: 17.07.2024
//
// Description:
// The editor to edit/packet IP-Xact components.
//-----------------------------------------------------------------------------
#include <AL_Comm/AwmSignal.h>
#include <KactusAPI/PortMapInterface.h>

#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorRootItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorGeneralItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorFileSetsItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/InstantiationsItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorParametersItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorMemMapsItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorAddrSpacesItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorViewsItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorPortsItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorBusInterfacesItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorBusInterfaceItem.h>
#include <UI/Editor/ComponentEditor/busInterfaces/BusInterfaceEditor.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorTreeModel.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorTreeSortProxyModel.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorTreeDelegate.h>
#include <UI/Editor/ComponentEditor/parameterReferenceTree/ComponentParameterReferenceTree.h>
#include <UI/Editor/ComponentEditor/parameterReferenceTree/ParameterReferenceTreeWindow.h>
#include <UI/Editor/ComponentEditor/general/GeneralEditor.h>
#include <UI/Editor/ComponentEditor/ItemEditor.h>
#include <UI/Editor/ComponentEditor/ItemVisualizer.h>
#include <UI/Dialogs/newObjectDialog/NewObjectDialog.h>
#include <UI/Dialogs/comboSelector/ComboSelector.h>

#include "ComponentEditorByProjectDesign.h"

namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::ComponentEditorByProjectDesign()
    //-----------------------------------------------------------------------------
    ComponentEditorByProjectDesign::ComponentEditorByProjectDesign(AL_KactusAPI::LibraryInterface* designInterface,
                                                       AL_KactusAPI::LibraryInterface* libInterface,
                                                       QSharedPointer<AL_IPXACTModels::Component> component,
                                                       QWidget *parent):
        TabDocument(parent, DOC_PROTECTION_SUPPORT),
        designInterface_(designInterface),
        libHandler_(libInterface),
        component_(component),
        navigationSplitter_(Qt::Horizontal, this),
        editorVisualizerSplitter_(Qt::Horizontal, &navigationSplitter_),
        navigationModel_(this),
        navigationView_(designInterface_, component->getVlnv(), &navigationSplitter_),
        proxy_(this),
        editorSlot_(&editorVisualizerSplitter_),
        visualizerSlot_(&editorVisualizerSplitter_),
        parameterFinder_(new AL_KactusAPI::ParameterCache(component_)),
        fullParameterFinder_(),
        referenceCounter_(0),
        expressionFormatter_(new AL_KactusAPI::ExpressionFormatter(parameterFinder_)),
        expressionParser_(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder_)),
        validator_(expressionParser_, designInterface_),
        parameterReferenceTree_(0),
        parameterReferenceWindow_()
    {
        fullParameterFinder_ = QSharedPointer<AL_KactusAPI::ComponentAndInstantiationsParameterFinder>(
            new AL_KactusAPI::ComponentAndInstantiationsParameterFinder(component));

        referenceCounter_ = QSharedPointer<ComponentParameterReferenceCounter>(
            new ComponentParameterReferenceCounter(fullParameterFinder_, component_));

        QSharedPointer<AL_KactusAPI::ExpressionFormatter> fullFormatter(new AL_KactusAPI::ExpressionFormatter(fullParameterFinder_));
        parameterReferenceTree_ =
            new ComponentParameterReferenceTree(component_, fullFormatter, referenceCounter_);
        parameterReferenceWindow_ = new ParameterReferenceTreeWindow(parameterReferenceTree_, this);

        supportedWindows_ |= TabDocument::VENDOREXTENSIONWINDOW;

        // these can be used when debugging to identify the objects
	    setObjectName(tr("ComponentEditor"));
	    navigationSplitter_.setObjectName(tr("NavigationSplitter"));
	    editorVisualizerSplitter_.setObjectName(tr("EditorVisualizerSplitter"));
	    editorSlot_.setObjectName(tr("EditorSlot"));
	    visualizerSlot_.setObjectName(tr("VisualizerSlot"));

	    Q_ASSERT(component_);
        Q_ASSERT(designInterface_);
	    Q_ASSERT(libHandler_);

        // Changed: 05.10.2026 — Components opened from the Project Design tree use PROJECT_DESIGN_COMPONENT.
        // Changed: 05.10.2026 — Project Design components use the Project Library window kind.
        whatWindowIsThis_ = PROJECT_DESIGN_COMPONENT;

	    // set the name and type for the tab
        setDocumentName( QString("[%3] %1 (%2) ").arg(component_->getVlnv().getName()).arg(
            component_->getVlnv().getVersion()).arg(designInterface_->getType()) );

        if (component_->getImplementation() == AL_IPXACTModels::KactusAttribute::HW)
        {
	        setDocumentType(tr("HW Component"));
        }
        else if (component_->getImplementation() == AL_IPXACTModels::KactusAttribute::SW)
        {
            setDocumentType(tr("SW Component"));
        }
        else if (component_->getImplementation() == AL_IPXACTModels::KactusAttribute::Implementation::SYSTEM)
        {
            setDocumentType(tr("Unmapped System"));
        }

        addRelatedVLNV(component_->getVlnv());

        setupLayout();

	    // set the component to be displayed in the navigation model
        navigationModel_.setRootItem(createNavigationRootForComponent(component_));

	    QSettings settings;
	    setRowVisibility(settings);
	
        // Set source model for the proxy.
        proxy_.setSourceModel(&navigationModel_);

        navigationView_.setItemDelegate(new ComponentEditorTreeDelegate(this));

	    // connect the view with the model (proxy) and sort.
	    navigationView_.setModel(&proxy_);
        navigationView_.sortByColumn(0, Qt::AscendingOrder);

	    // when starting the component editor open the general editor.
	    onItemActivated(proxy_.index(0, 0, QModelIndex()));

	    // navigation model may request an item to be expanded
	    connect(&navigationModel_, SIGNAL(expandItem(const QModelIndex&)),
		    this, SLOT(onExpand(const QModelIndex&)), Qt::UniqueConnection);

	    connect(&navigationView_, SIGNAL(activated(const QModelIndex&)),
		    this, SLOT(onItemActivated(const QModelIndex&)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Forward model changes to TabDocument::signalContentChanged.
        // dataChanged is Qt's signal. contentChanged stays on ComponentEditorTreeModel.
	    connect(&navigationModel_, &ComponentEditorTreeModel::dataChanged,
		        this, &ComponentEditorByProjectDesign::signalContentChanged, Qt::UniqueConnection);
        connect(&navigationModel_, &ComponentEditorTreeModel::contentChanged,
            this, &ComponentEditorByProjectDesign::signalContentChanged, Qt::UniqueConnection);
        connect(&navigationModel_, SIGNAL(errorMessage(const QString&)),
		    this, SLOT(onErrorDialog(const QString&)), Qt::UniqueConnection);

        connect(&navigationModel_, SIGNAL(openCSource(QString const&, QSharedPointer<AL_IPXACTModels::Component>)),
                this, SIGNAL(openCSource(QString const&, QSharedPointer<AL_IPXACTModels::Component>)), Qt::UniqueConnection);

	    connect(&navigationModel_, SIGNAL(selectItem(const QModelIndex&)),
		    this, SLOT(onNavigationTreeSelection(const QModelIndex&)), Qt::UniqueConnection);
	    connect(&navigationModel_, SIGNAL(openDesign(const VLNV&, const QString&)),
		    this, SIGNAL(openDesign(const VLNV&, const QString&)), Qt::UniqueConnection);
	    connect(&navigationModel_, SIGNAL(openBus(const VLNV&)),
		    this, SIGNAL(openBus(const VLNV&)), Qt::UniqueConnection);
	    connect(&navigationModel_, SIGNAL(openComDefinition(const VLNV&)),
		    this, SIGNAL(openComDefinition(const VLNV&)), Qt::UniqueConnection);
	    connect(&navigationModel_, SIGNAL(openSWDesign(const VLNV&, const QString&)),
		    this, SIGNAL(openSWDesign(const VLNV&, const QString&)), Qt::UniqueConnection);
	    connect(&navigationModel_, SIGNAL(openSystemDesign(const VLNV&, const QString&)),
		    this, SIGNAL(openSystemDesign(const VLNV&, const QString&)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::~ComponentEditorByProjectDesign()
    //-----------------------------------------------------------------------------
    ComponentEditorByProjectDesign::~ComponentEditorByProjectDesign()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::getIdentifyingVLNV()
    //-----------------------------------------------------------------------------
    VLNV ComponentEditorByProjectDesign::getIdentifyingVLNV() const
    {
        return getDocumentVLNV();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::getDocumentVLNV()
    //-----------------------------------------------------------------------------
    VLNV ComponentEditorByProjectDesign::getDocumentVLNV() const
    {
	    return component_->getVlnv();
    }

    //-----
    // Function: ComponentEditorByProjectDesign::DocumentXmlPath()
    // Date: 19.10.2026
    // Project Design component XML for the tab clipboard menu.
    //-----
    QString ComponentEditorByProjectDesign::DocumentXmlPath() const
    {
        if (designInterface_ == nullptr)
        {
            return QString();
        }

        // Identifying VLNV is the component opened from the design tree. Added: 19.10.2026
        VLNV const vlnv = getIdentifyingVLNV();
        if (!vlnv.isValid())
        {
            return QString();
        }

        // Changed: 24.10.2026 — Use the handler that has the file. A library
        // component opened from the design tree has an empty design path.
        AL_KactusAPI::LibraryInterface* writer = ComponentFileWriter();
        if (writer == nullptr)
        {
            return QString();
        }

        return writer->getPath(vlnv);
    }

    //-----
    // Function: ComponentEditorByProjectDesign::ComponentFileWriter()
    // Date: 24.10.2026
    // Design getPath() is empty for a Project Library VLNV. Return the handler
    // that actually stores the component XML.
    //-----
    AL_KactusAPI::LibraryInterface* ComponentEditorByProjectDesign::ComponentFileWriter() const
    {
        if (component_.isNull())
        {
            return nullptr;
        }

        VLNV const vlnv = component_->getVlnv();
        if (designInterface_ != nullptr && !designInterface_->getPath(vlnv).isEmpty())
        {
            return designInterface_;
        }

        if (libHandler_ != nullptr && !libHandler_->getPath(vlnv).isEmpty())
        {
            return libHandler_;
        }

        return nullptr;
    }

    //-----
    // Function: ComponentEditorByProjectDesign::OpenXmlUsesProjectLibrary()
    // Date: 30.10.2026
    // Library-owned files use the Project Library Open XML signal (see header).
    //-----
    bool ComponentEditorByProjectDesign::OpenXmlUsesProjectLibrary() const
    {
        // Same handler choice as save and the clipboard path. Added: 30.10.2026
        AL_KactusAPI::LibraryInterface* const writer = ComponentFileWriter();
        return writer != nullptr && writer == libHandler_ && writer != designInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::isHWImplementation()
    //-----------------------------------------------------------------------------
    bool ComponentEditorByProjectDesign::isHWImplementation() const
    {
        return component_->getImplementation() == AL_IPXACTModels::KactusAttribute::HW;
    }

    //-----
    // Function: ComponentEditorByProjectDesign::refresh()
    // Changed: 04.11.2026 — Reload through ComponentFileWriter(). Design getModel
    // misses a Project Library file whose design path is empty.
    //-----
    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::refresh()
    //-----------------------------------------------------------------------------
    void ComponentEditorByProjectDesign::refresh()
    {
        // Changed: 04.11.2026 — Read the handler that owns the file before clearing
        // the editor. A missing model keeps the current page and reports the same
        // missing-path error as save().
        AL_KactusAPI::LibraryInterface* writer = ComponentFileWriter();
        VLNV const compVLNV = component_.isNull() ? VLNV() : component_->getVlnv();
        QSharedPointer<AL_IPXACTModels::Component> comp;
        if (writer != nullptr)
        {
            comp = writer->getModel<AL_IPXACTModels::Component>(compVLNV);
        }

        if (writer == nullptr || comp.isNull())
        {
            QString const vlnvText = component_.isNull() ? QString() : component_->getVlnv().toString();
            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::Design_ProjectDesign,
                ELogType::Error,
                tr("Could not write %1. No component file path.").arg(vlnvText));
            return;
        }

	    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

	    // remember the locked state
	    bool locked = isProtected();
	
	    // clear the slots 
	    editorSlot_.setWidget(NULL);
	    visualizerSlot_.setWidget(NULL);

	    // rebuild the navigation tree
	    navigationModel_.setRootItem(createNavigationRootForComponent(comp));
	    component_.clear();
	    component_ = comp;

        referenceCounter_->setComponent(component_);
        parameterReferenceTree_->setComponent(component_);

        parameterFinder_->setComponent(comp);
        fullParameterFinder_->setComponent(comp);

	    // open the general editor.
	    onItemActivated(proxy_.index(0, 0, QModelIndex()));

	    // the document is no longer modified
	    // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
	    slotSetModified(false);
	    TabDocument::refresh();

	    // set the protection state to same as before refreshing
	    setProtection(locked);

	    QApplication::restoreOverrideCursor();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::applySettings()
    //-----------------------------------------------------------------------------
    void ComponentEditorByProjectDesign::applySettings(QSettings& settings)
    {
	    setRowVisibility(settings);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::getHwItemNames()
    //-----------------------------------------------------------------------------
    QStringList ComponentEditorByProjectDesign::getHwItemNames()
    {
	    QStringList itemNames;

	    itemNames << "File_sets" << "Choices" << "Parameters" << "Memory_maps" << 
		    "Address_spaces" << "Instantiations" << "Views" << "Software_views" << "System_views" << "Ports" <<
            "Bus_interfaces" << "Indirect_interfaces" << "Channels" << "Remap_states" << "Cpus" <<
            "Other_clock_drivers" << "Reset_types" << "COM_interfaces" << "Software_properties";

	    return itemNames;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::getSwItemNames()
    //-----------------------------------------------------------------------------
    QStringList ComponentEditorByProjectDesign::getSwItemNames()
    {
	    QStringList itemNames;

	    itemNames << "File_sets" << "Choices" << "Parameters" << "Software_views" << "COM_interfaces" << 
		    "API_interfaces" << "Software_properties";

	    return itemNames;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::validate()
    //-----------------------------------------------------------------------------
    bool ComponentEditorByProjectDesign::validate(QVector<QString>& errorList)
    {
        if (!validator_.validate(component_))
        {
            validator_.findErrorsIn(errorList, component_);
            return false;
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::save()
    // Changed: 24.10.2026 — Write the handler that has a file path. Design
    // contains() is true for library VLNVs, but getPath() is empty and the
    // write was "Could not write <vlnv> to".
    //-----------------------------------------------------------------------------
    bool ComponentEditorByProjectDesign::save()
    {
        AL_KactusAPI::LibraryInterface* writer = ComponentFileWriter();
        if (writer == nullptr)
        {
            // VLNV text for the missing-path error. Added: 24.10.2026
            QString const vlnvText = component_.isNull() ? QString() : component_->getVlnv().toString();
            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::Design_ProjectDesign,
                ELogType::Error,
                tr("Could not write %1. No component file path.").arg(vlnvText));
            return false;
        }

        if (writer->writeModelToFile(component_))
        {
            navigationModel_.clearItemsModified();
		    return TabDocument::save();
	    }

        return false;
    }

    //-----
    // Function: ComponentEditorByProjectDesign::saveAs()
    // Changed: 04.11.2026 — Dialog, source path, and write use ComponentFileWriter()
    // so a library file opened from the design tree is not written through design.
    //-----
    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::saveAs()
    //-----------------------------------------------------------------------------
    bool ComponentEditorByProjectDesign::saveAs()
    {
        // Changed: 04.11.2026 — Refuse Save As when neither handler has a file path.
        AL_KactusAPI::LibraryInterface* writer = ComponentFileWriter();
        if (writer == nullptr)
        {
            QString const vlnvText = component_.isNull() ? QString() : component_->getVlnv().toString();
            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::Design_ProjectDesign,
                ELogType::Error,
                tr("Could not write %1. No component file path.").arg(vlnvText));
            return false;
        }

	    // Ask the user for a new VLNV along with attributes and directory.
        AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier = component_->getHierarchy();
        AL_IPXACTModels::KactusAttribute::Firmness firmness = component_->getFirmness();
        QVector<AL_IPXACTModels::TagData> tags = component_->getTags();

	    VLNV vlnv;
	    QString directory;

        if (component_->getImplementation() == AL_IPXACTModels::KactusAttribute::HW)
        {
	        if (!NewObjectDialog::saveAsDialog(
                parentWidget(), writer, component_->getVlnv(), prodHier, firmness, tags, vlnv, directory))
            {
		        return false;
	        }
        }
        else
        {
            if (!NewObjectDialog::saveAsDialog(parentWidget(), writer, component_->getVlnv(), vlnv, directory))
            {
                return false;
            }
        }

	    // save pointer to the old component
	    QSharedPointer<AL_IPXACTModels::Component> oldComponent = component_;

	    // create copies of the objects so saving is not done to the original component
	    component_ = QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component(*component_));

	    // make sure the vlnv type is correct
	    VLNV compVLNV = vlnv;
	    compVLNV.setType(VLNV::COMPONENT);

	    // update the vlnv
	    component_->setVlnv(vlnv);
        component_->setHierarchy(prodHier);
        component_->setFirmness(firmness);

	    // get the paths to the original xml file
        // Changed: 04.11.2026 — Source path and write stay on the handler captured above.
        QFileInfo sourceInfo(writer->getPath(oldComponent->getVlnv()));
	    QString sourcePath = sourceInfo.absolutePath();

	    // update the file paths and copy necessary files
        updateComponentFiles(component_, oldComponent, sourcePath, directory);

	    // Write the component to a file.
        if (writer->writeModelToFile(directory, component_))
        {
		    setDocumentName(compVLNV.getName() + " (" + compVLNV.getVersion() + ")");
            navigationModel_.clearItemsModified();
		    return TabDocument::saveAs();
	    }
	    else
        {
    //		emit errorMessage(tr("Component was not saved to disk."));
		    return false;
	    }

        clearRelatedVLNVs();
        addRelatedVLNV(compVLNV);

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::onNavigationTreeSelection()
    //-----------------------------------------------------------------------------
    void ComponentEditorByProjectDesign::onNavigationTreeSelection( const QModelIndex& index )
    {
	    navigationView_.setCurrentIndex(index);
	    onItemActivated(index);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::onExpand()
    //-----------------------------------------------------------------------------
    void ComponentEditorByProjectDesign::onExpand(const QModelIndex& index)
    {    
        // Expand parents until root is hit.            
        QModelIndex parentIndex = index;
        while(parentIndex.isValid())
        {
            navigationView_.expand(proxy_.mapFromSource(parentIndex));
            parentIndex = parentIndex.parent();
        }    
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::onErrorDialog()
    //-----------------------------------------------------------------------------
    void ComponentEditorByProjectDesign::onErrorDialog(const QString& message)
    {
        MetroMessageDialog::ShowWarningOk(this, tr("Component editor"), message);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::onItemActivated()
    //-----------------------------------------------------------------------------
    void ComponentEditorByProjectDesign::onItemActivated( const QModelIndex& index )
    {
        // If tree proxy model index is used, the item must be retrieved from the source model.
        const ComponentEditorTreeProxyModel* indexModel =
            dynamic_cast<const ComponentEditorTreeProxyModel*>(index.model());
	    ComponentEditorItem* item = 0;
        if ( indexModel == 0 )
        {
            item = static_cast<ComponentEditorItem*>(index.internalPointer());
        }
        else
        {
            item = static_cast<ComponentEditorItem*>(proxy_.mapToSource(index).internalPointer());
        }

        Q_ASSERT(item);

	    QList<int> editorVisualizerSizes;

	    ItemEditor* editor = item->editor();
	    if (editor)
        {
		    // the width of the previous editor
		    QWidget* prevEditor = editorSlot_.getWidget();
		    if (prevEditor)
            {
			    int prevWidth = prevEditor->size().width();
			    editorVisualizerSizes.append(prevWidth);
		    }
		    // if there was no previous editor then use the size hint
		    else
            {
			    editorVisualizerSizes.append(editor->sizeHint().width());
		    }
		    editor->refresh();
	    }
	    // if there is no editor then hide the editor slot
	    else
        {
		    editorVisualizerSizes.append(0);
	    }
	    editorSlot_.setWidget(editor);

	    ItemVisualizer* visualizer = item->visualizer();
	    if (visualizer)
        {
		    // the width of the previous visualizer
		    QWidget* prevVisualizer = visualizerSlot_.getWidget();
		    if (prevVisualizer) {
			    int prevWidth = prevVisualizer->size().width();
			    editorVisualizerSizes.append(prevWidth);
		    }
		    // if there was no previous visualizer then use the size hint
		    else
            {
			    editorVisualizerSizes.append(visualizer->sizeHint().width());
		    }
	    }
	    // if there is no visualizer then hide the visualizer slot
	    else
        {
		    editorVisualizerSizes.append(0);
	    }
	    visualizerSlot_.setWidget(visualizer);

	    editorVisualizerSplitter_.setSizes(editorVisualizerSizes);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::setProtection()
    //-----------------------------------------------------------------------------
    void ComponentEditorByProjectDesign::setProtection( bool locked )
    {
        TabDocument::setProtection(locked);

        // tell tree items to change the state of the editors
        navigationModel_.setLocked(locked);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::setRowVisibility()
    //-----------------------------------------------------------------------------
    void ComponentEditorByProjectDesign::setRowVisibility(QSettings& settings)
    {
        QString workSpace = settings.value("Workspaces/CurrentWorkspace").toString();

        settings.beginGroup("Workspaces/" + workSpace + "/ComponentEditorFilters");

        if (isHWImplementation())
        {
            settings.beginGroup("HW");
            settings.beginGroup(AL_IPXACTModels::KactusAttribute::hierarchyToString(component_->getHierarchy()));
        }
        else
        {
            settings.beginGroup("SW");
        }

        // List of the hidden rows in component editor.
        QStringList hiddenRows;
        for (QString name : settings.childKeys()) 
        {
            if (settings.value(name, true).toBool() == false)
            {
                QString wordReplaced = name.replace("_"," ");
                hiddenRows.append(wordReplaced);
            }
        }

        if (isHWImplementation())
        {
            // End hierarchy group.
            settings.endGroup();
        }

        // End hardware or software group.
        settings.endGroup();

        // End Workspace/CurrentWorkspace/ComponentEditorFilters group.
        settings.endGroup();

        proxy_.setRowVisibility( hiddenRows );
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::createNavigationRootForComponent()
    //-----------------------------------------------------------------------------
    QSharedPointer<ComponentEditorRootItem> ComponentEditorByProjectDesign::createNavigationRootForComponent(
        QSharedPointer<AL_IPXACTModels::Component> component)
    {
        ComponentEditorRootItem* root = new ComponentEditorRootItem(designInterface_, component, &navigationModel_);

        QSharedPointer<ComponentEditorGeneralItem> generalItem(
            new ComponentEditorGeneralItem(&navigationModel_, designInterface_, component, root));

        connect(generalItem.data(), SIGNAL(changeVendorExtensions(QString const&, QSharedPointer<AL_IPXACTModels::Extendable>)),
            this, SIGNAL(changeVendorExtensions(QString const&, QSharedPointer<AL_IPXACTModels::Extendable>)), Qt::UniqueConnection);

        root->addChildItem(generalItem);

        GeneralEditor* genEditor = static_cast<GeneralEditor*>(root->child(0)->editor());

        connect(genEditor, SIGNAL(hierarchyChanged(QSettings&)), this, SLOT(setRowVisibility(QSettings&)));

        // Changed: 17.12.2026 — Resolve file-set paths from the handler that stores
        // the component XML. ProjectDesignHandler::getPath() is empty for a Project
        // Library VLNV, so a relative name such as rtl/if_sig_else_0.v was missing.
        AL_KactusAPI::LibraryInterface* fileSetHandler = ComponentFileWriter();
        if (fileSetHandler == nullptr)
        {
            fileSetHandler = designInterface_;
        }

        root->addChildItem(QSharedPointer<ComponentEditorFileSetsItem>( new ComponentEditorFileSetsItem(
            &navigationModel_, fileSetHandler, component, referenceCounter_, parameterFinder_,
            expressionParser_, expressionFormatter_, root)));

        if (component->getImplementation() == AL_IPXACTModels::KactusAttribute::HW)
        {
            QSharedPointer<ComponentEditorParametersItem> parametersItem(new ComponentEditorParametersItem(
                &navigationModel_, designInterface_, component, referenceCounter_, parameterFinder_, expressionParser_,
                expressionFormatter_, root));

            root->addChildItem(parametersItem);

            connect(parametersItem.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
                parameterReferenceWindow_, SLOT(openReferenceTree(QString const&, QString const)),
                Qt::UniqueConnection);

    #if COMPONENTEDITORMEMMAPSITEM_DISABLE_20231229 == 0
            root->addChildItem(QSharedPointer<ComponentEditorMemMapsItem>(new ComponentEditorMemMapsItem(
                &navigationModel_, designInterface_, component, referenceCounter_, parameterFinder_, expressionFormatter_,
                expressionParser_, root)));
    #else
            // ComponentEditorMemMapsItem remove
    #endif

    #if COMPONENTEDITORADDRSPACESITEM_DISABLE_20231229 == 0

            root->addChildItem(QSharedPointer<ComponentEditorAddrSpacesItem>(new ComponentEditorAddrSpacesItem(
                &navigationModel_, designInterface_, component, referenceCounter_, parameterFinder_, expressionFormatter_,
                expressionParser_, root)));

    #else
            // ComponentEditorAddrSpacesItem remove
    #endif
        }

		//InstantiationsItem is used for both HW and SW components, so it is not disabled.
        QSharedPointer<InstantiationsItem> instantiationsItem (new InstantiationsItem(&navigationModel_, designInterface_,
            component, referenceCounter_, parameterFinder_, expressionFormatter_, expressionParser_, root));

        root->addChildItem(instantiationsItem);

        connect(instantiationsItem.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
            parameterReferenceWindow_, SLOT(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);
    
    #if COMPONENTEDITORVIEWSITEM_DISABLE_20231229 == 0
        QSharedPointer<ComponentEditorViewsItem> viewsItem(new ComponentEditorViewsItem(&navigationModel_, designInterface_,
            component, referenceCounter_, parameterFinder_, expressionFormatter_, expressionParser_, root));

        root->addChildItem(viewsItem);

        connect(viewsItem.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
            parameterReferenceWindow_, SLOT(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);
    #else
        // ComponentEditorViewsItem remove
    #endif

    #if COMPONENTEDITORSYSTEMVIEWSITEM_DISABLE_20231229 == 0
        if (component->getImplementation() != AL_IPXACTModels::KactusAttribute::SW)
        {
            root->addChildItem(QSharedPointer<ComponentEditorSystemViewsItem>(new ComponentEditorSystemViewsItem(
                &navigationModel_, designInterface_, component, parameterFinder_, expressionParser_, expressionFormatter_,
                root)));
        }
    #else
        // ComponentEditorSystemViewsItem remove
    #endif

        if (component->getImplementation() == AL_IPXACTModels::KactusAttribute::HW)
        {
            AL_KactusAPI::BusInterfaceInterface* busInterface = AL_KactusAPI::BusInterfaceInterfaceFactory::createBusInterface(
                parameterFinder_, expressionFormatter_, expressionParser_, component, libHandler_);

            AL_KactusAPI::AbstractionTypeInterface* absTypeInterface = busInterface->getAbstractionTypeInterface();
            if (absTypeInterface)
            {
                AL_KactusAPI::PortMapInterface* portMapInterface =
                    dynamic_cast<AL_KactusAPI::PortMapInterface*>(absTypeInterface->getPortMapInterface());

                if (portMapInterface)
                {
                    QSharedPointer<ComponentEditorPortsItem> portsItem(new ComponentEditorPortsItem(&navigationModel_,
                        designInterface_, //libHandler_, 
                        component, referenceCounter_, parameterFinder_, expressionFormatter_,
                        expressionParser_, busInterface, root));

#ifdef __AL_AWM_MODIFY__
                    _PortsItem = portsItem;
#endif

                    root->addChildItem(portsItem);
                    connect(portsItem.data(), SIGNAL(createInterface()),
                        root, SLOT(onInterfaceAdded()), Qt::UniqueConnection);

                    connect(portsItem.data(),
                        SIGNAL(changeVendorExtensions(QString const&, QSharedPointer<AL_IPXACTModels::Extendable>)),
                        this, SIGNAL(changeVendorExtensions(QString const&, QSharedPointer<AL_IPXACTModels::Extendable>)),
                        Qt::UniqueConnection);

    
                    // Changed: 18.10.2026 — Bus interface tree stays on the design handler.
                    // AbsDef drops are checked against the project library (libHandler_).
                    QSharedPointer<ComponentEditorBusInterfacesItem> busInterfaceItem(
                        new ComponentEditorBusInterfacesItem(busInterface, portMapInterface, &navigationModel_,
                            designInterface_,// libHandler_, 
                            component, referenceCounter_, parameterFinder_, expressionFormatter_,
                            expressionParser_, root, parentWidget(), libHandler_));

                    root->addChildItem(busInterfaceItem);

                    connect(busInterfaceItem.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
                        parameterReferenceWindow_, SLOT(openReferenceTree(QString const&, QString const&)),
                        Qt::UniqueConnection);
    
    #if COMPONENTEDITORINDIRECTINTERFACESITEM_DISABLE_20231229 == 0
                    QSharedPointer<ComponentEditorIndirectInterfacesItem> indirectInterfacesItem(
                        QSharedPointer<ComponentEditorIndirectInterfacesItem>(
                            new ComponentEditorIndirectInterfacesItem(&navigationModel_, libHandler_, component,
                                referenceCounter_, parameterFinder_, expressionFormatter_, expressionParser_,
                                busInterface, root, parentWidget())));

                    root->addChildItem(indirectInterfacesItem);

                    connect(indirectInterfacesItem.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
                        parameterReferenceWindow_, SLOT(openReferenceTree(QString const&, QString const&)),
                        Qt::UniqueConnection);
    #else
                    // ComponentEditorIndirectInterfacesItem remove
    #endif
                }
            }

    #if COMPONENTEDITORCHANNELSITEM_DISABLE_20231229 == 0
            root->addChildItem(QSharedPointer<ComponentEditorChannelsItem>(
                new ComponentEditorChannelsItem(&navigationModel_, designInterface_, component, expressionParser_, root)));
    #else
            // ComponentEditorChannelsItem remove
    #endif

    #if REMAPSTATESITEM_DISABLE_20231229 == 0
            root->addChildItem(QSharedPointer<RemapStatesItem>(
                new RemapStatesItem(&navigationModel_, designInterface_, component, referenceCounter_, parameterFinder_,
                expressionFormatter_, expressionParser_, root)));
    #else
            // RemapStatesItem remove
    #endif

    #if COMPONENTEDITORCPUSITEM_DISABLE_20231229 == 0
            root->addChildItem(QSharedPointer<ComponentEditorCpusItem>(
                new ComponentEditorCpusItem(&navigationModel_, designInterface_, component, expressionParser_, root)));
    #else
            // ComponentEditorCpusItem remove
    #endif

    #if COMPONENTEDITOROTHERCLOCKSITEM_DISABLE_20231229 == 0
            root->addChildItem(QSharedPointer<ComponentEditorOtherClocksItem>(
                new ComponentEditorOtherClocksItem(&navigationModel_, designInterface_, component, expressionParser_, root)));
    #else
            // ComponentEditorOtherClocksItem remove
    #endif

    #if RESETTYPESITEM_DISABLE_20231229 == 0
            root->addChildItem(QSharedPointer<ResetTypesItem>(
                new ResetTypesItem(&navigationModel_, designInterface_, component, validator_, root)));
    #else
            // ResetTypesItem remove
    #endif
        }
        else if (component->getImplementation() == AL_IPXACTModels::KactusAttribute::SW)
        {
    #if COMPONENTEDITORAPIINTERFACESITEM_DISABLE_20231229 == 0
            root->addChildItem(QSharedPointer<ComponentEditorAPIInterfacesItem>(
                new ComponentEditorAPIInterfacesItem(&navigationModel_, designInterface_, component, root)));
    #else
            // ComponentEditorAPIInterfacesItem remove
    #endif
        }  

    #if COMPONENTEDITORCOMINTERFACESITEM_DISABLE_20231229 == 0
        root->addChildItem(QSharedPointer<ComponentEditorComInterfacesItem>(
            new ComponentEditorComInterfacesItem(&navigationModel_, designInterface_, component, root)));
    #else
        // ComponentEditorComInterfacesItem remove
    #endif

    #if COMPONENTEDITORSWPROPERTIESITEM_DISABLE_20231229 == 0
        root->addChildItem(QSharedPointer<ComponentEditorSWPropertiesItem>(
            new ComponentEditorSWPropertiesItem(&navigationModel_, designInterface_, component, root)));
    #else
        // ComponentEditorSWPropertiesItem remove
    #endif

        return QSharedPointer<ComponentEditorRootItem>(root);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::setupLayout()
    //-----------------------------------------------------------------------------
    void ComponentEditorByProjectDesign::setupLayout()
    {
        // the top layout contains only the navigation splitter
        QHBoxLayout* layout = new QHBoxLayout(this);
        layout->addWidget(&navigationSplitter_);
        layout->setContentsMargins(5, 5, 5, 5);

        // editor visualizer splitter contains the editor- and visualizer slots
        editorVisualizerSplitter_.addWidget(&editorSlot_);
        editorVisualizerSplitter_.addWidget(&visualizerSlot_);

        // navigation splitter contains the navigation tree and the other splitter
        navigationSplitter_.addWidget(&navigationView_);
        navigationSplitter_.addWidget(&editorVisualizerSplitter_);
        navigationSplitter_.setStretchFactor(1, 1);

        // The navigation tree takes 1/5 of the space available and editor and 
        // visualizer take the rest
        QList<int> navigationSize;
        navigationSize.append(ComponentTreeView::DEFAULT_WIDTH);
        navigationSize.append(4 * ComponentTreeView::DEFAULT_WIDTH);
        navigationSplitter_.setSizes(navigationSize);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::updateComponentFiles()
    //-----------------------------------------------------------------------------
    void ComponentEditorByProjectDesign::updateComponentFiles(QSharedPointer<AL_IPXACTModels::Component> targetComponent,
        QSharedPointer<AL_IPXACTModels::Component> otherComponent, QString const& sourcePath, QString const& targetPath)
    {
        // can't operate on the same component
        if (targetComponent == otherComponent)
        {
            return;
        }

        // get the files from the other component
        for (QString const& file : getComponentFileNames(otherComponent))
        {
            // get the absolute path to the file
            QDir source(sourcePath);
            QString absoluteSource = source.absoluteFilePath(file);

            // if file is located under the source directory
            if (!file.contains(QString("../")))
            {

                QDir target(targetPath);
                QString absoluteTarget = target.absoluteFilePath(file);

                QFileInfo targetInfo(absoluteTarget);

                target.mkpath(targetInfo.absolutePath());
                QFile::copy(absoluteSource, absoluteTarget);

            }
            // if file is higher in directory hierarchy than the source directory
            else
            {
                // update the file name
                changeFileName(file, absoluteSource, targetComponent);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::getComponentFileNames()
    //-----------------------------------------------------------------------------
    QStringList ComponentEditorByProjectDesign::getComponentFileNames(QSharedPointer<AL_IPXACTModels::Component> component) const
    {
        QStringList fileNames;
        for (QSharedPointer<AL_IPXACTModels::FileSet> fileSet : *component->getFileSets())
        {
            fileNames.append(fileSet->getFileNames());
        }

        return fileNames;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::changeFileName()
    //-----------------------------------------------------------------------------
    void ComponentEditorByProjectDesign::changeFileName(QString const& from, QString const& to, QSharedPointer<AL_IPXACTModels::Component> component)
        const
    {
        for (QSharedPointer<AL_IPXACTModels::FileSet> fileSet : *component->getFileSets())
        {
            if (fileSet->contains(from))
            {
                fileSet->changeFileName(from, to);
                return;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::openItemEditor()
    //-----------------------------------------------------------------------------
    void ComponentEditorByProjectDesign::openItemEditor(QVector<QString> itemIdentifierChain)
    {
        QModelIndex itemIndex = navigationModel_.getIndexOfItem(itemIdentifierChain);
        if (itemIndex.isValid())
        {
            onExpand(itemIndex);
            onItemActivated(itemIndex);
        }
    }

#ifdef __AL_AWM_MODIFY__
    //-----
    // Function: ComponentEditorByProjectDesign::NavigateToBusInterfacePortMap()
    // Date: 04.11.2026
    // Opens the bus interface port-map page for a Project Design log jump.
    //-----
    bool ComponentEditorByProjectDesign::NavigateToBusInterfacePortMap(
        QString const& busInterfaceName,
        QString const& abstractionVlnv,
        QString const& logicalPortName)
    {
        const QVector<QString> itemChain = { tr("Bus interfaces"), busInterfaceName };
        const QModelIndex sourceIndex = navigationModel_.getIndexOfItem(itemChain);
        if (!sourceIndex.isValid())
        {
            return false;
        }

        onExpand(sourceIndex);
        const QModelIndex proxyIndex = proxy_.mapFromSource(sourceIndex);
        onNavigationTreeSelection(proxyIndex);

        auto* item = static_cast<ComponentEditorItem*>(sourceIndex.internalPointer());
        auto* busInterfaceItem = dynamic_cast<ComponentEditorBusInterfaceItem*>(item);
        if (!busInterfaceItem)
        {
            return false;
        }

        auto* busInterfaceEditor = dynamic_cast<BusInterfaceEditor*>(busInterfaceItem->editor());
        if (!busInterfaceEditor)
        {
            return false;
        }

        busInterfaceEditor->ShowPortMapsTab();

        BusInterfacePortMapTab* portMapsTab = busInterfaceEditor->PortMapsEditor();
        if (!portMapsTab)
        {
            return false;
        }

        portMapsTab->SelectAbstractionReference(abstractionVlnv);
        portMapsTab->FocusLogicalPort(logicalPortName);
        return true;
    }
#endif

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorByProjectDesign::getComponent()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Component> ComponentEditorByProjectDesign::getComponent() const
    {
        return component_;
    }

    QString ComponentEditorByProjectDesign::GetCurrentSelectedPageName()
    {
        // Get current index from the tree view (this is a proxy index)
        QModelIndex proxyIndex = navigationView_.currentIndex();

        if (!proxyIndex.isValid())
        {
            return QString(); // No item selected
        }

        // Map proxy index to source model index
        QModelIndex sourceIndex = proxy_.mapToSource(proxyIndex);

        // Get the display text from the source model
        QString itemName = navigationModel_.data(sourceIndex, Qt::DisplayRole).toString();

        return itemName;
    }

    bool ComponentEditorByProjectDesign::IsCurrentSelectedPage_Port()
    {
        QString s = this->GetCurrentSelectedPageName();
        return s == "Ports";
    }

    void ComponentEditorByProjectDesign::Port_List()
    {
        //_PortsItem->
    }

}; // end of 'namespace AL_UI'