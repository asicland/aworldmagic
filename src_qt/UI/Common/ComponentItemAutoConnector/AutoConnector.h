//-----------------------------------------------------------------------------
// File: AutoConnector.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 12.02.2019
//
// Description:
// Automatically connects items of two component items.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

#include <UI/Common/ComponentItemAutoConnector/ComponentItemAutoConnector.h>

namespace UI_View
{
    class AutoConnectorItemFilterBar;
}

namespace AL_UI
{
    class AutoConnectorConnectionTable;
    class AutoConnectorListFilter;
    class ComponentItem;
    class ListFiller;
    class TableAutoConnector;
    class TableItemMatcher;

    //-----------------------------------------------------------------------------
    //! Automatically connects items of two component items.
    //-----------------------------------------------------------------------------
    class AutoConnector : public QWidget
    {
        Q_OBJECT

    public:
        /*!
         *  The constructor.
         *
         *    @param [in] firstComponentContainer     The first component container.
         *    @param [in] secondComponentContainer    The second component container.
         *    @param [in] tableToolsContainer         The table tools container.
         *    @param [in] itemName                    Name of the items being connected.
         *    @param [in] parent                      The parent of this widget.
         */
        AutoConnector(ComponentItemAutoConnector::AutoContainer const& firstComponentContainer,
            ComponentItemAutoConnector::AutoContainer const& secondComponentContainer,
            ComponentItemAutoConnector::TableTools const& tableToolsContainer,
            QString const& itemName,
            QWidget* parent = 0);

        /*!
         *  Destructor.
         */
        ~AutoConnector();

        /*!
         *  Get the list of connected items.
         *
         *      @return A list of connected item pairs.
         */
        QVector<QPair<QString, QString> > getConnectedItems() const;

        /*!
         *  Connect the selected items from the item lists.
         */
        void connectSelectedItems();

        /*!
         *  Automatically connect the items.
         */
        void connectAutomatically();

        /*!
         *  Automatically connect the items.
         */
        void clearConnectedItems();

        void connectAlreadyConnectedItems(QSharedPointer<AL_IPXACTModels::Design> design);
        bool connectionTableHasInvalidConnections() const;

        AutoConnector(AutoConnector const& rhs) = delete;
        AutoConnector& operator=(AutoConnector const& rhs) = delete;

        void setLibraryInterface(AL_KactusAPI::LibraryInterface* libraryInterface);
        void setDesignInterface(AL_KactusAPI::LibraryInterface* designInterface);

        void setSecondComponent(ComponentItemAutoConnector::AutoContainer second);

        void addComboBoxItem(ComponentItemAutoConnector::AutoContainer container);


    public slots:
        /*!
         *  Invalidate the list filters.
         */
        void invalidateListFilters();

        void onComponentChanged(int index);

    private:
        /*!
         *  Setup the layout.
         *
         *      @param [in] firstComponentName      Name of the first container.
         *      @param [in] secondComponentName     Name of the second container.
         *      @param [in] listFiller              Used to populate the item lists.
         *      @param [in] itemName                Name of the items being connected.
         *      @param [in] itemMatcher             Checks for possible matches between two items.
         */
        void setupLayout(QString const& firstComponentName, QString const& secondComponentName, QString const& itemName);

        void reload();

        /*!
         * Bind each list filter bar to its proxy and reapply the bar's Current Filter.
         * Added: 29.10.2026
         *
         * Called after the proxies are created, including when reload() replaces them.
         */
        void ConnectItemFilterBars();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------
        QVBoxLayout* connectedItemsLayout_;

        QSharedPointer<AL_IPXACTModels::Design> currentDesign_;

        //! The first component.
        ComponentItemAutoConnector::AutoContainer firstComponentContainer_;

        //! The second component.
        ComponentItemAutoConnector::AutoContainer secondComponentContainer_;
        ComponentItemAutoConnector::TableTools connectorTableTools_;

        QString itemName_;

        QString firstComponentName_;

        QComboBox* secondComponentSelector_;

        QCheckBox* firstHideBox_;
        QCheckBox* secondHideBox_;

        //! List filter for the first list.
        AutoConnectorListFilter* firstListFilter_;

        //! List filter for the second list.
        AutoConnectorListFilter* secondListFilter_;

        //! Left list filter bar. Does not broadcast to Component Editor. Added: 29.10.2026
        UI_View::AutoConnectorItemFilterBar* _FirstItemFilterBar;

        //! Right list filter bar. Does not broadcast to Component Editor. Added: 29.10.2026
        UI_View::AutoConnectorItemFilterBar* _SecondItemFilterBar;

        //! View of the first item list.
        QListView* firstItemList_;

        //! View of the second item list.
        QListView* secondItemList_;

        //! Table containing the item connections.
        AutoConnectorConnectionTable* connectorTable_;

        //! Used to populate the connection table.
        QSharedPointer<TableAutoConnector> tableInitializer_;

        AL_KactusAPI::LibraryInterface* LibraryInterface_;
        AL_KactusAPI::LibraryInterface* DesignInterface_;

        QList<ComponentItem*> ComponentItems_;
    };
} // end of 'namespace AL_UI'
