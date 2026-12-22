//-----------------------------------------------------------------------------
// File: InterfaceEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 10.10.2011
//
// Description:
// Editor to display/edit the details of a bus/api/com interface.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include "InterfaceEditor.h"




















#include <UI/Common/IEditProvider.h>

#include <UI/Common/graphicsItems/ComponentItem.h>

#include <UI/Common/InterfaceEditor/InterfacePortMapColumns.h>
#include <UI/Common/InterfaceEditor/InterfacePortMapDelegate.h>
#include <UI/Common/InterfaceEditor/InterfacePortMapModel.h>

#include <UI/HWDesign/HWChangeCommands.h>
#include <UI/HWDesign/HWConnectionEndpoint.h>

#include <UI/Views/EditableTableView/EditableTableView.h>

#include <AL_Comm/Utils/String/Filter.h>
#include <AL_Theme/Widgets/MetroFilterBar.h>



namespace AL_UI
{
    namespace
    {
        enum INTERFACE_TYPE {
            BUS = 0,
            COM,
            API,
            NO_TYPE
        };

        // Port-map proxy that sorts and hides rows by the name filter bar.
        // Added: 17.12.2026
        class InterfacePortMapNameFilter : public QSortFilterProxyModel
        {
        public:
            explicit InterfacePortMapNameFilter(QObject* parent = nullptr);

            /*!
             * Store the group and wildcard, then refresh visible port-map rows.
             * Changed: 17.12.2026 — filterGroup selects Logical Port or Physical Port.
             * Added: 17.12.2026
             *
             * Empty text and "*" show every row. Logical Port matches the logical
             * name. Physical Port matches the physical name.
             *
             * @param [in] filterGroup  Selected combo text.
             * @param [in] filterString Text sent from the Port maps filter bar.
             */
            void SetNameFilter(QString const& filterGroup, QString const& filterString);

        protected:
            bool filterAcceptsRow(int sourceRow, QModelIndex const& sourceParent) const override;

        private:
            //! Selected group. "Physical Port" uses the physical name. Added: 17.12.2026
            QString _FilterGroup;
            //! Wildcard from the Port maps filter bar. Empty shows every row. Added: 17.12.2026
            QString _NameFilter;
        };

        //-----
        // Function: InterfacePortMapNameFilter::InterfacePortMapNameFilter()
        // Date: 17.12.2026
        // Sort proxy used by the Interface Editor port-map table.
        //-----
        InterfacePortMapNameFilter::InterfacePortMapNameFilter(QObject* parent)
            : QSortFilterProxyModel(parent)
        {
        }

        //-----
        // Function: InterfacePortMapNameFilter::SetNameFilter()
        // Changed: 17.12.2026 — Remember the selected group and rebuild visible rows.
        //-----
        //-----
        // Function: InterfacePortMapNameFilter::SetNameFilter()
        // Date: 17.12.2026
        // Keep the sent wildcard and rebuild the visible port-map rows.
        //-----
        void InterfacePortMapNameFilter::SetNameFilter(QString const& filterGroup, QString const& filterString)
        {
            _FilterGroup = filterGroup;
            _NameFilter = filterString;
            invalidateFilter();
        }

        //-----
        // Function: InterfacePortMapNameFilter::filterAcceptsRow()
        // Changed: 17.12.2026 — Match only the column named by the selected group.
        //-----
        //-----
        // Function: InterfacePortMapNameFilter::filterAcceptsRow()
        // Date: 17.12.2026
        // Accept a row when the logical name or the physical name matches.
        //-----
        bool InterfacePortMapNameFilter::filterAcceptsRow(int sourceRow, QModelIndex const& sourceParent) const
        {
            if (_NameFilter.isEmpty())
            {
                return true;
            }

            QAbstractItemModel* model = sourceModel();
            if (model == nullptr)
            {
                return true;
            }

            // Logical and physical names are the two port-map name columns. Added: 17.12.2026
            QString const logicalName = model->index(
                sourceRow, InterfacePortMapColumns::INTERFACE_LOGICAL_NAME, sourceParent).data(Qt::DisplayRole).toString();
            QString const physicalName = model->index(
                sourceRow, InterfacePortMapColumns::INTERFACE_PHYSICAL_NAME, sourceParent).data(Qt::DisplayRole).toString();

            // Changed: 17.12.2026 — Physical Port matches the physical name. Any other group matches the logical name.
            if (_FilterGroup == QStringLiteral("Physical Port"))
            {
                return AL_Comm::Utils::String::Filter::IsAvail(_NameFilter, physicalName);
            }
            else
            {
                return AL_Comm::Utils::String::Filter::IsAvail(_NameFilter, logicalName);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: interfaceeditor::InterfaceEditor()
    //-----------------------------------------------------------------------------
    InterfaceEditor::InterfaceEditor(QWidget* parent, AL_KactusAPI::LibraryInterface* handler) :
        QStackedWidget(parent),
        activeTopView_(),
        library_(handler),
        busType_(this, VLNV(), true),
        absType_(this, VLNV(), true),
        busNameEditor_(this),
        modeSelector_(this),
        portMapsView_(this),
        portMapsModel_(new InterfacePortMapModel(handler, this)),
        busDescriptionEditor_(this),
        comType_(this, VLNV(), true),
        comNameEditor_(this),
        transferTypeCombo_(this),
        comDirectionCombo_(this),
        comDescriptionEditor_(this),
        apiType_(this, VLNV(), true),
        apiNameEditor_(this),
        dependencyDirCombo_(this),
        apiDescriptionEditor_(this),
        propertyValueEditor_(this),
        interface_(0),
        containingDesign_(),
        containingConfiguration_(),
        editProvider_()
    {
        Q_ASSERT(parent);
        Q_ASSERT(handler);

        setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);

        setupBusEditor();
        setupComEditor();
        setupApiEditor();
        insertWidget(NO_TYPE, new QWidget(this));

        clear();
    }

    //-----------------------------------------------------------------------------
    // Function: interfaceeditor::setInterface()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::setInterface(ConnectionEndpoint* interface, QSharedPointer<AL_IPXACTModels::Design> containingDesign,
        QSharedPointer<AL_IPXACTModels::DesignConfiguration> configuration, QString const& activeTopView,
        QSharedPointer<IEditProvider> editProvider, bool locked)
    {
        Q_ASSERT(interface);

        //parentWidget()->raise();

        // disconnect the previous interface
        if (interface_)
        {
            disconnect(interface_, SIGNAL(destroyed(ConnectionEndpoint*)), this, SLOT(clear()));
            disconnect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()));
        }

        activeTopView_ = activeTopView;
        interface_ = interface;
        containingDesign_ = containingDesign;
        containingConfiguration_ = configuration;
        editProvider_ = editProvider;
        locked_ = locked;

        // Fill the rest of the editors based on the interface type.
        if (interface_->isBus())
        {
            disconnect(&modeSelector_, SIGNAL(currentTextChanged(QString const&)), this, SLOT(onInterfaceModeChanged(QString const&)));
            modeSelector_.clear();

            // ===============================================================================================
            // NOTE : Below one is revisioned code on Dev git.
            //        Some functions might have error.
            // ===============================================================================================
            //// set the possible modes to the mode editor
            //if (containingDesign->getRevision() == Document::Revision::Std22)
            //{
            //    modeSelector_.addItems(General::INTERFACE_MODES_2022.values());
            //}
            //else
            //{
            //    modeSelector_.addItems(General::INTERFACE_MODES.values());
            //}

            // ===============================================================================================
            // NOTE : Below one is substitute of upper code.
            //        Some functions might have error.
            // ===============================================================================================
            for (int i = 0; i<General::INTERFACE_MODE_NAMES->size(); i++)
            {
                modeSelector_.addItem(General::INTERFACE_MODE_NAMES[i]);
            }

            connect(&modeSelector_, SIGNAL(currentTextChanged(QString const&)), this, SLOT(onInterfaceModeChanged(QString const&)), Qt::UniqueConnection);

            setBusInterface();
        }
        else if (interface_->isApi())
        {
            setApiInterface();
        }
        else if (interface_->isCom())
        {
            setComInterface();
        }
        else
        {
            setCurrentIndex(NO_TYPE);
        }

        connect(interface_, SIGNAL(destroyed(ConnectionEndpoint*)), this, SLOT(clear()), Qt::UniqueConnection);
        connect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()), Qt::UniqueConnection);

        bool editingEnabled = !locked_ && (interface_->isTemporary() || !interface_->isTypeLocked());

        busNameEditor_.setEnabled(editingEnabled);
        busDescriptionEditor_.setReadOnly(!editingEnabled);
        modeSelector_.setEnabled(editingEnabled);
        portMapsModel_->setLock(locked_);

        apiNameEditor_.setEnabled(editingEnabled);
        dependencyDirCombo_.setEnabled(editingEnabled);
        transferTypeCombo_.setEnabled(editingEnabled);
        apiDescriptionEditor_.setReadOnly(!editingEnabled);

        comNameEditor_.setEnabled(editingEnabled);
        comDirectionCombo_.setEnabled(editingEnabled);
        comDescriptionEditor_.setReadOnly(!editingEnabled);
        propertyValueEditor_.setLock(locked_);

        parentWidget()->setMaximumHeight(QWIDGETSIZE_MAX);
    }

    //-----------------------------------------------------------------------------
    // Function: interfaceeditor::refresh()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::refresh()
    {
        Q_ASSERT(interface_);
        setInterface(interface_, containingDesign_, containingConfiguration_, activeTopView_, editProvider_, locked_);
    }

    //-----------------------------------------------------------------------------
    // Function: interfaceeditor::clear()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::clear()
    {
        if (interface_)
        {
            disconnect(interface_, SIGNAL(destroyed(ConnectionEndpoint*)), this, SLOT(clear()));
            disconnect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()));

            interface_ = 0;
            editProvider_.clear();
        }

        setCurrentIndex(NO_TYPE);

        parentWidget()->setMaximumHeight(20);
    }

    //-----------------------------------------------------------------------------
    // Function: interfaceeditor::onInterfaceModeChanged()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::onInterfaceModeChanged(QString const& newMode)
    {
        Q_ASSERT(interface_);

        disconnect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()));

        QSharedPointer<QUndoCommand> cmd(new EndpointChangeCommand(static_cast<HWConnectionEndpoint*>(interface_),
            General::str2Interfacemode(newMode, General::INTERFACE_MODE_COUNT)));

        editProvider_->addCommand(cmd);
        cmd->redo();

        connect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: interfaceeditor::onInterfaceNameChanged()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::onInterfaceNameChanged(QString const& newName)
    {
        Q_ASSERT(interface_);

        disconnect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()));

        QSharedPointer<QUndoCommand> cmd(new EndpointNameChangeCommand(interface_, newName, getDesignInterfaces()));
        editProvider_->addCommand(cmd);
        cmd->redo();

        connect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: interfaceeditor::onDescriptionChanged()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::onDescriptionChanged()
    {
        Q_ASSERT(interface_);

        QString interfaceDescription;
        if (interface_->isBus())
        {
            interfaceDescription = busDescriptionEditor_.toPlainText();
        }
        else if (interface_->isCom())
        {
            interfaceDescription = comDescriptionEditor_.toPlainText();
        }
        else if (interface_->isApi())
        {
            interfaceDescription = apiDescriptionEditor_.toPlainText();
        }

        disconnect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()));

        QSharedPointer<QUndoCommand> cmd(new EndpointDescChangeCommand(interface_, interfaceDescription));
        editProvider_->addCommand(cmd);
        cmd->redo();

        connect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceEditor::onDependencyDirectionChanged()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::onDependencyDirectionChanged(QString const& newDir)
    {
        disconnect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()));

        QSharedPointer<QUndoCommand> cmd(new EndpointDependencyDirectionChangeCommand(interface_,
            AL_IPXACTModels::str2DependencyDirection(newDir, AL_IPXACTModels::DEPENDENCY_PROVIDER)));

        editProvider_->addCommand(cmd);
        cmd->redo();

        connect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceEditor::onComDirectionChanged()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::onComDirectionChanged(QString const& newDir)
    {
        disconnect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()));

        QSharedPointer<QUndoCommand> cmd(new EndpointComDirectionChangeCommand(interface_,
            AL_IPXACTModels::DirectionTypes::str2Direction(newDir, AL_IPXACTModels::DirectionTypes::IN)));

        editProvider_->addCommand(cmd);
        cmd->redo();

        connect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceEditor::onComTransferTypeChanged()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::onComTransferTypeChanged(QString const& newTransferType)
    {
        disconnect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()));

        QSharedPointer<QUndoCommand> cmd(new EndpointTransferTypeChangeCommand(interface_, newTransferType));
        editProvider_->addCommand(cmd);
        cmd->redo();

        connect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceEditor::onComPropertyValuesChanged()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::onComPropertyValuesChanged()
    {
        disconnect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()));

        QSharedPointer<QUndoCommand> cmd(new EndpointPropertyValuesChangeCommand(interface_,
            propertyValueEditor_.getData()));
        editProvider_->addCommand(cmd);
        cmd->redo();

        connect(interface_, SIGNAL(contentChanged()), this, SLOT(refresh()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceEditor::setBusInterface()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::setBusInterface()
    {
        Q_ASSERT(interface_->getBusInterface());

        busType_.setVLNV(interface_->getBusInterface()->getBusType());

        setNameAndDescription(&busNameEditor_, &busDescriptionEditor_);

        QString activeView = activeTopView_;
        if (interface_->encompassingComp() && containingConfiguration_)
        {
            activeView = containingConfiguration_->getActiveView(interface_->encompassingComp()->name());
        }

        VLNV absVLNV;
        if (interface_->getBusInterface() && interface_->getBusInterface()->getAbstractionContainingView(activeView))
        {
            QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction =
                interface_->getBusInterface()->getAbstractionContainingView(activeView);
            absVLNV = *abstraction->getAbstractionRef().data();
        }

        absType_.setVLNV(absVLNV);

        // Set selection for mode editor, signal must be disconnected when mode is set to avoid loops.
        disconnect(&modeSelector_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onInterfaceModeChanged(QString const&)));

        int index = modeSelector_.findText(General::interfaceMode2Str(interface_->getBusInterface()->getInterfaceMode()));
        modeSelector_.setCurrentIndex(index);

        connect(&modeSelector_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onInterfaceModeChanged(QString const&)), Qt::UniqueConnection);

        portMapsModel_->setInterfaceData(interface_, activeView, getActiveInterfaces());

        setCurrentIndex(BUS);
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceEditor::setNameAndDescription()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::setNameAndDescription(QLineEdit* nameEditor, QPlainTextEdit* descriptionEditor)
    {
        // Set text for the name editor, signal must be disconnected when name is set to avoid loops.
        disconnect(nameEditor, SIGNAL(textEdited(QString const&)), this, SLOT(onInterfaceNameChanged(QString const&)));
        nameEditor->setText(interface_->name());
        connect(nameEditor, SIGNAL(textEdited(QString const&)), this, SLOT(onInterfaceNameChanged(QString const&)),
            Qt::UniqueConnection);

        disconnect(descriptionEditor, SIGNAL(textChanged()), this, SLOT(onDescriptionChanged()));
        descriptionEditor->setPlainText(interface_->description());
        connect(descriptionEditor, SIGNAL(textChanged()), this, SLOT(onDescriptionChanged()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: interfaceeditor::getActiveInterfaces()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<AL_IPXACTModels::ActiveInterface> > InterfaceEditor::getActiveInterfaces() const
    {
        if (interface_->encompassingComp() == 0)
        {
            return QList<QSharedPointer<AL_IPXACTModels::ActiveInterface> >();
        }

        QList<QSharedPointer<AL_IPXACTModels::ActiveInterface> > endPointInterfaces;

        for (QSharedPointer<AL_IPXACTModels::Interconnection> connection : *containingDesign_->getInterconnections())
        {
            QSharedPointer<AL_IPXACTModels::ActiveInterface> startInterface = connection->getStartInterface();

            if (activeInterfaceReferencesBusInterface(startInterface))
            {
                endPointInterfaces.append(startInterface);
            }

            for (QSharedPointer<AL_IPXACTModels::ActiveInterface> currentInterface : *connection->getActiveInterfaces())
            {
                if (activeInterfaceReferencesBusInterface(currentInterface))
                {
                    endPointInterfaces.append(currentInterface);
                }
            }
        }

        return endPointInterfaces;
    }

    //-----------------------------------------------------------------------------
    // Function: interfaceeditor::activeInterfaceReferencesBusInterface()
    //-----------------------------------------------------------------------------
    bool InterfaceEditor::activeInterfaceReferencesBusInterface(QSharedPointer<AL_IPXACTModels::ActiveInterface> currentInterface) const
    {
        return currentInterface->getComponentReference().compare(interface_->encompassingComp()->name()) == 0 &&
            currentInterface->getBusReference().compare(interface_->name()) == 0;
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceEditor::getDesignInterfaces()
    //-----------------------------------------------------------------------------
    QList<QSharedPointer<AL_IPXACTModels::HierInterface> > InterfaceEditor::getDesignInterfaces() const
    {
        QList<QSharedPointer<AL_IPXACTModels::HierInterface> > interfaces;

        if (interface_->isHierarchical())
        {
            for (QSharedPointer<AL_IPXACTModels::Interconnection> connection : *containingDesign_->getInterconnections())
            {
                QSharedPointer<AL_IPXACTModels::ActiveInterface> startInterface = connection->getStartInterface();

                for (QSharedPointer<AL_IPXACTModels::HierInterface> currentHierInterface : *connection->getHierInterfaces())
                {
                    if (currentHierInterface->getBusReference().compare(interface_->name()) == 0)
                    {
                        interfaces.append(currentHierInterface);
                    }
                }
            }
        }
        else
        {
            for (QSharedPointer<AL_IPXACTModels::ActiveInterface> activeInteface : getActiveInterfaces())
            {
                interfaces.append(activeInteface);
            }
        }

        return interfaces;
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceEditor::setComInterface()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::setComInterface()
    {
        Q_ASSERT(interface_->getComInterface());

        VLNV comType = interface_->getComInterface()->getComType();

        comType_.setVLNV(comType);

        // set text for the name editor, signal must be disconnected when name is set to avoid loops 
        setNameAndDescription(&comNameEditor_, &comDescriptionEditor_);

        // Fill in the possible values of the data type.
        disconnect(&transferTypeCombo_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onComTransferTypeChanged(QString const&)));

        transferTypeCombo_.clear();
        transferTypeCombo_.addItem("");

        QSharedPointer<AL_IPXACTModels::ComDefinition const> comDefinition;
        //QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComDefinition const>>> comDefinition;
        if (comType.isValid())
        {
            comDefinition = library_->getModelReadOnly(comType).dynamicCast<AL_IPXACTModels::ComDefinition const>();
        }

        if (comDefinition != 0)
        {
            transferTypeCombo_.addItems(*comDefinition->getTransferTypes());
            transferTypeCombo_.setCurrentIndex(transferTypeCombo_.findText(interface_->getComInterface()->getTransferType()));
        }

        connect(&transferTypeCombo_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onComTransferTypeChanged(QString const&)), Qt::UniqueConnection);

        // Set selection for COM direction.
        disconnect(&comDirectionCombo_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onComDirectionChanged(QString const&)));

        comDirectionCombo_.setCurrentIndex(comDirectionCombo_.findText(AL_IPXACTModels::DirectionTypes::direction2Str(
            interface_->getComInterface()->getDirection())));

        connect(&comDirectionCombo_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onComDirectionChanged(QString const&)), Qt::UniqueConnection);

        // Set property values and try to read the allowed properties from the COM definition if valid.
        disconnect(&propertyValueEditor_, SIGNAL(contentChanged()), this, SLOT(onComPropertyValuesChanged()));

        propertyValueEditor_.setData(interface_->getComInterface()->getPropertyValues());

        if (comDefinition != 0)
        {
            propertyValueEditor_.setAllowedProperties(*comDefinition->getProperties());
        }

        connect(&propertyValueEditor_, SIGNAL(contentChanged()),
            this, SLOT(onComPropertyValuesChanged()), Qt::UniqueConnection);

        setCurrentIndex(COM);
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceEditor::setApiInterface()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::setApiInterface()
    {
        Q_ASSERT(interface_->getApiInterface());

        apiType_.setVLNV(interface_->getApiInterface()->getApiType());

        setNameAndDescription(&apiNameEditor_, &apiDescriptionEditor_);

        disconnect(&dependencyDirCombo_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onDependencyDirectionChanged(QString const&)));

        dependencyDirCombo_.setCurrentIndex(dependencyDirCombo_.findText(
            dependencyDirection2Str(interface_->getApiInterface()->getDependencyDirection())));

        connect(&dependencyDirCombo_, SIGNAL(currentTextChanged(QString const&)),
            this, SLOT(onDependencyDirectionChanged(QString const&)), Qt::UniqueConnection);

        setCurrentIndex(API);
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceEditor::setupBusEditor()
    // Changed: 22.12.2026 — Put Bus interface name and Port maps in a vertical
    // splitter so the boundary can be dragged. Description can shrink so the
    // name group can give height to Port maps.
    //-----------------------------------------------------------------------------
    void InterfaceEditor::setupBusEditor()
    {
        busNameEditor_.setValidator(new AL_KactusAPI::Validator::NameValidator(&busNameEditor_));

        busType_.setTitle(tr("Bus type VLNV"));
        busType_.setFlat(true);

        absType_.setTitle(tr("Abstraction type VLNV"));
        absType_.setFlat(true);

        portMapsView_.setSortingEnabled(true);
        portMapsView_.setSelectionMode(QAbstractItemView::SingleSelection);
        portMapsView_.verticalHeader()->hide();

        portMapsView_.resizeColumnsToContents();

        portMapsView_.setContextMenuPolicy(Qt::NoContextMenu);
        portMapsView_.setAlternatingRowColors(false);
        portMapsView_.horizontalHeader()->setStretchLastSection(true);

        portMapsView_.setItemDelegate(new InterfacePortMapDelegate(this));

        // Changed: 17.12.2026 — Name filter proxy so the Port maps bar can hide rows.
        InterfacePortMapNameFilter* sortProxy = new InterfacePortMapNameFilter(this);
        sortProxy->setSourceModel(portMapsModel_);
        portMapsView_.setModel(sortProxy);

        connect(portMapsModel_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);

        portMapsView_.setColumnHidden(InterfacePortMapColumns::INTERFACE_PROPERTY, true);

        QGroupBox* nameAndModeGroup = new QGroupBox(tr("Bus interface name"), this);
        nameAndModeGroup->setFlat(true);
        // Added: 22.12.2026 — Let the splitter resize the name group.
        nameAndModeGroup->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        // Changed: 22.12.2026 — Lower the Description minimum so dragging the
        // splitter up can shrink this group. Name and Interface mode stay visible.
        busDescriptionEditor_.setMinimumHeight(24);
        busDescriptionEditor_.setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        QFormLayout* nameLayout = new QFormLayout(nameAndModeGroup);
        nameLayout->addRow(tr("Name:"), &busNameEditor_);
        nameLayout->addRow(tr("Interface mode:"), &modeSelector_);
        nameLayout->addRow(tr("Description:"), &busDescriptionEditor_);

        QGroupBox* portMapGroup = new QGroupBox(tr("Port maps"), this);
        portMapGroup->setFlat(true);
        // Added: 22.12.2026 — Let the splitter give leftover height to Port maps.
        portMapGroup->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        QVBoxLayout* portMapLayout = new QVBoxLayout(portMapGroup);
        portMapLayout->addWidget(&portMapsView_, 1);

        // Changed: 17.12.2026 — Group combo chooses Logical Port or Physical Port.
        QStringList filterGroups;
        filterGroups << QStringLiteral("Logical Port") << QStringLiteral("Physical Port");
        MetroFilterBar* nameFilterBar = new MetroFilterBar(filterGroups, portMapGroup);
        portMapLayout->addWidget(nameFilterBar, 0);
        connect(nameFilterBar, &MetroFilterBar::signalFilterStringSent,
            sortProxy, [sortProxy](QString const& filterGroup, QString const& filterText)
            {
                sortProxy->SetNameFilter(filterGroup, filterText);
            });

        QWidget* busTypeEditor(new QWidget(this));
        QVBoxLayout* busLayout(new QVBoxLayout(busTypeEditor));
        busLayout->addWidget(&busType_);
        busLayout->addWidget(&absType_);

        // Added: 22.12.2026 — Drag the handle between Bus interface name and
        // Port maps. Up shrinks the name group and grows Port maps.
        QSplitter* nameAndPortMapSplitter = new QSplitter(Qt::Vertical, busTypeEditor);
        nameAndPortMapSplitter->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        nameAndPortMapSplitter->setChildrenCollapsible(false);
        nameAndPortMapSplitter->addWidget(nameAndModeGroup);
        nameAndPortMapSplitter->addWidget(portMapGroup);
        nameAndPortMapSplitter->setStretchFactor(0, 0);
        nameAndPortMapSplitter->setStretchFactor(1, 1);
        nameAndPortMapSplitter->setHandleWidth(10);

        QSplitterHandle* splitterHandle = nameAndPortMapSplitter->handle(1);
        QVBoxLayout* handleLayout = new QVBoxLayout(splitterHandle);
        handleLayout->setSpacing(0);
        handleLayout->setContentsMargins(0, 0, 0, 0);
        QFrame* handleLine = new QFrame(splitterHandle);
        handleLine->setLineWidth(2);
        handleLine->setMidLineWidth(2);
        handleLine->setFrameShape(QFrame::HLine);
        handleLine->setFrameShadow(QFrame::Sunken);
        handleLayout->addWidget(handleLine);

        busLayout->addWidget(nameAndPortMapSplitter, 1);

        insertWidget(BUS, busTypeEditor);
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceEditor::setupComEditor()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::setupComEditor()
    {
        comType_.setTitle(tr("COM type VLNV"));
        comType_.setFlat(true);

        comNameEditor_.setValidator(new AL_KactusAPI::Validator::NameValidator(&comNameEditor_));

        comDirectionCombo_.addItem("in");
        comDirectionCombo_.addItem("out");
        comDirectionCombo_.addItem("inout");

        QGroupBox* nameAndTypeGroup = new QGroupBox(tr("COM interface name"), this);
        nameAndTypeGroup->setFlat(true);

        QFormLayout* nameLayout = new QFormLayout(nameAndTypeGroup);
        nameLayout->addRow(tr("Name:"), &comNameEditor_);
        nameLayout->addRow(tr("Transfer type:"), &transferTypeCombo_);
        nameLayout->addRow(tr("Direction:"), &comDirectionCombo_);
        nameLayout->addRow(tr("Description:"), &comDescriptionEditor_);

        QWidget* comTypeEditor = new QWidget(this);
        QVBoxLayout* comLayout = new QVBoxLayout(comTypeEditor);
        comLayout->addWidget(&comType_);
        comLayout->addWidget(nameAndTypeGroup);
        comLayout->addWidget(&propertyValueEditor_, 1);

        insertWidget(COM, comTypeEditor);
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceEditor::setupApiEditor()
    //-----------------------------------------------------------------------------
    void InterfaceEditor::setupApiEditor()
    {
        apiType_.setTitle(tr("API type VLNV"));
        apiType_.setFlat(true);

        apiNameEditor_.setValidator(new AL_KactusAPI::Validator::NameValidator(&apiNameEditor_));

        dependencyDirCombo_.addItem("requester");
        dependencyDirCombo_.addItem("provider");

        QGroupBox* nameAndDirectionGroup = new QGroupBox(tr("API interface name"), this);
        nameAndDirectionGroup->setFlat(true);

        QFormLayout* nameLayout = new QFormLayout(nameAndDirectionGroup);
        nameLayout->addRow(tr("Name:"), &apiNameEditor_);
        nameLayout->addRow(tr("Dependency direction:"), &dependencyDirCombo_);
        nameLayout->addRow(tr("Description:"), &apiDescriptionEditor_);

        QWidget* apiTypeEditor = new QWidget(this);
        QVBoxLayout* apiLayout = new QVBoxLayout(apiTypeEditor);
        apiLayout->addWidget(&apiType_);
        apiLayout->addWidget(nameAndDirectionGroup);

        insertWidget(API, apiTypeEditor);
    }
};