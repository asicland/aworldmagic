//-----------------------------------------------------------------------------
// File: ComponentItemAutoConnector.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 23.01.2019
//
// Description:
// Automatically connects the ports and bus interfaces of two component items.
//-----------------------------------------------------------------------------
#include <UI/BuildOptions.h>

#include <UI/Common/ComponentItemAutoConnector/ComponentItemAutoConnector.h>
#include <UI/Common/ComponentItemAutoConnector/AutoConnector.h>
#include <UI/Common/ComponentItemAutoConnector/AutoConnectorItem.h>
#include <UI/Common/ComponentItemAutoConnector/BusInterfaceItemMatcher.h>
#include <UI/Common/ComponentItemAutoConnector/BusInterfaceListFiller.h>
#include <UI/Common/ComponentItemAutoConnector/BusInterfaceTableAutoConnector.h>
#include <UI/Common/ComponentItemAutoConnector/PortItemMatcher.h>
#include <UI/Common/ComponentItemAutoConnector/PortListFiller.h>
#include <UI/Common/ComponentItemAutoConnector/PortTableAutoConnector.h>
#include <UI/Common/graphicsItems/ComponentItem.h>

namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: ComponentItemAutoConnector::ComponentItemAutoConnector()
    //-----------------------------------------------------------------------------
    ComponentItemAutoConnector::ComponentItemAutoConnector(AutoContainer& firstContainer,
        AutoContainer& secondContainer,
        TableTools const& busTableTools, TableTools const& portTableTools,
        AutoConnectorItem::ContainerType secondItemType, QSharedPointer<AL_IPXACTModels::Design> design, QWidget* parent /*= 0*/) :
        QDialog(parent),
        firstItemName_(firstContainer.Name()),
        secondItemName_(secondContainer.Name()),
        connectButton_(new QPushButton(QIcon(":/icon/Resource/kactus2/connect.png"), "Connect", this)),
        autoConnectButton_(new QPushButton(QIcon(":/icon/Resource/kactus2/configuration.png"), "Auto connect all", this)),
        clearButton_(new QPushButton(QIcon(":/icon/Resource/kactus2/cleanup.png"), tr("Clear"), this)),
        applyButton_(new QPushButton(QIcon(""), tr("Apply"), this)),
        busInterfaceConnector_(new AutoConnector(firstContainer, secondContainer, busTableTools, tr("bus interfaces"), this)),
        portConnector_(new AutoConnector(firstContainer, secondContainer, portTableTools, tr("ports"), this)),
        tabs_(this),
        secondContainerType_(secondItemType),
        design_(design)
    {
        setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

        setMinimumWidth(1200);
        setMinimumHeight(720);

        tabs_.addTab(busInterfaceConnector_, QString(tr("Bus interfaces")));
        tabs_.addTab(portConnector_, QString(tr("Ports")));

        setupLayout();

        if (firstContainer.Component()->getBusInterfaces()->isEmpty() &&
            secondContainer.Component()->getBusInterfaces()->isEmpty() &&
            (!firstContainer.Component()->getPorts()->isEmpty() || !secondContainer.Component()->getPorts()->isEmpty()))
        {
            tabs_.setCurrentWidget(portConnector_);
        }

        connectAlreadyConnected();
    }


    //-----------------------------------------------------------------------------
    // Function: ComponentItemAutoConnector::~ComponentItemAutoConnector()
    //-----------------------------------------------------------------------------
    ComponentItemAutoConnector::~ComponentItemAutoConnector()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemAutoConnector::getConnectedItems()
    //-----------------------------------------------------------------------------
    QVector<QPair<AutoConnectorItem*, AutoConnectorItem* > > ComponentItemAutoConnector::getConnectedItems() const
    {
        QVector<QPair<AutoConnectorItem*, AutoConnectorItem*> > fullConnections;

        fullConnections += createItemPairs(busInterfaceConnector_, AutoConnectorItem::BUS_INTERFACE);
        fullConnections += createItemPairs(portConnector_, AutoConnectorItem::PORT);

        return fullConnections;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemAutoConnector::createItemPairs()
    //-----------------------------------------------------------------------------
    QVector<QPair<AutoConnectorItem*, AutoConnectorItem*> > ComponentItemAutoConnector::createItemPairs(
        AutoConnector* connector, AutoConnectorItem::ItemType itemType) const
    {
        QVector<QPair<AutoConnectorItem*, AutoConnectorItem*> > connectorItemPairs;

        QVector<QPair<QString, QString> > connectionPairs = connector->getConnectedItems();

        for (auto const& connection : connectionPairs)
        {
            AutoConnectorItem* firstItem(new AutoConnectorItem(connection.first, firstItemName_, itemType));
            AutoConnectorItem* secondItem(new AutoConnectorItem(connection.second, secondItemName_, itemType, secondContainerType_));

            QPair<AutoConnectorItem*, AutoConnectorItem*> newConnection;
            newConnection.first = firstItem;
            newConnection.second = secondItem;

            connectorItemPairs.append(newConnection);
        }

        return connectorItemPairs;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemAutoConnector::setupLayout()
    //-----------------------------------------------------------------------------
    void ComponentItemAutoConnector::setupLayout()
    {
        setWindowTitle("Connect component instances");
        QString introLabel = tr("Component instance connector");
        QString introText = tr("Connect bus interfaces or ports of two component instances.") +
            tr(" Ports or bus interfaces can also be automatically connected. Automatic connections are created using the names of the items.\n") +
            tr("Bus interfaces create interconnections and ports create ad-hoc connections.\n\n") +
            tr("Create connections by selecting items in their respective lists and clicking connect, or by dragging and dropping items to the table.\n") +
            tr("Connections can be removed by right-clicking on the respective row in the table and selecting 'Remove row'.");
        QWidget* introWidget = setupIntroWidget(introLabel, introText);

        QDialogButtonBox* connectionButtons(new QDialogButtonBox(Qt::Horizontal));
        connectionButtons->addButton(connectButton_, QDialogButtonBox::ActionRole);
        connectionButtons->addButton(autoConnectButton_, QDialogButtonBox::ActionRole);
        connectionButtons->addButton(clearButton_, QDialogButtonBox::ActionRole);
        connectionButtons->addButton(applyButton_, QDialogButtonBox::ActionRole);

        QPushButton* okButton(new QPushButton(tr("Finish"), this));
        QPushButton* cancelButton(new QPushButton(tr("Cancel"), this));

        QDialogButtonBox* buttonBox(new QDialogButtonBox(Qt::Horizontal));
        buttonBox->addButton(okButton, QDialogButtonBox::ActionRole);
        buttonBox->addButton(cancelButton, QDialogButtonBox::ActionRole);

        connect(connectButton_, SIGNAL(released()), this, SLOT(connectSelectedItems()), Qt::UniqueConnection);
        connect(autoConnectButton_, SIGNAL(released()), this, SLOT(autoConnectItems()), Qt::UniqueConnection);
        connect(clearButton_, SIGNAL(released()), this, SLOT(clearConnections()), Qt::UniqueConnection);
        connect(applyButton_, SIGNAL(released()), this, SLOT(onApplyClicked()), Qt::UniqueConnection);

        connect(okButton, SIGNAL(released()), this, SLOT(onFinishClicked()), Qt::UniqueConnection);
        connect(cancelButton, SIGNAL(released()), this, SLOT(reject()), Qt::UniqueConnection);

        QVBoxLayout* mainLayout(new QVBoxLayout(this));
        mainLayout->addWidget(introWidget, 0, Qt::AlignTop);
        mainLayout->addWidget(&tabs_, 1);
        mainLayout->addWidget(connectionButtons);
        mainLayout->addWidget(buttonBox);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemAutoConnector::connectSelectedItems()
    //-----------------------------------------------------------------------------
    void ComponentItemAutoConnector::connectSelectedItems()
    {
        if (tabs_.currentWidget() == portConnector_)
        {
            portConnector_->connectSelectedItems();
        }
        else
        {
            busInterfaceConnector_->connectSelectedItems();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemAutoConnector::autoConnectItems()
    //-----------------------------------------------------------------------------
    void ComponentItemAutoConnector::autoConnectItems()
    {
        if (tabs_.currentWidget() == portConnector_)
        {
            portConnector_->connectAutomatically();
        }
        else
        {
            busInterfaceConnector_->connectAutomatically();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemAutoConnector::onApplyClicked()
    //-----------------------------------------------------------------------------
    void ComponentItemAutoConnector::onApplyClicked()
    {
        bool isPortConnector = portConnector_->connectionTableHasInvalidConnections();
        bool isBusInterfaceConnector = busInterfaceConnector_->connectionTableHasInvalidConnections();

        if (isPortConnector || isBusInterfaceConnector)
        {
            QMessageBox msgBox(QMessageBox::Warning, QCoreApplication::applicationName(),
                tr("Bus interface and/or port connection tables contain one or more invalid or duplicate connections."), QMessageBox::Ok, this);

            msgBox.exec();

            return;
        }
        else
        {
            emit applyChanged();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemAutoConnector::onFinishClicked()
    //-----------------------------------------------------------------------------
    void ComponentItemAutoConnector::onFinishClicked()
    {
        bool isPortConnector = portConnector_->connectionTableHasInvalidConnections();
        bool isBusInterfaceConnector = busInterfaceConnector_->connectionTableHasInvalidConnections();

        if (isPortConnector || isBusInterfaceConnector)
        {
            QMessageBox msgBox(QMessageBox::Warning, QCoreApplication::applicationName(),
                tr("Bus interface and/or port connection tables contain one or more invalid or duplicate connections."), QMessageBox::Ok, this);
            
            msgBox.exec();
            
            return;
        }
        else
        {
            accept();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemAutoConnector::clearConnections()
    //-----------------------------------------------------------------------------
    void ComponentItemAutoConnector::clearConnections()
    {
        if (tabs_.currentWidget() == portConnector_)
        {
            portConnector_->clearConnectedItems();
        }
        else
        {
            busInterfaceConnector_->clearConnectedItems();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemAutoConnector::setupIntroWidget()
    //-----------------------------------------------------------------------------
    QWidget* ComponentItemAutoConnector::setupIntroWidget(QString const& introName, QString const& introText) const
    {
        QLabel* introLabel = new QLabel(introName);
        QLabel* introTextLabel = new QLabel(introText);
        QFont introFont = introLabel->font();
        introFont.setBold(true);
        introLabel->setFont(introFont);

        QLabel* iconLabel = new QLabel();
        iconLabel->setPixmap(QPixmap(QString(":/icon/Resource/kactus2/autoConnect.png")));

        QVBoxLayout* introTextLayout = new QVBoxLayout();
        introTextLayout->addWidget(introLabel);
        introTextLayout->addWidget(introTextLabel);

        QHBoxLayout* mainIntroLayout = new QHBoxLayout();
        mainIntroLayout->addLayout(introTextLayout, 1);
        mainIntroLayout->addWidget(iconLabel);

        QWidget* introWidget = new QWidget();
        introWidget->setStyleSheet("background-color: white");
        introWidget->setLayout(mainIntroLayout);

        return introWidget;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemAutoConnector::connectAlreadyConnected()
    //-----------------------------------------------------------------------------
    void ComponentItemAutoConnector::connectAlreadyConnected()
    {
        portConnector_->connectAlreadyConnectedItems(design_);
        busInterfaceConnector_->connectAlreadyConnectedItems(design_);
    }

    void ComponentItemAutoConnector::setLibraryInterface(AL_KactusAPI::LibraryInterface* libraryInterface)
    {
        LibraryInterface_ = libraryInterface;

        busInterfaceConnector_->setLibraryInterface(LibraryInterface_);
    }

    // Changed: 15.09.2026 — Call setDesignInterface so AutoConnector keeps both
    // library pointers; previously overwrote LibraryInterface_ and broke autoConnect.
    void ComponentItemAutoConnector::setDesignInterface(AL_KactusAPI::LibraryInterface* designInterface)
    {
        DesignInterface_ = designInterface;

        busInterfaceConnector_->setDesignInterface(DesignInterface_);
    }

    void ComponentItemAutoConnector::setComponentItems(const QList<ComponentItemAutoConnector::AutoContainer> containers)
    {
        autoContainers_ = containers;

        for (auto container : autoContainers_)
        {
            busInterfaceConnector_->addComboBoxItem(container);
        }
    }
}; // end of 'namespace AL_UI'
