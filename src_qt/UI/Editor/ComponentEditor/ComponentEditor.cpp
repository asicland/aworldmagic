#include <UI/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
//-----------------------------------------------------------------------------
// File: ComponentEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 16.5.2012
//
// Description:
// The editor to edit/packet IP-Xact components.
//-----------------------------------------------------------------------------
#include <KactusAPI/PortMapInterface.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorRootItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorGeneralItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorFileSetsItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorParametersItem.h>
// Changed: 04.11.2026 — Global Library tree includes Memory maps, Address spaces, and Instantiations.
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorMemMapsItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorAddrSpacesItem.h>
#include <UI/Editor/ComponentEditor/treeStructure/InstantiationsItem.h>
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

#include "ComponentEditor.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditor::ComponentEditor()
    //-----------------------------------------------------------------------------
    ComponentEditor::ComponentEditor(AL_KactusAPI::LibraryInterface* libHandler,
								     QSharedPointer<AL_IPXACTModels::Component> component,
								     QWidget *parent):
    TabDocument(parent, DOC_PROTECTION_SUPPORT),
    libHandler_(libHandler),
    component_(component),
    navigationSplitter_(Qt::Horizontal, this),
    editorVisualizerSplitter_(Qt::Horizontal, &navigationSplitter_), 
    navigationModel_(this),
    navigationView_(libHandler, component->getVlnv(), &navigationSplitter_),
    proxy_(this),
    editorSlot_(&editorVisualizerSplitter_),
    visualizerSlot_(&editorVisualizerSplitter_),
    parameterFinder_(new AL_KactusAPI::ParameterCache(component_)),
    fullParameterFinder_(),
    referenceCounter_(0),
    expressionFormatter_(new AL_KactusAPI::ExpressionFormatter(parameterFinder_)),
    expressionParser_(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder_)),
    validator_(expressionParser_, libHandler_),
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
	    Q_ASSERT(libHandler_);

        // Changed: 05.10.2026 — "Library" is Global Library; "Project" is Project Library.
        whatWindowIsThis_ = (libHandler_->getType() == QStringLiteral("Library"))
            ? GLOBAL_LIBRARY_COMPONENT
            : PROJECT_LIBRARY_COMPONENT;

	    // set the name and type for the tab
        setDocumentName( QString("[%3] %1 (%2) ").arg(component_->getVlnv().getName()).arg(
            component_->getVlnv().getVersion()).arg(libHandler_->getType()) );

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
		        this, &ComponentEditor::signalContentChanged, Qt::UniqueConnection);
        connect(&navigationModel_, &ComponentEditorTreeModel::contentChanged,
            this, &ComponentEditor::signalContentChanged, Qt::UniqueConnection);
        connect(&navigationModel_, SIGNAL(errorMessage(const QString&)),
		    this, SLOT(onErrorDialog(const QString&)), Qt::UniqueConnection);

    //    connect(&navigationModel_, SIGNAL(openCSource(QString const&, QSharedPointer<AL_IPXACTModels::Component>)),
    //            this, SIGNAL(openCSource(QString const&, QSharedPointer<AL_IPXACTModels::Component>)), Qt::UniqueConnection);

	    connect(&navigationModel_, SIGNAL(selectItem(const QModelIndex&)),
		    this, SLOT(onNavigationTreeSelection(const QModelIndex&)), Qt::UniqueConnection);
	    connect(&navigationModel_, SIGNAL(openDesign(const VLNV&, const QString&)),
		    this, SIGNAL(openDesign(const VLNV&, const QString&)), Qt::UniqueConnection);
	    connect(&navigationModel_, SIGNAL(openBus(const VLNV&)),
		    this, SIGNAL(openBus(const VLNV&)), Qt::UniqueConnection);
    //	connect(&navigationModel_, SIGNAL(openComDefinition(const VLNV&)),
    //		this, SIGNAL(openComDefinition(const VLNV&)), Qt::UniqueConnection);
    //	connect(&navigationModel_, SIGNAL(openSWDesign(const VLNV&, const QString&)),
    //		this, SIGNAL(openSWDesign(const VLNV&, const QString&)), Qt::UniqueConnection);
    //	connect(&navigationModel_, SIGNAL(openSystemDesign(const VLNV&, const QString&)),
    //		this, SIGNAL(openSystemDesign(const VLNV&, const QString&)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditor::~ComponentEditor()
    //-----------------------------------------------------------------------------
    ComponentEditor::~ComponentEditor()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditor::getIdentifyingVLNV()
    //-----------------------------------------------------------------------------
    VLNV ComponentEditor::getIdentifyingVLNV() const
    {
        return getDocumentVLNV();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditor::getDocumentVLNV()
    //-----------------------------------------------------------------------------
    VLNV ComponentEditor::getDocumentVLNV() const
    {
	    return component_->getVlnv();
    }

    //-----
    // Function: ComponentEditor::DocumentXmlPath()
    // Date: 19.10.2026
    // Global Library component XML for the tab clipboard menu.
    //-----
    QString ComponentEditor::DocumentXmlPath() const
    {
        if (libHandler_ == nullptr)
        {
            return QString();
        }

        // Identifying VLNV is the component. Added: 19.10.2026
        VLNV const vlnv = getIdentifyingVLNV();
        if (!vlnv.isValid())
        {
            return QString();
        }

        return libHandler_->getPath(vlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditor::isHWImplementation()
    //-----------------------------------------------------------------------------
    bool ComponentEditor::isHWImplementation() const
    {
        return component_->getImplementation() == AL_IPXACTModels::KactusAttribute::HW;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditor::refresh()
    //-----------------------------------------------------------------------------
    void ComponentEditor::refresh()
    {
	    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

	    // remember the locked state
	    bool locked = isProtected();
	
	    // clear the slots 
	    editorSlot_.setWidget(NULL);
	    visualizerSlot_.setWidget(NULL);

	    // get the VLNV of the component
	    VLNV compVLNV = component_->getVlnv();

	    // get the original model of the component
	    QSharedPointer<AL_IPXACTModels::Component> comp = libHandler_->getModel<AL_IPXACTModels::Component>(compVLNV);
	    Q_ASSERT(comp.isNull() == false);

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
    // Function: ComponentEditor::applySettings()
    //-----------------------------------------------------------------------------
    void ComponentEditor::applySettings(QSettings& settings)
    {
	    setRowVisibility(settings);
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditor::getHwItemNames()
    //-----------------------------------------------------------------------------
    QStringList ComponentEditor::getHwItemNames()
    {
	    QStringList itemNames;

	    itemNames << "File_sets" << "Choices" << "Parameters" << "Memory_maps" << 
		    "Address_spaces" << "Instantiations" << "Views" << "Software_views" << "System_views" << "Ports" <<
            "Bus_interfaces" << "Indirect_interfaces" << "Channels" << "Remap_states" << "Cpus" <<
            "Other_clock_drivers" << "Reset_types" << "COM_interfaces" << "Software_properties";

	    return itemNames;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditor::getSwItemNames()
    //-----------------------------------------------------------------------------
    QStringList ComponentEditor::getSwItemNames()
    {
	    QStringList itemNames;

	    itemNames << "File_sets" << "Choices" << "Parameters" << "Software_views" << "COM_interfaces" << 
		    "API_interfaces" << "Software_properties";

	    return itemNames;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditor::validate()
    //-----------------------------------------------------------------------------
    bool ComponentEditor::validate(QVector<QString>& errorList)
    {
        if (!validator_.validate(component_))
        {
            validator_.findErrorsIn(errorList, component_);
            return false;
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditor::save()
    //-----------------------------------------------------------------------------
    bool ComponentEditor::save()
    {
	    if (libHandler_->writeModelToFile(component_))
        {
            navigationModel_.clearItemsModified();
		    return TabDocument::save();
	    }
	    else
        {
    //		emit errorMessage(tr("Component was not saved to disk."));
		    return false;
	    }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditor::saveAs()
    //-----------------------------------------------------------------------------
    bool ComponentEditor::saveAs()
    {
	    // Ask the user for a new VLNV along with attributes and directory.
        AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier = component_->getHierarchy();
        AL_IPXACTModels::KactusAttribute::Firmness firmness = component_->getFirmness();
        QVector<AL_IPXACTModels::TagData> tags = component_->getTags();

	    VLNV vlnv;
	    QString directory;

        if (component_->getImplementation() == AL_IPXACTModels::KactusAttribute::HW)
        {
	        if (!NewObjectDialog::saveAsDialog(
                parentWidget(), libHandler_, component_->getVlnv(), prodHier, firmness, tags, vlnv, directory))
            {
		        return false;
	        }
        }
        else
        {
            if (!NewObjectDialog::saveAsDialog(parentWidget(), libHandler_, component_->getVlnv(), vlnv, directory))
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
	    QFileInfo sourceInfo(libHandler_->getPath(oldComponent->getVlnv()));
	    QString sourcePath = sourceInfo.absolutePath();

	    // update the file paths and copy necessary files
        updateComponentFiles(component_, oldComponent, sourcePath, directory);

	    // Write the component to a file.
	    if (libHandler_->writeModelToFile(directory, component_))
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
    // Function: ComponentEditor::onNavigationTreeSelection()
    //-----------------------------------------------------------------------------
    void ComponentEditor::onNavigationTreeSelection( const QModelIndex& index )
    {
	    navigationView_.setCurrentIndex(index);
	    onItemActivated(index);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditor::onExpand()
    //-----------------------------------------------------------------------------
    void ComponentEditor::onExpand(const QModelIndex& index)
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
    // Function: ComponentEditor::onErrorDialog()
    //-----------------------------------------------------------------------------
    void ComponentEditor::onErrorDialog(const QString& message)
    {
        MetroMessageDialog::ShowWarningOk(this, tr("Component editor"), message);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditor::onItemActivated()
    //-----------------------------------------------------------------------------
    void ComponentEditor::onItemActivated( const QModelIndex& index )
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
    // Function: ComponentEditor::setProtection()
    //-----------------------------------------------------------------------------
    void ComponentEditor::setProtection( bool locked )
    {
        TabDocument::setProtection(locked);

        // tell tree items to change the state of the editors
        navigationModel_.setLocked(locked);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditor::setRowVisibility()
    //-----------------------------------------------------------------------------
    void ComponentEditor::setRowVisibility(QSettings& settings)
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

    //-----
    // Function: ComponentEditor::createNavigationRootForComponent()
    // Changed: 04.11.2026 — HW Memory maps and Address spaces, then Instantiations
    // for HW and SW, in the same order as ComponentEditorEx.
    //-----
    //-----------------------------------------------------------------------------
    // Function: ComponentEditor::createNavigationRootForComponent()
    //-----------------------------------------------------------------------------
    QSharedPointer<ComponentEditorRootItem> ComponentEditor::createNavigationRootForComponent(
        QSharedPointer<AL_IPXACTModels::Component> component)
    {
        ComponentEditorRootItem* root = new ComponentEditorRootItem(libHandler_, component, &navigationModel_);

        QSharedPointer<ComponentEditorGeneralItem> generalItem(
            new ComponentEditorGeneralItem(&navigationModel_, libHandler_, component, root));

        connect(generalItem.data(), SIGNAL(changeVendorExtensions(QString const&, QSharedPointer<AL_IPXACTModels::Extendable>)),
            this, SIGNAL(changeVendorExtensions(QString const&, QSharedPointer<AL_IPXACTModels::Extendable>)), Qt::UniqueConnection);

        root->addChildItem(generalItem);

        GeneralEditor* genEditor = static_cast<GeneralEditor*>(root->child(0)->editor());

        connect(genEditor, SIGNAL(hierarchyChanged(QSettings&)), this, SLOT(setRowVisibility(QSettings&)));

        root->addChildItem(QSharedPointer<ComponentEditorFileSetsItem>( new ComponentEditorFileSetsItem(
            &navigationModel_, libHandler_, component, referenceCounter_, parameterFinder_,
            expressionParser_, expressionFormatter_, root)));

        if (component->getImplementation() == AL_IPXACTModels::KactusAttribute::HW)
        {
    
            QSharedPointer<ComponentEditorParametersItem> parametersItem(new ComponentEditorParametersItem(
                &navigationModel_, libHandler_, component, referenceCounter_, parameterFinder_, expressionParser_,
                expressionFormatter_, root));

            root->addChildItem(parametersItem);

            connect(parametersItem.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
                parameterReferenceWindow_, SLOT(openReferenceTree(QString const&, QString const)),
                Qt::UniqueConnection);

            // Changed: 04.11.2026 — Memory maps and Address spaces follow Parameters, same as ComponentEditorEx.
#if COMPONENTEDITORMEMMAPSITEM_DISABLE_20231229 == 0
            root->addChildItem(QSharedPointer<ComponentEditorMemMapsItem>(new ComponentEditorMemMapsItem(
                &navigationModel_, libHandler_, component, referenceCounter_, parameterFinder_, expressionFormatter_,
                expressionParser_, root)));
#else
            // ComponentEditorMemMapsItem remove
#endif

#if COMPONENTEDITORADDRSPACESITEM_DISABLE_20231229 == 0
            root->addChildItem(QSharedPointer<ComponentEditorAddrSpacesItem>(new ComponentEditorAddrSpacesItem(
                &navigationModel_, libHandler_, component, referenceCounter_, parameterFinder_, expressionFormatter_,
                expressionParser_, root)));
#else
            // ComponentEditorAddrSpacesItem remove
#endif
        }

        // Changed: 04.11.2026 — Instantiations is shown for HW and SW, same as ComponentEditorEx.
        QSharedPointer<InstantiationsItem> instantiationsItem(new InstantiationsItem(&navigationModel_, libHandler_,
            component, referenceCounter_, parameterFinder_, expressionFormatter_, expressionParser_, root));

        root->addChildItem(instantiationsItem);

        connect(instantiationsItem.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
            parameterReferenceWindow_, SLOT(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);

        QSharedPointer<ComponentEditorViewsItem> viewsItem(new ComponentEditorViewsItem(&navigationModel_, libHandler_,
            component, referenceCounter_, parameterFinder_, expressionFormatter_, expressionParser_, root));

        root->addChildItem(viewsItem);

        connect(viewsItem.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
            parameterReferenceWindow_, SLOT(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);
    
    
        if (component->getImplementation() == AL_IPXACTModels::KactusAttribute::HW)
        {
            AL_KactusAPI::BusInterfaceInterface* busInterface = AL_KactusAPI::BusInterfaceInterfaceFactory::createBusInterface(
                parameterFinder_, 
                expressionFormatter_, 
                expressionParser_, 
                component, 
                libHandler_);
            Q_ASSERT(busInterface != nullptr);

            AL_KactusAPI::AbstractionTypeInterface* absTypeInterface = busInterface->getAbstractionTypeInterface();
            Q_ASSERT(absTypeInterface != nullptr);

            
            AL_KactusAPI::PortMapInterface* portMapInterface = dynamic_cast<AL_KactusAPI::PortMapInterface*>(absTypeInterface->getPortMapInterface());
            Q_ASSERT(portMapInterface != nullptr);
                        
            QSharedPointer<ComponentEditorPortsItem> portsItem(
                   new ComponentEditorPortsItem(
                       &navigationModel_,
                       libHandler_, 
                       component, 
                       referenceCounter_, 
                       parameterFinder_, 
                       expressionFormatter_,
                       expressionParser_, 
                       busInterface, 
                       root)
            );

            root->addChildItem(portsItem);
            connect(portsItem.data(), SIGNAL(createInterface()), root, SLOT(onInterfaceAdded()), Qt::UniqueConnection);

            connect(portsItem.data(),
                SIGNAL(changeVendorExtensions(QString const&, QSharedPointer<AL_IPXACTModels::Extendable>)),
                this, SIGNAL(changeVendorExtensions(QString const&, QSharedPointer<AL_IPXACTModels::Extendable>)),
                Qt::UniqueConnection);

            QSharedPointer<ComponentEditorBusInterfacesItem> busInterfaceItem(
                new ComponentEditorBusInterfacesItem(
                    busInterface, 
                    portMapInterface, 
                    &navigationModel_,
                    libHandler_, 
                    component, 
                    referenceCounter_, 
                    parameterFinder_, 
                    expressionFormatter_,
                    expressionParser_, 
                    root, 
                    parentWidget())
            );

            root->addChildItem(busInterfaceItem);

            connect(busInterfaceItem.data(), 
                SIGNAL(openReferenceTree(QString const&, QString const&)),
                parameterReferenceWindow_, 
                SLOT(openReferenceTree(QString const&, QString const&)),
                Qt::UniqueConnection);
    
        }
        else if (component->getImplementation() == AL_IPXACTModels::KactusAttribute::SW)
        {
    
        }  
    
        return QSharedPointer<ComponentEditorRootItem>(root);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditor::setupLayout()
    //-----------------------------------------------------------------------------
    void ComponentEditor::setupLayout()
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
    // Function: componenteditor::updateComponentFiles()
    //-----------------------------------------------------------------------------
    void ComponentEditor::updateComponentFiles(QSharedPointer<AL_IPXACTModels::Component> targetComponent,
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
    // Function: componenteditor::getComponentFileNames()
    //-----------------------------------------------------------------------------
    QStringList ComponentEditor::getComponentFileNames(QSharedPointer<AL_IPXACTModels::Component> component) const
    {
        QStringList fileNames;
        for (QSharedPointer<AL_IPXACTModels::FileSet> fileSet : *component->getFileSets())
        {
            fileNames.append(fileSet->getFileNames());
        }

        return fileNames;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditor::changeFileName()
    //-----------------------------------------------------------------------------
    void ComponentEditor::changeFileName(QString const& from, QString const& to, QSharedPointer<AL_IPXACTModels::Component> component)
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
    // Function: componenteditor::openItemEditor()
    //-----------------------------------------------------------------------------
    void ComponentEditor::openItemEditor(QVector<QString> itemIdentifierChain)
    {
        QModelIndex itemIndex = navigationModel_.getIndexOfItem(itemIdentifierChain);
        if (itemIndex.isValid())
        {
            onExpand(itemIndex);
            onItemActivated(itemIndex);
        }
    }

#ifdef __AL_AWM_MODIFY__
    bool ComponentEditor::NavigateToBusInterfacePortMap(
        QString const& busInterfaceName,
        QString const& abstractionVlnv,
        QString const& logicalPortName)
    {
        const QVector<QString> itemChain = { tr("Bus interfaces"), busInterfaceName };
        const QModelIndex sourceIndex = navigationModel_.getIndexOfItem(itemChain);
        if (!sourceIndex.isValid()) {
            return false;
        }

        onExpand(sourceIndex);
        const QModelIndex proxyIndex = proxy_.mapFromSource(sourceIndex);
        onNavigationTreeSelection(proxyIndex);

        auto* item = static_cast<ComponentEditorItem*>(sourceIndex.internalPointer());
        auto* busInterfaceItem = dynamic_cast<ComponentEditorBusInterfaceItem*>(item);
        if (!busInterfaceItem) {
            return false;
        }

        auto* busInterfaceEditor = dynamic_cast<BusInterfaceEditor*>(busInterfaceItem->editor());
        if (!busInterfaceEditor) {
            return false;
        }

        busInterfaceEditor->ShowPortMapsTab();

        BusInterfacePortMapTab* portMapsTab = busInterfaceEditor->PortMapsEditor();
        if (!portMapsTab) {
            return false;
        }

        portMapsTab->SelectAbstractionReference(abstractionVlnv);
        portMapsTab->FocusLogicalPort(logicalPortName);
        return true;
    }
#endif

    //-----------------------------------------------------------------------------
    // Function: ComponentEditor::getComponent()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Component> ComponentEditor::getComponent() const
    {
        return component_;
    }

}; // end of 'namespace AL_UI'