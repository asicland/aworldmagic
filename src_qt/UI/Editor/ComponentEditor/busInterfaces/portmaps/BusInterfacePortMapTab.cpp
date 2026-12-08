#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/Props/AwmProperties.h>

//-----------------------------------------------------------------------------
// File: BusInterfacePortMapTab.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 23.05.2016
//
// Description:
// Tab for editing and viewing bus interface port maps.
//-----------------------------------------------------------------------------
#include <KactusAPI/PortMapInterface.h>
#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>
#include <UI/Editor/ComponentEditor/busInterfaces/portmaps/PortMapDelegate.h>
#include <UI/Editor/ComponentEditor/busInterfaces/portmaps/PortMapHeaderView.h>
#include <UI/Editor/ComponentEditor/busInterfaces/portmaps/PortMapsColumns.h>

#include "BusInterfacePortMapTab.h"


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::BusInterfacePortMapTab()
    //-----------------------------------------------------------------------------
    BusInterfacePortMapTab::BusInterfacePortMapTab(AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
        AL_KactusAPI::BusInterfaceInterface* busInterface, std::string const& busName,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, QSharedPointer<AL_KactusAPI::ParameterFinder> finder,
        AL_KactusAPI::PortMapInterface* portMapInterface, QWidget* parent):
    QWidget(parent),
    busInterface_(busInterface),
    busName_(busName),
    component_(component),
    libHandler_(libHandler),
    physicalPortView_(this),
    physicalPortModel_(portMapInterface->getPhysicalPortInterface(), this),
    physicalPortSorter_(0, portMapInterface, busInterface->getAbstractionTypeInterface(), this),
    nameFilterEditor_(new QLineEdit(this)),
    typeFilter_(this),
    directionFilter_(this),
    hideConnectedPortsBox_(this),
    physicalPrefixEditor_(new QLineEdit(this)),
    portMapModel_(finder, portMapInterface, this),
    portMapSorter_(portMapInterface, this),
    portMapView_(portMapInterface, this),
    portMapDelegate_(0),
    autoConnectButton_(QIcon(":/resources/Res/connect.png"), "Auto connect all", this),
    removeAllMappingsButton_(QIcon(":/resources/Res/delete.png"), "Remove all", this),
    autoConnector_(portMapInterface, this),
    abstractionSelector_(new QComboBox(this))
    {
        hideConnectedPortsBox_.setCheckState(Qt::Checked);

        physicalPortSorter_.setSourceModel(&physicalPortModel_);
        physicalPortView_.setModel(&physicalPortSorter_);

        portMapSorter_.setSourceModel(&portMapModel_);
        portMapView_.setModel(&portMapSorter_);
        portMapView_.sortByColumn(PortMapsColumns::LOGICAL_PORT, Qt::AscendingOrder);

        ComponentParameterModel* componentParametersModel = new ComponentParameterModel(finder, this);
        componentParametersModel->setExpressionParser(expressionParser);

        ParameterCompleter* parameterCompleter = new ParameterCompleter(this);
        parameterCompleter->setModel(componentParametersModel);

        QStringList portNames = component_->getPortNames();

        portMapDelegate_ = new PortMapDelegate(parameterCompleter, finder, portMapInterface, this);

        connect(portMapDelegate_, SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(portMapDelegate_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        portMapView_.setItemDelegate(portMapDelegate_);
        portMapView_.resizeColumnsToContents();
#ifdef __AL_AWM_MODIFY__
        // comment by hthwang
        //    I should setup column size of PortMapView hear because of  upper line, portMapView_.resizeColumnsToContents();
        portMapView_.setColumnWidth(PortMapsColumns::LOGICAL_WIDTH, 80);
        portMapView_.setColumnWidth(PortMapsColumns::PHYSICAL_PORT, 300);
        portMapView_.setColumnWidth(PortMapsColumns::PHYSICAL_WIDTH, 80);
#endif
	    setupLayout();

        nameFilterEditor_->setToolTip(tr("Filter ports by name"));
        setTabOrder(nameFilterEditor_, &physicalPortView_);

        setupTypeFilter();
        addItemsToDirectionFilter();

        connectItems();

        nameFilterEditor_->setText(AwmProperties::Inst()->PROP_Get_BusIfPortMapFilterString());

        // Changed: 09.09.2026 — Shared Export.xlsx + Port_maps_<Bus> sheet for CompEditor Excel.
        const QString componentPath = libHandler_->getDirectoryPath(component_->getVlnv());
        portMapView_.SetDefaultExcelExportPath(componentPath + QStringLiteral("/Export.xlsx"));
        portMapView_.SetExcelSheetName(
            AL_UI_BASE::EditableTableView::SanitizeExcelSheetName(
                QStringLiteral("Port_maps_") + QString::fromStdString(busName_)));
        // Changed: 09.09.2026 — VLNV for shared Excel export success Metro Message.
        portMapView_.SetComponentVlnv(component_->getVlnv().toString());
        portMapView_.setAllowImportExport(true);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::setupTypeFilter()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::setupTypeFilter()
    {
        typeFilter_.addItem(PortTypes::WIRETYPE);
        typeFilter_.addItem(PortTypes::TRANSACTIONALTYPE);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::addItemsToDirectionFilter()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::addItemsToDirectionFilter()
    {
        QStringList directions;
        directions << "In" << "Out" << "InOut";

        directionFilter_.addItem("");
        directionFilter_.addItems(directions);

        for (int directionIndex = 0; directionIndex < directions.size(); directionIndex++)
        {
            QString portDirection = directions.at(directionIndex);
            QString iconPath = ":resources/Res/cross.png";

            if (portDirection.compare("In", Qt::CaseInsensitive) == 0)
            {
                iconPath = ":resources/Res/input.png";
            }
            else if (portDirection.compare("Out", Qt::CaseInsensitive) == 0)
            {
                iconPath = ":resources/Res/output.png";
            }
            else if (portDirection.compare("Inout", Qt::CaseInsensitive) == 0)
            {
                iconPath = ":resources/Res/inout.png";
            }

            QIcon directionIcon(iconPath);
            int itemIndex = directionFilter_.findText(portDirection);

            directionFilter_.setItemIcon(itemIndex, directionIcon);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::refresh()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::refresh()
    {
        setupAbstraction();

        busInterface_->setupSubInterfaces(busName_);

        physicalPortModel_.refresh();
        portMapModel_.refresh();

        physicalPortSorter_.onConnectionsReset();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::setAbstractionDefinitions()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::setAbstractionDefinitions()
    {
        QString currentAbstraction = abstractionSelector_->currentText();

        abstractionSelector_->clear();

        busInterface_->setupSubInterfaces(busName_);

        AL_KactusAPI::AbstractionTypeInterface* abstractionInterface = busInterface_->getAbstractionTypeInterface();
        int abstractionCount = abstractionInterface->itemCount();
        if (abstractionCount > 0)
        {
            int currentIndex = 0;
            for (int i = 0; i < abstractionCount; ++i)
            {
                if (abstractionInterface->hasAbstractionReference(i))
                {
                    QString abstractionReference =
                        QString::fromStdString(abstractionInterface->getIndexedAbstraction(i));

                    abstractionSelector_->addItem(abstractionReference);

                    if (!currentAbstraction.isEmpty() && abstractionReference == currentAbstraction)
                    {
                        currentIndex = i;
                    }
                }
            }

            if (abstractionCount > 0)
            {
                abstractionSelector_->setCurrentIndex(currentIndex);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::onAbstractionChanged()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::onAbstractionChanged()
    {
        setupAbstraction();

        refresh();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::setupAbstraction()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::setupAbstraction()
    {
        int currentAbstractionIndex = abstractionSelector_->currentIndex();
        setAbsType(currentAbstractionIndex);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::setAbsType()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::setAbsType(int const& abstractionIndex)
    {
        AL_KactusAPI::AbstractionTypeInterface* abstractionInterface = busInterface_->getAbstractionTypeInterface();
        General::InterfaceMode busMode = busInterface_->getMode(busName_);
        QString systemGroup = QString::fromStdString(busInterface_->getSystemGroup(busName_));

        if (busMode == General::MONITOR)
        {
            General::InterfaceMode monitorMode = busInterface_->getMonitorMode(busName_);
            if (monitorMode != General::INTERFACE_MODE_COUNT)
            {
                busMode = monitorMode;
                systemGroup = QString::fromStdString(busInterface_->getMonitorGroup(busName_));
            }
        }

        VLNV definitionVLNV;
        if (abstractionInterface->hasAbstractionReference(abstractionIndex))
        {
            definitionVLNV = *abstractionInterface->getAbstractionReference(abstractionIndex).data();
        }

        physicalPortSorter_.setNewAbstractionType(abstractionIndex);

        QSharedPointer<AL_IPXACTModels::Document const> absDefDocument = libHandler_->getModelReadOnly(definitionVLNV);
        if (absDefDocument && libHandler_->getDocumentType(definitionVLNV) == VLNV::ABSTRACTIONDEFINITION)
        {
            QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> abstractionDefinition =
                absDefDocument.dynamicCast<AL_IPXACTModels::AbstractionDefinition const>();

            AL_KactusAPI::PortMapInterface* portMapInterface = abstractionInterface->getPortMapInterface();
            // Changed: 29.10.2026 — Pass the library so Port Maps can resolve logical
            // ports inherited through abstraction extends.
            portMapInterface->setupAbstractionDefinition(abstractionDefinition, libHandler_);
            portMapInterface->setupPortMaps(abstractionInterface->getAbstraction(abstractionIndex));
            portMapInterface->setupBusMode(busMode);
            portMapInterface->setupSystemGroup(systemGroup);
            portMapInterface->setupPhysicalPorts(component_);

            portMapDelegate_->setBusMode(busMode);
            portMapDelegate_->setSystemGroup(systemGroup);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::setPhysicalPorts()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::setPhysicalPorts(QStringList const& ports)
    {
        QString filteredPorts = ports.join('|');

        nameFilterEditor_->setText(filteredPorts);

        refresh();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::setupLayout()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::setupLayout()
    {
        QFormLayout* filterLayout = new QFormLayout(this);
        filterLayout->addRow("Name:", nameFilterEditor_);
        filterLayout->addRow("Type:", &typeFilter_);
        filterLayout->addRow("Direction:", &directionFilter_);
        filterLayout->addRow("Hide connected:", &hideConnectedPortsBox_);

        QGroupBox* filterBox = new QGroupBox(tr("Physical port filters"), this);
        filterBox->setLayout(filterLayout);

        QGroupBox* autoconnectBox = new QGroupBox(tr("Auto connect options"), this);
        QGridLayout* functionLayout = new QGridLayout(autoconnectBox);
        functionLayout->addWidget(new QLabel(tr("Physical port prefix:"), this), 0, 0, 1, 1);
        functionLayout->addWidget(physicalPrefixEditor_, 0, 1, 1, 1);
        functionLayout->addWidget(&autoConnectButton_, 1, 1, 1, 1);

        QVBoxLayout* filterAndFunctionLayout = new QVBoxLayout();
        filterAndFunctionLayout->addWidget(filterBox);
        filterAndFunctionLayout->addWidget(autoconnectBox);

        QVBoxLayout* physicalPortLayout = new QVBoxLayout();
        physicalPortLayout->addWidget(&physicalPortView_);

        QGroupBox* physicalGroupBox = new QGroupBox(tr("Physical ports"), this);
        physicalGroupBox->setLayout(physicalPortLayout);

        QWidget* topWidget = new QWidget(this);
        QHBoxLayout* topLayout = new QHBoxLayout(topWidget);
        topLayout->addWidget(physicalGroupBox, 1);
        topLayout->addLayout(filterAndFunctionLayout);

        QLabel* abstractionLabel(new QLabel(tr("Abstraction definition: "), this));
        QHBoxLayout* abstractionLayout = new QHBoxLayout();
        abstractionLayout->addWidget(abstractionLabel, 0, Qt::AlignLeft);
        abstractionLayout->addWidget(abstractionSelector_, 0, Qt::AlignLeft);
        abstractionLayout->addStretch(5);

        QAction* requiredSignalsAction(new QAction("Required signals", this));
        QAction* optionalSignalsAction(new QAction("Optional signals", this));
        QAction* allSignalsAction(new QAction("All signals", this));

        connect(requiredSignalsAction, SIGNAL(triggered()),
            this, SLOT(onCreateRequiredSignals()), Qt::UniqueConnection);
        connect(optionalSignalsAction, SIGNAL(triggered()),
            this, SLOT(onCreateOptionalSignals()), Qt::UniqueConnection);
        connect(allSignalsAction, SIGNAL(triggered()), this, SLOT(onCreateAllSignals()), Qt::UniqueConnection);

        QMenu* addSignalMenu(new QMenu());
        addSignalMenu->addAction(allSignalsAction);
        addSignalMenu->addAction(requiredSignalsAction);
        addSignalMenu->addAction(optionalSignalsAction);

        QPushButton* addSignalButton(new QPushButton(QIcon(":/resources/Res/add.png"), "Add", this));
        addSignalButton->setMenu(addSignalMenu);

        QHBoxLayout* buttonLayout(new QHBoxLayout());
        buttonLayout->addWidget(addSignalButton);
        buttonLayout->addWidget(&removeAllMappingsButton_);
        buttonLayout->addStretch(10);

        QVBoxLayout* portMapsLayout = new QVBoxLayout();
        portMapsLayout->addLayout(buttonLayout, 0);
        portMapsLayout->addWidget(&portMapView_);

        QGroupBox* portMapsGroupBox = new QGroupBox(tr("Port Maps"), this);
        portMapsGroupBox->setLayout(portMapsLayout);

        QWidget* bottomWidget(new QWidget(this));
        QVBoxLayout* bottomLayout(new QVBoxLayout(bottomWidget));
        bottomLayout->addLayout(abstractionLayout);
        bottomLayout->addWidget(portMapsGroupBox);

        QVBoxLayout* masterLayout = new QVBoxLayout(this);

        QSplitter* splitter = new QSplitter(Qt::Vertical, this);    
        splitter->addWidget(topWidget);
        splitter->addWidget(bottomWidget);
        splitter->setStretchFactor(1, 1);

        masterLayout->addWidget(splitter);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::connectItems()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::connectItems()
    {
        // Connect signals from physical port filters.
        connect(nameFilterEditor_, SIGNAL(textChanged(const QString&)), 
            &physicalPortSorter_, SLOT(setFilterPortName(const QString&)), Qt::UniqueConnection);
        connect(nameFilterEditor_, SIGNAL(textChanged(const QString&)), 
            &physicalPortView_, SLOT(onFilterNameChanged(const QString&)), Qt::UniqueConnection);

        connect(&typeFilter_, SIGNAL(currentTextChanged(QString const&)),
            &physicalPortSorter_, SLOT(onChangeFilteredType(QString const&)), Qt::UniqueConnection);

        connect(&directionFilter_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onDirectionFilterChanged(QString const&)), Qt::UniqueConnection);

        connect(&portMapModel_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
        connect(&portMapModel_, SIGNAL(portConnected(QString const&)),
            this, SLOT(onPortConnected(QString const&)), Qt::UniqueConnection);
        connect(&portMapModel_, SIGNAL(portDisconnected(QString const&)),
            this, SLOT(onPortDisconnected(QString const&)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&portMapView_, &AL_UI_BASE::EditableTableView::signalAddItem, &portMapModel_, &PortMapModel::onAddPortMap, Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&portMapView_, &AL_UI_BASE::EditableTableView::signalRemoveItem, &portMapModel_, &PortMapModel::onRemovePortMap, Qt::UniqueConnection);
        // Changed: 10.09.2026 — Bulk Remove all rows / Import clear via existing remove-all slot.
        // Changed: 10.09.2026 — Functor connect so moc inheritance cannot miss the slot.
        connect(&portMapView_, &AL_UI_BASE::EditableTableView::removeAllItems,
            &portMapModel_, &PortMapModel::onRemoveAllPortMappings, Qt::UniqueConnection);

        connect(&hideConnectedPortsBox_, SIGNAL(toggled(bool)),
            &physicalPortSorter_, SLOT(setFilterHideConnected(bool)), Qt::UniqueConnection);

        connect(&removeAllMappingsButton_, SIGNAL(clicked(bool)),
            &portMapModel_, SLOT(onRemoveAllPortMappings()), Qt::UniqueConnection);

        connect(physicalPrefixEditor_, SIGNAL(textChanged(QString const&)), 
            &autoConnector_, SLOT(setPrefix(QString const&)), Qt::UniqueConnection);
        connect(&autoConnectButton_, SIGNAL(clicked()), &autoConnector_, SLOT(onAutoConnect()), Qt::UniqueConnection);

        connect(&autoConnector_, SIGNAL(portMapsAutoConnected(QVector<QString>)),
            &portMapModel_, SLOT(onAddAutoConnectedPortMaps(QVector<QString>)), Qt::UniqueConnection);
        connect(&portMapView_, SIGNAL(autoConnecteLogicalSignals(QStringList const&)),
            &autoConnector_, SLOT(onAutoConnectLogicalSignals(QStringList const&)), Qt::UniqueConnection);

        connect(abstractionSelector_, SIGNAL(currentIndexChanged(int)),
            this, SLOT(onAbstractionChanged()), Qt::UniqueConnection);

        connect(&portMapView_, SIGNAL(createAllSignals()), this, SLOT(onCreateAllSignals()), Qt::UniqueConnection);
        connect(&portMapView_, SIGNAL(createRequiredSignals()),
            this, SLOT(onCreateRequiredSignals()), Qt::UniqueConnection);
        connect(&portMapView_, SIGNAL(createOptionalSignals()),
            this, SLOT(onCreateOptionalSignals()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::onPortConnected()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::onPortConnected(QString const& portName)
    {
        physicalPortSorter_.onPortConnected(portName);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::onPortDisconnected()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::onPortDisconnected(QString const& portName)
    {
    /*
        foreach (QSharedPointer<AL_IPXACTModels::BusInterface> busInterface, *component_->getBusInterfaces())
        {
            foreach (QSharedPointer<AL_IPXACTModels::PortMap> interfacePortMap, *busInterface->getAllPortMaps())
            {
                if (interfacePortMap->getPhysicalPort())
                {
                    if (interfacePortMap->getPhysicalPort()->name_ == portName)
                    {
                        return;
                    }
                }
            }
        }
    */

        physicalPortSorter_.onPortDisconnected(portName);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::onDirectionFilterChanged()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::onDirectionFilterChanged(QString const& newDirection)
    {
        if (newDirection.compare("In", Qt::CaseInsensitive) == 0)
        {
            physicalPortSorter_.setFilterInDirection(true);
            physicalPortSorter_.setFilterOutDirection(false);
        }
        else if (newDirection.compare("Out", Qt::CaseInsensitive) == 0)
        {
            physicalPortSorter_.setFilterInDirection(false);
            physicalPortSorter_.setFilterOutDirection(true);
        }
        else if (newDirection.compare("InOut", Qt::CaseInsensitive) == 0)
        {
            physicalPortSorter_.setFilterInDirection(true);
            physicalPortSorter_.setFilterOutDirection(true);
        }
        else
        {
            physicalPortSorter_.setFilterInDirection(false);
            physicalPortSorter_.setFilterOutDirection(false);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusIfPortmapTab::focusInEvent()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::showEvent(QShowEvent* event)
    {
        QWidget::showEvent(event);
        emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/portmaps.html");
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::changeBusName()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::changeBusName(std::string const& newName)
    {
        busName_ = newName;
        // Changed: 09.09.2026 — Keep Port_maps_<Bus> sheet name in sync when the bus IF is renamed.
        portMapView_.SetExcelSheetName(
            AL_UI_BASE::EditableTableView::SanitizeExcelSheetName(
                QStringLiteral("Port_maps_") + QString::fromStdString(busName_)));
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::onCreateRequiredSignals()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::onCreateRequiredSignals()
    {
        AL_KactusAPI::AbstractionTypeInterface* absType = busInterface_->getAbstractionTypeInterface();
        if (absType)
        {
            AL_KactusAPI::PortMapInterface* portMapInterface = absType->getPortMapInterface();
            if (portMapInterface)
            {
                portMapInterface->createRequiredSignals();
                portMapModel_.reset();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::onCreateOptionalSignals()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::onCreateOptionalSignals()
    {
        AL_KactusAPI::AbstractionTypeInterface* absType = busInterface_->getAbstractionTypeInterface();
        if (absType)
        {
            AL_KactusAPI::PortMapInterface* portMapInterface = absType->getPortMapInterface();
            if (portMapInterface)
            {
                portMapInterface->createOptionalSignals();
                portMapModel_.reset();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePortMapTab::onCreateAllSignals()
    //-----------------------------------------------------------------------------
    void BusInterfacePortMapTab::onCreateAllSignals()
    {
        AL_KactusAPI::AbstractionTypeInterface* absType = busInterface_->getAbstractionTypeInterface();
        if (absType)
        {
            AL_KactusAPI::PortMapInterface* portMapInterface = absType->getPortMapInterface();
            if (portMapInterface)
            {
                portMapInterface->createAllSignals();
                portMapModel_.reset();
            }
        }
    }

#ifdef __AL_AWM_MODIFY__
    QString BusInterfacePortMapTab::CurrentAbstractionReference() const
    {
        return abstractionSelector_->currentText();
    }

    AL_KactusAPI::PortMapInterface* BusInterfacePortMapTab::ActivePortMapInterface() const
    {
        AL_KactusAPI::AbstractionTypeInterface* abstractionInterface = busInterface_->getAbstractionTypeInterface();
        if (!abstractionInterface) {
            return nullptr;
        }

        return abstractionInterface->getPortMapInterface();
    }

    void BusInterfacePortMapTab::SelectAbstractionReference(QString const& absVlnvStr)
    {
        if (absVlnvStr.isEmpty()) {
            return;
        }

        for (int i = 0; i < abstractionSelector_->count(); ++i) {
            if (abstractionSelector_->itemText(i) == absVlnvStr) {
                abstractionSelector_->setCurrentIndex(i);
                onAbstractionChanged();
                return;
            }
        }
    }

    void BusInterfacePortMapTab::FocusLogicalPort(QString const& logicalPortName)
    {
        if (logicalPortName.isEmpty()) {
            return;
        }

        QAbstractItemModel* model = portMapView_.model();
        if (!model) {
            return;
        }

        for (int row = 0; row < model->rowCount(); ++row) {
            const QModelIndex index = model->index(row, PortMapsColumns::LOGICAL_PORT);
            if (index.data(Qt::DisplayRole).toString() == logicalPortName) {
                portMapView_.setCurrentIndex(index);
                portMapView_.scrollTo(index, QAbstractItemView::PositionAtCenter);
                return;
            }
        }
    }
#endif

}; // end of 'namespace AL_UI'