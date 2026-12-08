//-----------------------------------------------------------------------------
// File: TableAutoConnector.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 12.02.2019
//
// Description:
// Automatically connects items of two components.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/Common/ComponentItemAutoConnector/TableItemMatcher.h>



namespace AL_UI
{
    class TableItemMatcher;

    //-----------------------------------------------------------------------------
    //! Automatically connects items of two components.
    //-----------------------------------------------------------------------------
    class TableAutoConnector
    {
    public:
        struct ResolvedConnection
        {
            QSharedPointer<AL_IPXACTModels::Component> firstComponent;
            QString firstBus;

            QSharedPointer<AL_IPXACTModels::Component> secondComponent;
            QString secondBus;
        };

        struct ConnectionInfo
        {
            QTableWidgetItem* firstItem;
            QTableWidgetItem* secondItem;
        };

        /*!
         *  The constructor.
         */
        TableAutoConnector() = default;

        /*!
         *  Destructor.
         */
        virtual ~TableAutoConnector() = default;

        /*!
         *  Connect the items from the selected components.
         *
         *      @param [in] selectedTable       The selected connection table.
         *      @param [in] firstComponent      First component.
         *      @param [in] secondComponent     Second component.
         */
        void autoConnectItems(QTableWidget* selectedTable, 
            QSharedPointer<AL_IPXACTModels::Component> firstComponent,
            AL_KactusAPI::LibraryInterface* firstCompLibrary,
            QSharedPointer<AL_IPXACTModels::Component> secondComponent,
            AL_KactusAPI::LibraryInterface* secondCompLibrary
        ) const;

        /*!
         *  Remove the items from the selected table.
         */
        void clearTable(QTableWidget* selectedTable) const;

        /*!
         *  Connect the current items from the selected item lists.
         *
         *    @param [in] firstComponent  First component to connect.
         *    @param [in] secondComponent Second component to connect.
         *    @param [in] firstList       View of the first item list.
         *    @param [in] secondList      View of the second item list.
         *    @param [in] targetTable     The connection table.
         *    @param [in] itemMatcher     The table item matcher to use. Validates that a connection can be made.
         */
        void connectSelectedFromLists(QSharedPointer<AL_IPXACTModels::Component> firstComponent, 
            QSharedPointer<AL_IPXACTModels::Component> secondComponent, QListView* firstList, QListView* secondList, 
            QTableWidget* targetTable, QSharedPointer<TableItemMatcher> itemMatcher) const;

        /*!
         *	Populate the connection table with already connected items.
         *  Changed: 15.09.2026 — Always uses virtual findAlreadyConnectedItems
         *  (Ports vs Buses) and PrepareConnectedItemNames.
         *  
         *    @param [in] targetTable         The target table.
         *    @param [in] firstInstanceName   The name of the first component.
         *    @param [in] secondInstanceName  The name of the second component.
         *    @param [in] firstComponent      The first component to connect.
         *    @param [in] secondComponent     The second component to connect.
         *    @param [in] design              The containing desing.
         */
        void populateTableWithConnectedItems(QTableWidget* targetTable, QString const& firstInstanceName,
            QString const& secondInstanceName, QSharedPointer<AL_IPXACTModels::Component> firstComponent, QSharedPointer<AL_IPXACTModels::Component> secondComponent, QSharedPointer<AL_IPXACTModels::Design> design);

        // No copying. No assignments.
        TableAutoConnector(TableAutoConnector const& rhs) = delete;
        TableAutoConnector& operator=(TableAutoConnector const& rhs) = delete;

    protected:
        /*!
         *  Create a table item.
         *
         *    @param [in] itemName                Name for the table item.
         *    @param [in] containingComponent     Component containing the selected item.
         *
         *    @return The new table item.
         */
        virtual QTableWidgetItem* createTableWidgetItem(QString const& itemName,
            QSharedPointer<AL_IPXACTModels::Component> containingComponent) const;

        /*!
         * Swap or reject a connected name pair so each name exists on the expected component.
         * Added: 15.09.2026
         *
         * Default uses bus interfaces. PortTableAutoConnector overrides to use ports.
         *
         * @param [in,out] firstItemName Name for the first component column.
         * @param [in,out] secondItemName Name for the second component column.
         * @param [in] firstComponent First component.
         * @param [in] secondComponent Second component.
         * @return False when either name is missing after a possible swap.
         */
        virtual bool PrepareConnectedItemNames(
            QString& firstItemName,
            QString& secondItemName,
            QSharedPointer<AL_IPXACTModels::Component> firstComponent,
            QSharedPointer<AL_IPXACTModels::Component> secondComponent) const;

    private:
        /*!
         *  Get the item combinations for the selected items.
         *
         *    @param [in] firstComponent      The first selected item.
         *    @param [in] secondComponent     The second selected item.
         *
         *    @return List of item name pairs.
         */
        QVector<QPair<QString, QString> > getCombinations(
            QSharedPointer<AL_IPXACTModels::Component> firstComponent,
            AL_KactusAPI::LibraryInterface* firstCompLibrary,
            QSharedPointer<AL_IPXACTModels::Component> secondComponent,
            AL_KactusAPI::LibraryInterface* secondCompLibrary
        ) const;

        /*!
         *  Find the possible item connections from the selected components.
         *
         *    @param [in] firstComponent      The first component.
         *    @param [in] secondComponent     The second component.
         *
         *    @return List of item / possible connected items pairs.
         */
        virtual QVector<QPair<QString, QVector<QString> > > findPossibleCombinations(
            QSharedPointer<AL_IPXACTModels::Component> firstComponent,
            AL_KactusAPI::LibraryInterface* firstCompLibrary,
            QSharedPointer<AL_IPXACTModels::Component> secondComponent,
            AL_KactusAPI::LibraryInterface* secondCompLibrary
        ) const = 0;

        /*!
         *	Find items that are already connected to populate the connection table with.
         *
         *    @param [in] firstInstanceName   The first component.
         *    @param [in] secondInstanceName  The second component.
         *    @param [in] design              The containing design.
         *
         * 	    @return List of item connected item pairs.
         */
        virtual QList<QPair<QString, QString > > findAlreadyConnectedItems(
            QString const& firstInstanceName, QString const& secondInstanceName,
            QSharedPointer<AL_IPXACTModels::Design> design) const = 0;

        /*!
         *  Remove existing connections from the selected list of connections.
         *
         *    @param [in] combinations    The selected list of item connections.
         *    @param [in] targetTable     Connection table.
         *
         *    @return List of new connections.
         */
        QVector<QPair<QString, QString> > removeExistingCombinations(
            QVector<QPair<QString, QString> > const& combinations, QTableWidget* targetTable) const;

        /*!
         *  Get text from the selected table item.
         *
         *      @param [in] itemRow         Row of the item.
         *      @param [in] itemColumn      Column of the item.
         *      @param [in] targetTable     Table containing the item.
         *
         *      @return The selected item text.
         */
        QString getTextFromTableItem(int const& itemRow, int const& itemColumn, QTableWidget* targetTable) const;

        /*!
         *  Check if a connection exists in the connection table.
         *
         *      @param [in] combinationFirst        First item of the connection.
         *      @param [in] combinationSecond       Second item of the connection
         *      @param [in] existingCombinations    List of existing combinations.
         *
         *      @return True, if the connection exists in the connection table, false otherwise.
         */
        bool combinationExistsInTable(QString const& combinationFirst, QString const& combinationSecond,
            QVector<QPair<QString, QString> > const& existingCombinations) const;
    };
}; // end of 'namespace AL_UI'



