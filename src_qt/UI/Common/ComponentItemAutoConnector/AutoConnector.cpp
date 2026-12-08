//-----------------------------------------------------------------------------
// File: AutoConnector.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 12.02.2019
//
// Description:
// Automatically connects items of two component items.
//-----------------------------------------------------------------------------

#include <UI/BuildOptions.h>

#include <UI/Common/ComponentItemAutoConnector/AutoConnector.h>

#include <UI/Common/ComponentItemAutoConnector/AutoConnectorConnectionDelegate.h>
#include <UI/Common/ComponentItemAutoConnector/AutoConnectorConnectionTable.h>
#include <UI/Common/ComponentItemAutoConnector/AutoConnectorListFilter.h>
#include <UI/Common/ComponentItemAutoConnector/ListFiller.h>
#include <UI/Common/ComponentItemAutoConnector/TableAutoConnector.h>

#include <UI/Common/graphicsItems/ComponentItem.h>

#include <UI_View/Common/AutoConnectorItemFilterBar.h>



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: AutoConnector::AutoConnector()
    //-----------------------------------------------------------------------------
    AutoConnector::AutoConnector(ComponentItemAutoConnector::AutoContainer const& firstComponentContainer,
        ComponentItemAutoConnector::AutoContainer const& secondComponentContainer,
        ComponentItemAutoConnector::TableTools const& tableToolsContainer,
        QString const& itemName,
        QWidget* parent /*= 0*/) :
        QWidget(parent),
        firstComponentContainer_(firstComponentContainer),
        secondComponentContainer_(secondComponentContainer),
        itemName_(itemName),
        connectorTableTools_(tableToolsContainer),
        firstListFilter_(),
        secondListFilter_(),
        _FirstItemFilterBar(nullptr),
        _SecondItemFilterBar(nullptr),
        firstItemList_(),
        secondItemList_(),
        connectorTable_(),
        tableInitializer_(connectorTableTools_.tableConnector_),
        LibraryInterface_(nullptr),
        DesignInterface_(nullptr)
    {
        setupLayout(firstComponentContainer_.VisibleName(), secondComponentContainer_.VisibleName(), itemName);
    }

    //-----------------------------------------------------------------------------
    // Function: AutoConnector::~AutoConnector()
    //-----------------------------------------------------------------------------
    AutoConnector::~AutoConnector()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AutoConnector::getConnectedItems()
    //-----------------------------------------------------------------------------
    QVector<QPair<QString, QString> > AutoConnector::getConnectedItems() const
    {
        return connectorTable_->getConnectedItems();
    }

    //-----------------------------------------------------------------------------
    // Function: AutoConnector::setupLayout()
    //-----------------------------------------------------------------------------
    void AutoConnector::setupLayout(QString const& firstComponentName, QString const& secondComponentName, QString const& itemName)
    {
        firstComponentName_ = firstComponentName;

        firstItemList_ = new QListView(this);
        firstItemList_->setDragEnabled(true);
        firstItemList_->setDragDropMode(QAbstractItemView::DragOnly);

        secondItemList_ = new QListView(this);
        secondItemList_->setDragEnabled(true);
        secondItemList_->setDragDropMode(QAbstractItemView::DragOnly);

        firstHideBox_ = new QCheckBox(tr("Hide connected"), this);
        firstHideBox_->setChecked(true);

        secondHideBox_ = new QCheckBox(tr("Hide connected"), this);
        secondHideBox_->setChecked(true);

        QVBoxLayout* firstComponentLayout(new QVBoxLayout());
        firstComponentLayout->addWidget(firstItemList_, 1);
        firstComponentLayout->addWidget(firstHideBox_);

        // Changed: 29.10.2026 — Local two-row bar. Does not emit the Component Editor bus-interface filter.
        _FirstItemFilterBar = new UI_View::AutoConnectorItemFilterBar(this);
        firstComponentLayout->addWidget(_FirstItemFilterBar);

        QVBoxLayout* secondComponentLayout(new QVBoxLayout());
        secondComponentLayout->addWidget(secondItemList_, 1);
        secondComponentLayout->addWidget(secondHideBox_);

        // Changed: 29.10.2026 — Local two-row bar. Does not emit the Component Editor bus-interface filter.
        _SecondItemFilterBar = new UI_View::AutoConnectorItemFilterBar(this);
        secondComponentLayout->addWidget(_SecondItemFilterBar);

        QLabel* firstComponentLabel(new QLabel(firstComponentName));

        QGroupBox* firstComponentGroup(new QGroupBox(this));
        firstComponentGroup->setLayout(firstComponentLayout);

        QGroupBox* secondComponentGroup(new QGroupBox(this));
        secondComponentGroup->setLayout(secondComponentLayout);

        connectorTable_ = new AutoConnectorConnectionTable(
            firstComponentContainer_.Component(),
            secondComponentContainer_.Component(),
            firstItemList_,
            secondItemList_,
            firstComponentName,
            secondComponentName,
            connectorTableTools_.itemMatcher_,
            this);

        connectorTable_->setItemDelegate(new AutoConnectorConnectionDelegate(
            firstComponentContainer_.Component(),
            secondComponentContainer_.Component(),
            firstItemList_,
            secondItemList_,
            connectorTableTools_.itemMatcher_,
            this));

        connect(connectorTable_->model(), SIGNAL(dataChanged(const QModelIndex&, const QModelIndex&, const QVector<int> &)),
            this, SLOT(invalidateListFilters()), Qt::UniqueConnection);
        connect(connectorTable_->model(), SIGNAL(rowsRemoved(const QModelIndex&, int, int)),
            this, SLOT(invalidateListFilters()), Qt::UniqueConnection);

        secondComponentSelector_ = new QComboBox;
        secondComponentSelector_->addItem(secondComponentName, QVariant::fromValue(secondComponentContainer_));

        connect(secondComponentSelector_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &AutoConnector::onComponentChanged);

        connectedItemsLayout_ = new QVBoxLayout();
        connectedItemsLayout_->addWidget(connectorTable_);

        //QVBoxLayout* connectedItemsLayout(new QVBoxLayout());
        //connectedItemsLayout->addWidget(connectorTable_);

        QGroupBox* connectedItemsGroup(new QGroupBox(tr("Connected ") + itemName));
        connectedItemsGroup->setAlignment(Qt::AlignHCenter);
        //connectedItemsGroup->setLayout(connectedItemsLayout);
        connectedItemsGroup->setLayout(connectedItemsLayout_);

        QVBoxLayout* firstCompLayout(new QVBoxLayout(this));
        firstCompLayout->addWidget(firstComponentLabel);
        firstCompLayout->addWidget(firstComponentGroup);

        QGroupBox* firstCompBox(new QGroupBox(this));
        firstCompBox->setLayout(firstCompLayout);

        QVBoxLayout* secondCompLayout(new QVBoxLayout(this));
        secondCompLayout->addWidget(secondComponentSelector_);
        secondCompLayout->addWidget(secondComponentGroup);

        QGroupBox* secondCompBox(new QGroupBox(this));
        secondCompBox->setLayout(secondCompLayout);

        QHBoxLayout* mainLayout(new QHBoxLayout(this));
        mainLayout->addWidget(firstCompBox);
        mainLayout->addWidget(connectedItemsGroup, 2);
        mainLayout->addWidget(secondCompBox);

        QStandardItemModel* firstListModel(new QStandardItemModel(this));
        connectorTableTools_.listFiller_->initializeList(firstListModel, firstComponentContainer_.Component());

        QStandardItemModel* secondListModel(new QStandardItemModel(this));
        connectorTableTools_.listFiller_->initializeList(secondListModel, secondComponentContainer_.Component());

        firstListFilter_ = new AutoConnectorListFilter(connectorTable_, 0, firstHideBox_, this);
        firstListFilter_->setSourceModel(firstListModel);
        firstItemList_->setModel(firstListFilter_);

        secondListFilter_ = new AutoConnectorListFilter(connectorTable_, 0, secondHideBox_, this);
        secondListFilter_->setSourceModel(secondListModel);
        secondItemList_->setModel(secondListFilter_);

        if (!firstItemList_->currentIndex().isValid())
        {
            QModelIndex setupFirstItemList_ = firstItemList_->model()->index(0, 0);

            firstItemList_->setCurrentIndex(setupFirstItemList_);
        }

        if (!secondItemList_->currentIndex().isValid())
        {
            QModelIndex setupSecondItemList_ = secondItemList_->model()->index(0, 0);

            secondItemList_->setCurrentIndex(setupSecondItemList_);
        }

        // Changed: 29.10.2026 — Bind the local bars and apply Current Filter on each list.
        ConnectItemFilterBars();
    }

    //-----
    // Function: AutoConnector::ConnectItemFilterBars()
    // Date: 29.10.2026
    // Bind each list bar to its proxy and reapply that bar's Current Filter.
    //-----
    void AutoConnector::ConnectItemFilterBars()
    {
        if (!_FirstItemFilterBar || !_SecondItemFilterBar || !firstListFilter_ || !secondListFilter_)
        {
            return;
        }

        connect(_FirstItemFilterBar, &UI_View::AutoConnectorItemFilterBar::signalItemFilterStringSent,
            firstListFilter_, &AutoConnectorListFilter::slotComponentEditorBusInterfacesFilterStringSent,
            Qt::UniqueConnection);
        connect(_SecondItemFilterBar, &UI_View::AutoConnectorItemFilterBar::signalItemFilterStringSent,
            secondListFilter_, &AutoConnectorListFilter::slotComponentEditorBusInterfacesFilterStringSent,
            Qt::UniqueConnection);

        firstListFilter_->slotComponentEditorBusInterfacesFilterStringSent(_FirstItemFilterBar->AppliedFilter());
        secondListFilter_->slotComponentEditorBusInterfacesFilterStringSent(_SecondItemFilterBar->AppliedFilter());
    }

    //-----------------------------------------------------------------------------
    // Function: AutoConnector::invalidateListFilters()
    //-----------------------------------------------------------------------------
    void AutoConnector::invalidateListFilters()
    {
        firstListFilter_->invalidate();
        secondListFilter_->invalidate();
    }

    //-----------------------------------------------------------------------------
    // Function: AutoConnector::connectSelectedItems()
    //-----------------------------------------------------------------------------
    void AutoConnector::connectSelectedItems()
    {
        tableInitializer_->connectSelectedFromLists(
            firstComponentContainer_.Component(),
            secondComponentContainer_.Component(),
            firstItemList_,
            secondItemList_,
            connectorTable_,
            connectorTableTools_.itemMatcher_);
    }

    //-----------------------------------------------------------------------------
    // Function: AutoConnector::connectAutomatically()
    // Changed: 15.09.2026 — Use Jaro–Winkler autoConnectItems (1:1) instead of
    // clearing the table and Cartesian connectSelectedFromLists (N×M duplicates).
    // Changed: 15.09.2026 — Add ALOGD for null-library / early-return diagnosis.
    // Changed: 15.09.2026 — Fall back to AutoContainer libraries; HWDesignDiagramEx
    // createAutoConnector never called setLibraryInterface/setDesignInterface.
    //-----------------------------------------------------------------------------
    void AutoConnector::connectAutomatically()
    {
        if (!firstComponentContainer_.Component() ||
            !secondComponentContainer_.Component())
        {
            ALOGD(QStringLiteral("connectAutomatically aborted: missing component"));
            return;
        }

        // Container libs are set at dialog creation; member libs only if setters ran. Added: 15.09.2026
        AL_KactusAPI::LibraryInterface* firstLib = firstComponentContainer_.LibraryInterface();
        if (!firstLib)
        {
            firstLib = LibraryInterface_ ? LibraryInterface_ : DesignInterface_;
        }

        AL_KactusAPI::LibraryInterface* secondLib = secondComponentContainer_.LibraryInterface();
        if (!secondLib)
        {
            secondLib = DesignInterface_ ? DesignInterface_ : LibraryInterface_;
        }

        ALOGD(QStringLiteral(
            "connectAutomatically: memberLib=%1 memberDesignLib=%2 "
            "containerFirstLib=%3 containerSecondLib=%4 "
            "firstLib=%5 secondLib=%6 table=%7 init=%8")
            .arg(LibraryInterface_ != nullptr)
            .arg(DesignInterface_ != nullptr)
            .arg(firstComponentContainer_.LibraryInterface() != nullptr)
            .arg(secondComponentContainer_.LibraryInterface() != nullptr)
            .arg(firstLib != nullptr)
            .arg(secondLib != nullptr)
            .arg(connectorTable_ != nullptr)
            .arg(tableInitializer_ != nullptr));

        if (!firstLib || !secondLib || !tableInitializer_ || !connectorTable_)
        {
            ALOGD(QStringLiteral("connectAutomatically aborted: null library/table/initializer"));
            return;
        }

        tableInitializer_->autoConnectItems(
            connectorTable_,
            firstComponentContainer_.Component(),
            firstLib,
            secondComponentContainer_.Component(),
            secondLib);
    }

    //-----------------------------------------------------------------------------
    // Function: AutoConnector::clearConnectedItems()
    //-----------------------------------------------------------------------------
    void AutoConnector::clearConnectedItems()
    {
        tableInitializer_->clearTable(connectorTable_);
    }

    //-----------------------------------------------------------------------------
    // Function: AutoConnector::connectAlreadyConnectedItems()
    //-----------------------------------------------------------------------------
    void AutoConnector::connectAlreadyConnectedItems(QSharedPointer<AL_IPXACTModels::Design> design)
    {
        currentDesign_ = design;

        tableInitializer_->populateTableWithConnectedItems(
            connectorTable_,
            firstComponentContainer_.Name(),
            secondComponentContainer_.Name(),
            firstComponentContainer_.Component(),
            secondComponentContainer_.Component(),
            design);

        connectorTable_->enableConnectionValidation();
    }

    bool AutoConnector::connectionTableHasInvalidConnections() const
    {
        return connectorTable_->hasInvalidConnections();
    }

    void AutoConnector::addComboBoxItem(ComponentItemAutoConnector::AutoContainer container)
    {
        secondComponentSelector_->addItem(container.VisibleName(), QVariant::fromValue(container));
    }

    void AutoConnector::reload()
    {
        if (!firstComponentContainer_.Component() || !secondComponentContainer_.Component())
        {
            return;
        }

        if (connectorTable_)
        {
            connectedItemsLayout_->removeWidget(connectorTable_);
            connectorTable_->deleteLater();
            connectorTable_ = nullptr;
        }

        connectorTable_ = new AutoConnectorConnectionTable(
            firstComponentContainer_.Component(),
            secondComponentContainer_.Component(),
            firstItemList_,
            secondItemList_,
            firstComponentContainer_.VisibleName(),
            secondComponentContainer_.VisibleName(),
            connectorTableTools_.itemMatcher_,
            this);

        connectorTable_->setItemDelegate(new AutoConnectorConnectionDelegate(
            firstComponentContainer_.Component(),
            secondComponentContainer_.Component(),
            firstItemList_,
            secondItemList_,
            connectorTableTools_.itemMatcher_,
            this));

        connect(connectorTable_->model(),
            SIGNAL(dataChanged(const QModelIndex&, const QModelIndex&, const QVector<int>&)),
            this,
            SLOT(invalidateListFilters()),
            Qt::UniqueConnection);

        connect(connectorTable_->model(),
            SIGNAL(rowsRemoved(const QModelIndex&, int, int)),
            this,
            SLOT(invalidateListFilters()),
            Qt::UniqueConnection);

        connectedItemsLayout_->addWidget(connectorTable_);

        QStandardItemModel* firstListModel(new QStandardItemModel(this));
        connectorTableTools_.listFiller_->initializeList(firstListModel, firstComponentContainer_.Component());

        QStandardItemModel* secondListModel(new QStandardItemModel(this));
        connectorTableTools_.listFiller_->initializeList(secondListModel, secondComponentContainer_.Component());

        delete firstListFilter_;
        delete secondListFilter_;

        firstListFilter_ = new AutoConnectorListFilter(connectorTable_, 0, firstHideBox_, this);
        firstListFilter_->setSourceModel(firstListModel);
        firstItemList_->setModel(firstListFilter_);

        secondListFilter_ = new AutoConnectorListFilter(connectorTable_, 0, secondHideBox_, this);
        secondListFilter_->setSourceModel(secondListModel);
        secondItemList_->setModel(secondListFilter_);

        if (!firstItemList_->currentIndex().isValid())
        {
            QModelIndex setupFirstItemList_ = firstItemList_->model()->index(0, 0);

            firstItemList_->setCurrentIndex(setupFirstItemList_);
        }

        if (!secondItemList_->currentIndex().isValid())
        {
            QModelIndex setupSecondItemList_ = secondItemList_->model()->index(0, 0);

            secondItemList_->setCurrentIndex(setupSecondItemList_);
        }

        tableInitializer_->populateTableWithConnectedItems(
            connectorTable_,
            firstComponentContainer_.Name(),
            secondComponentContainer_.Name(),
            firstComponentContainer_.Component(),
            secondComponentContainer_.Component(),
            currentDesign_);

        connectorTable_->enableConnectionValidation();

        invalidateListFilters();

        // Changed: 29.10.2026 — Recreated proxies must keep each bar's Current Filter.
        ConnectItemFilterBars();
    }

    void AutoConnector::setLibraryInterface(AL_KactusAPI::LibraryInterface* libraryInterface)
    {
        LibraryInterface_ = libraryInterface;
    }

    void AutoConnector::setDesignInterface(AL_KactusAPI::LibraryInterface* designInterface)
    {
        DesignInterface_ = designInterface;
    }

    void AutoConnector::setSecondComponent(ComponentItemAutoConnector::AutoContainer second)
    {
        secondComponentContainer_ = second;

        tableInitializer_ = connectorTableTools_.tableConnector_;
    }

    void AutoConnector::onComponentChanged(int index)
    {
        QVariant data = secondComponentSelector_->currentData();

        if (!data.isValid())
        {
            return;
        }

        ComponentItemAutoConnector::AutoContainer container = data.value<ComponentItemAutoConnector::AutoContainer>();

        setSecondComponent(container);

        reload();
    }
}; // end of 'namespace AL_UI'
