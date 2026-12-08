//-----------------------------------------------------------------------------
// File: ComponentItemAutoConnector.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 23.01.2019
//
// Description:
// Automatically connects the ports and bus interfaces of two component items.
//-----------------------------------------------------------------------------
#pragma once

#include <UI/BuildOptionsH.h>

#include <UI/Common/ComponentItemAutoConnector/AutoConnectorItem.h>
#include <UI/Common/ComponentItemAutoConnector/ListFiller.h>
#include <UI/Common/ComponentItemAutoConnector/TableAutoConnector.h>
#include <UI/Common/ComponentItemAutoConnector/TableItemMatcher.h>

namespace AL_UI
{
    class AutoConnector;
    class ComponentItem;

    //-----------------------------------------------------------------------------
    //! Automatically connects the ports and bus interfaces of two component items.
    //-----------------------------------------------------------------------------
    class ComponentItemAutoConnector : public QDialog
    {
        Q_OBJECT

    public:

        //! Holder for item container data.
        class AutoContainer
        {

        public:
            AutoContainer() :
                component_(nullptr),
                name_(""),
                visibleName_(""),
                _LibraryInterface(nullptr)
            {

            }

            AutoContainer(QSharedPointer<AL_IPXACTModels::Component> component, const QString& name, const QString& visibleName, AL_KactusAPI::LibraryInterface* libraryInterface) :
                component_(component)
                , name_(name)
                , visibleName_(visibleName)
                , _LibraryInterface(libraryInterface)
            {

            }

        private:
            //! Component containing the items.
            QSharedPointer<AL_IPXACTModels::Component> component_;

            //! Name of the container.
            QString name_;

            //! Visible name of the container.
            QString visibleName_;

            AL_KactusAPI::LibraryInterface* _LibraryInterface = nullptr;

        public:
            QSharedPointer<AL_IPXACTModels::Component> Component() { return component_; }
            QString Name() { return name_; }
            QString VisibleName() { return visibleName_; }
            AL_KactusAPI::LibraryInterface* LibraryInterface() { return _LibraryInterface; }
        };

        //! Holder for required auto connector tools.
        struct TableTools
        {
            //! Table Item matcher.
            QSharedPointer<TableItemMatcher> itemMatcher_;

            //! Table auto connector.
            QSharedPointer<TableAutoConnector> tableConnector_;
            QSharedPointer<ListFiller> listFiller_;

            TableTools(TableItemMatcher* itemMatcher, TableAutoConnector* autoConnector, QSharedPointer<ListFiller> listFiller)
                : itemMatcher_(std::move(itemMatcher))
                , tableConnector_(std::move(autoConnector))
                , listFiller_(std::move(listFiller))
            {

            }

            TableTools(QSharedPointer<TableItemMatcher> itemMatcher, QSharedPointer<TableAutoConnector> autoConnector, QSharedPointer<ListFiller> listFiller)
                : itemMatcher_(itemMatcher)
                , tableConnector_(autoConnector)
                , listFiller_(listFiller)
            {

            }
        };

        /*!
         *  The constructor.
         *
         *      @param [in] firstContainer      Data for the first container.
         *      @param [in] secondContainer     Data for the second container.
         *      @param [in] busTableTools       Auto connector tools for the bus interface item connector.
         *      @param [in] portTableTools      Auto connector tools for the port item connector.
         *      @param [in] secondItemType      Type of the second item container.
         *      @param [in] parent              The parent of this widget.
         */
        ComponentItemAutoConnector(
            AutoContainer& firstContainer,
            AutoContainer& secondContainer,
            TableTools const& busTableTools, TableTools const& portTableTools,
            AutoConnectorItem::ContainerType secondItemType, QSharedPointer<AL_IPXACTModels::Design> design, QWidget* parent = 0);

        /*!
         *  Destructor.
         */
        ~ComponentItemAutoConnector();

        /*!
         *  Get the list of connected items.
         *
         *      @return A list of item pairs.
         */
        QVector<QPair<AutoConnectorItem*, AutoConnectorItem*> > getConnectedItems() const;

        // No copying. No assignments.
        ComponentItemAutoConnector(ComponentItemAutoConnector const& rhs) = delete;
        ComponentItemAutoConnector& operator=(ComponentItemAutoConnector const& rhs) = delete;

        void setLibraryInterface(AL_KactusAPI::LibraryInterface* libraryInterface);
        void setDesignInterface(AL_KactusAPI::LibraryInterface* designInterface);

        void setComponentItems(const QList<ComponentItemAutoConnector::AutoContainer> containers);

    signals:
        void applyChanged();

    private slots:
        /*!
         *  Connect the selected items from the item lists.
         */
        void connectSelectedItems();

        /*!
         *  Clear the connected items from the currently selected table.
         */
        void clearConnections();

        /*!
         *  Connect the items of the currently selected table automatically.
         */
        void autoConnectItems();

        void onApplyClicked();

        void onFinishClicked();

    private:
        /*!
         *  Setup the layout.
         */
        void setupLayout();

        /*!
         *  Create connected item pairs from the selected connector table.
         *
         *      @param [in] connector   The selected connector table.
         *      @param [in] itemType    Type for the items.
         *
         *      @return List of connected item pairs.
         */
        QVector<QPair<AutoConnectorItem*, AutoConnectorItem*> > createItemPairs(AutoConnector* connector,
            AutoConnectorItem::ItemType itemType) const;

        /*!
         *  Create the intro widget.
         *
         *      @param [in] introName   Header for the intro.
         *      @param [in] introText   Text body for the intro.
         *
         *      @return The intro widget.
         */
        QWidget* setupIntroWidget(QString const& introName, QString const& introText) const;

        void connectAlreadyConnected();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------
        //! Name of the first component item.
        QString firstItemName_;

        //! Name of the second component item.
        QString secondItemName_;

        //! Button for connecting two items.
        QPushButton* connectButton_;

        //! Button for connecting items automatically.
        QPushButton* autoConnectButton_;

        //! Button for clearing the connected items table.
        QPushButton* clearButton_;

        QPushButton* applyButton_;

        //! Connection editor for bus interfaces.
        AutoConnector* busInterfaceConnector_;

        //! Connection editor for ports.
        AutoConnector* portConnector_;

        //! Holds the different editors.
        QTabWidget tabs_;

        //! Type of the second item container.
        AutoConnectorItem::ContainerType secondContainerType_;
        QSharedPointer<AL_IPXACTModels::Design> design_;

        AL_KactusAPI::LibraryInterface* LibraryInterface_;
        AL_KactusAPI::LibraryInterface* DesignInterface_;

        QList<ComponentItemAutoConnector::AutoContainer> autoContainers_;

    };
} // end of 'namespace AL_UI'

Q_DECLARE_METATYPE(AL_UI::ComponentItemAutoConnector::AutoContainer)


