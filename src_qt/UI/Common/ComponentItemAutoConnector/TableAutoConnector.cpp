//-----------------------------------------------------------------------------
// File: TableAutoConnector.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 12.02.2019
//
// Description:
// Automatically connects items of two components.
//-----------------------------------------------------------------------------

#include <UI/BuildOptions.h>

#include <UI/Common/ComponentItemAutoConnector/TableAutoConnector.h>

#include <UI/Editor/ComponentEditor/busInterfaces/portmaps/JaroWinklerAlgorithm.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: TableAutoConnector::autoConnectItems()
    // Changed: 15.09.2026 — Log combination counts for Auto connect all diagnosis.
    //-----------------------------------------------------------------------------
    void TableAutoConnector::autoConnectItems(
        QTableWidget* selectedTable,
        QSharedPointer<AL_IPXACTModels::Component> firstComponent,
        AL_KactusAPI::LibraryInterface* firstCompLibrary,
        QSharedPointer<AL_IPXACTModels::Component> secondComponent,
        AL_KactusAPI::LibraryInterface* secondCompLibrary
    ) const
    {
        if (!selectedTable || !firstComponent || !secondComponent)
        {
            ALOGD(QStringLiteral("autoConnectItems aborted: null table/component"));
            return;
        }

        int currentRowCount = selectedTable->rowCount();

        QVector<QPair<QString, QString> > combinations =
            removeExistingCombinations(
                getCombinations(firstComponent, firstCompLibrary, secondComponent, secondCompLibrary),
                selectedTable);

        ALOGD(QStringLiteral("autoConnectItems: existingRows=%1 newPairs=%2 first=%3 second=%4")
            .arg(currentRowCount)
            .arg(combinations.size())
            .arg(firstComponent->getVlnv().toString())
            .arg(secondComponent->getVlnv().toString()));

        selectedTable->setRowCount(currentRowCount + combinations.size());

        for (int i = 0; i < combinations.size(); ++i)
        {
            QTableWidgetItem* firstItem = createTableWidgetItem(combinations.at(i).first, firstComponent);
            QTableWidgetItem* secondItem = createTableWidgetItem(combinations.at(i).second, secondComponent);

            selectedTable->setItem(currentRowCount + i, 0, firstItem);
            selectedTable->setItem(currentRowCount + i, 1, secondItem);

            ALOGD(QStringLiteral("autoConnectItems pair[%1]: %2 <-> %3")
                .arg(i)
                .arg(combinations.at(i).first)
                .arg(combinations.at(i).second));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: TableAutoConnector::getCombinations()
    // Changed: 15.09.2026 — Do not reuse an already-picked second IF name so each
    // bus interface participates in at most one auto-matched pair (1:1).
    // Changed: 15.09.2026 — Rank all compatible candidates by Jaro–Winkler and always
    // pick the best unused second IF. The old hard 0.75 gate dropped APB_Slave↔APB_Mx.
    //-----------------------------------------------------------------------------
    QVector<QPair<QString, QString> > TableAutoConnector::getCombinations(
        QSharedPointer<AL_IPXACTModels::Component> firstComponent,
        AL_KactusAPI::LibraryInterface* firstCompLibrary,
        QSharedPointer<AL_IPXACTModels::Component> secondComponent,
        AL_KactusAPI::LibraryInterface* secondCompLibrary
    ) const
    {
        QVector<QPair<QString, QString> > combinations;

        // Second-side IF names already assigned in this auto-connect pass. Added: 15.09.2026
        QStringList usedSecondItems;

        QVector<QPair<QString, QVector<QString> > > possibleCombinations =
            findPossibleCombinations(firstComponent, firstCompLibrary, secondComponent, secondCompLibrary);

        ALOGD(QStringLiteral("getCombinations: possibleFirstCount=%1 libFirst=%2 libSecond=%3")
            .arg(possibleCombinations.size())
            .arg(firstCompLibrary != nullptr)
            .arg(secondCompLibrary != nullptr));

        for (int i = 0; i < possibleCombinations.size(); ++i)
        {
            QString const itemToBeConnected = possibleCombinations.at(i).first;

            // All compatible seconds ranked by name similarity (ascending keys). Added: 15.09.2026
            QMultiMap<double, QString> rankedCandidates;
            for (auto const& comparisonItem : possibleCombinations.at(i).second)
            {
                double const jaroDistance =
                    JaroWinklerAlgorithm::calculateJaroWinklerDistance(itemToBeConnected, comparisonItem);
                rankedCandidates.insert(jaroDistance, comparisonItem);

                ALOGD(QStringLiteral("getCombinations score: %1 <-> %2 = %3")
                    .arg(itemToBeConnected)
                    .arg(comparisonItem)
                    .arg(jaroDistance, 0, 'f', 4));
            }

            // Walk unique scores high→low; first unused candidate wins. Added: 15.09.2026
            QString selectedSecond;
            double selectedScore = -1.0;
            QList<double> const scoreKeys = rankedCandidates.uniqueKeys();
            for (int scoreIndex = scoreKeys.size() - 1; scoreIndex >= 0 && selectedSecond.isEmpty(); --scoreIndex)
            {
                double const score = scoreKeys.at(scoreIndex);
                for (QString const& candidate : rankedCandidates.values(score))
                {
                    if (usedSecondItems.contains(candidate))
                    {
                        continue;
                    }

                    selectedSecond = candidate;
                    selectedScore = score;
                    break;
                }
            }

            if (!selectedSecond.isEmpty())
            {
                combinations.append(qMakePair(itemToBeConnected, selectedSecond));
                usedSecondItems.append(selectedSecond);

                ALOGD(QStringLiteral("getCombinations pick: %1 <-> %2 score=%3")
                    .arg(itemToBeConnected)
                    .arg(selectedSecond)
                    .arg(selectedScore, 0, 'f', 4));
            }
            else
            {
                ALOGD(QStringLiteral("getCombinations skip %1: no unused second IF left")
                    .arg(itemToBeConnected));
            }
        }

        ALOGD(QStringLiteral("getCombinations resultCount=%1").arg(combinations.size()));
        return combinations;
    }

    //-----------------------------------------------------------------------------
    // Function: TableAutoConnector::removeExistingCombinations()
    //-----------------------------------------------------------------------------
    QVector<QPair<QString, QString> > TableAutoConnector::removeExistingCombinations(
        QVector<QPair<QString, QString> > const& combinations, QTableWidget* targetTable) const
    {
        QVector<QPair<QString, QString> >  existingCombinations;

        for (int i = 0; i < targetTable->rowCount(); ++i)
        {
            QPair<QString, QString> singleCombination;
            singleCombination.first = getTextFromTableItem(i, 0, targetTable);
            singleCombination.second = getTextFromTableItem(i, 1, targetTable);

            existingCombinations.append(singleCombination);
        }

        QVector<QPair<QString, QString> > newCombinations;

        for (int i = 0; i < combinations.size(); ++i)
        {
            QString combinationFirst = combinations.at(i).first;
            QString combinationSecond = combinations.at(i).second;

            if (!combinationExistsInTable(combinationFirst, combinationSecond, existingCombinations))
            {
                QPair<QString, QString> singleCombination;
                singleCombination.first = combinationFirst;
                singleCombination.second = combinationSecond;

                newCombinations.append(singleCombination);
            }
        }

        return newCombinations;
    }

    //-----------------------------------------------------------------------------
    // Function: TableAutoConnector::getTextFromTableItem()
    //-----------------------------------------------------------------------------
    QString TableAutoConnector::getTextFromTableItem(int const& itemRow, int const& itemColumn, QTableWidget* targetTable) const
    {
        QTableWidgetItem* tableItem = targetTable->item(itemRow, itemColumn);

        if (tableItem)
        {
            return tableItem->text();
        }
        else
        {
            return QStringLiteral("");
        }
    }

    //-----------------------------------------------------------------------------
    // Function: TableAutoConnector::combinationExistsInTable()
    //-----------------------------------------------------------------------------
    bool TableAutoConnector::combinationExistsInTable(QString const& combinationFirst,
        QString const& combinationSecond, QVector<QPair<QString, QString> > const& existingCombinations) const
    {
        for (auto const& singleCombination : existingCombinations)
        {
            if (singleCombination.first == combinationFirst || singleCombination.second == combinationSecond)
            {
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: TableAutoConnector::createTableWidgetItem()
    //-----------------------------------------------------------------------------
    QTableWidgetItem* TableAutoConnector::createTableWidgetItem(QString const& itemName, QSharedPointer<AL_IPXACTModels::Component>) const
    {
        QTableWidgetItem* newItem = new QTableWidgetItem(itemName);

        return newItem;
    }

    //-----------------------------------------------------------------------------
    // Function: TableAutoConnector::clearTable()
    //-----------------------------------------------------------------------------
    void TableAutoConnector::clearTable(QTableWidget* selectedTable) const
    {
        selectedTable->setRowCount(0);
    }

    //-----------------------------------------------------------------------------
    // Function: TableAutoConnector::connectSelectedFromLists()
    // Changed: 15.09.2026 — Add only the currentIndex pair from each list (with
    // compatibility + table dedup), not the full Cartesian product of both lists.
    //-----------------------------------------------------------------------------
    void TableAutoConnector::connectSelectedFromLists(QSharedPointer<AL_IPXACTModels::Component> firstComponent,
        QSharedPointer<AL_IPXACTModels::Component> secondComponent, QListView* firstList, QListView* secondList,
        QTableWidget* targetTable, QSharedPointer<TableItemMatcher> itemMatcher) const
    {
        if (!firstList || !secondList || !targetTable || !itemMatcher ||
            !firstComponent || !secondComponent)
        {
            return;
        }

        QModelIndex firstItemIndex = firstList->currentIndex();
        QModelIndex secondItemIndex = secondList->currentIndex();

        if (!firstItemIndex.isValid() || !secondItemIndex.isValid())
        {
            return;
        }

        QString firstItemName = firstItemIndex.data(Qt::DisplayRole).toString();
        QIcon firstItemIcon = firstItemIndex.data(Qt::DecorationRole).value<QIcon>();

        QString secondItemName = secondItemIndex.data(Qt::DisplayRole).toString();
        QIcon secondItemIcon = secondItemIndex.data(Qt::DecorationRole).value<QIcon>();

        if (!itemMatcher->itemsCanBeConnected(
                firstItemName, firstComponent, secondItemName, secondComponent))
        {
            return;
        }

        // Existing table rows for first/second IF uniqueness check. Added: 15.09.2026
        QVector<QPair<QString, QString> > existingCombinations;
        for (int row = 0; row < targetTable->rowCount(); ++row)
        {
            existingCombinations.append(qMakePair(
                getTextFromTableItem(row, 0, targetTable),
                getTextFromTableItem(row, 1, targetTable)));
        }

        if (combinationExistsInTable(firstItemName, secondItemName, existingCombinations))
        {
            return;
        }

        int newRow = targetTable->rowCount();
        targetTable->setRowCount(newRow + 1);
        targetTable->setItem(newRow, 0, new QTableWidgetItem(firstItemIcon, firstItemName));
        targetTable->setItem(newRow, 1, new QTableWidgetItem(secondItemIcon, secondItemName));
    }

    //-----
    // Function: TableAutoConnector::PrepareConnectedItemNames()
    // Date: 15.09.2026
    // Default: treat names as bus interfaces; swap if the first name lives on the
    // second component. PortTableAutoConnector overrides to use ports.
    //-----
    bool TableAutoConnector::PrepareConnectedItemNames(
        QString& firstItemName,
        QString& secondItemName,
        QSharedPointer<AL_IPXACTModels::Component> firstComponent,
        QSharedPointer<AL_IPXACTModels::Component> secondComponent) const
    {
        if (!firstComponent || !secondComponent)
        {
            return false;
        }

        if (!firstComponent->getBusInterface(firstItemName) && secondComponent->getBusInterface(firstItemName))
        {
            std::swap(firstItemName, secondItemName);
        }

        return firstComponent->getBusInterface(firstItemName)
            && secondComponent->getBusInterface(secondItemName);
    }

    //-----------------------------------------------------------------------------
    // Function: TableAutoConnector::populateTableWithConnectedItems()
    // Changed: 15.09.2026 — Always use virtual findAlreadyConnectedItems so the
    // Ports table does not ingest bus interconnection names. Validate names with
    // PrepareConnectedItemNames; skip rows whose createTableWidgetItem is null.
    //-----------------------------------------------------------------------------
    void TableAutoConnector::populateTableWithConnectedItems(
        QTableWidget* targetTable,
        QString const& firstInstanceName,
        QString const& secondInstanceName,
        QSharedPointer<AL_IPXACTModels::Component> firstComponent,
        QSharedPointer<AL_IPXACTModels::Component> secondComponent,
        QSharedPointer<AL_IPXACTModels::Design> design)
    {
        if (!targetTable || !firstComponent || !secondComponent || !design)
        {
            return;
        }

        QList<QPair<QString, QString> > const connectedItems =
            findAlreadyConnectedItems(firstInstanceName, secondInstanceName, design);

        int row = targetTable->rowCount();

        for (auto const& item : connectedItems)
        {
            QString firstItemName = item.first;
            QString secondItemName = item.second;

            if (!PrepareConnectedItemNames(firstItemName, secondItemName, firstComponent, secondComponent))
            {
                continue;
            }

            QTableWidgetItem* firstItem = createTableWidgetItem(firstItemName, firstComponent);
            QTableWidgetItem* secondItem = createTableWidgetItem(secondItemName, secondComponent);
            if (!firstItem || !secondItem)
            {
                delete firstItem;
                delete secondItem;
                continue;
            }

            targetTable->insertRow(row);

            targetTable->setItem(row, 0, firstItem);
            targetTable->setItem(row, 1, secondItem);

            ++row;
        }
    }
}; // end of 'namespace AL_UI'
