//-----------------------------------------------------------------------------
// File: PortTableAutoConnector.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 12.02.2019
//
// Description:
// Automatically connects ports of two components.
//-----------------------------------------------------------------------------

#pragma once


#include <UI/Common/ComponentItemAutoConnector/TableAutoConnector.h>




namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Automatically connects ports of two components.
    //-----------------------------------------------------------------------------
    class PortTableAutoConnector : public TableAutoConnector
    {
    public:

        /*!
         *  The constructor.
         */
        PortTableAutoConnector() = default;

        /*!
         *  Destructor.
         */
        virtual ~PortTableAutoConnector() = default;

        // No copying. No assignments.
        PortTableAutoConnector(PortTableAutoConnector const& rhs) = delete;
        PortTableAutoConnector& operator=(PortTableAutoConnector const& rhs) = delete;

    protected:

        /*!
         *  Create a table item.
         *
         *      @param [in] itemName                Name for the table item.
         *      @param [in] containingComponent     Component containing the selected item.
         *
         *      @return The new table item.
         */
        virtual QTableWidgetItem* createTableWidgetItem(QString const& itemName,
            QSharedPointer<AL_IPXACTModels::Component> containingComponent) const;

        /*!
         * Swap or reject a connected pair using port names.
         * Added: 15.09.2026
         */
        bool PrepareConnectedItemNames(
            QString& firstItemName,
            QString& secondItemName,
            QSharedPointer<AL_IPXACTModels::Component> firstComponent,
            QSharedPointer<AL_IPXACTModels::Component> secondComponent) const override;

    private:

        /*!
         *  Find the possible item connections from the selected components.
         *
         *      @param [in] firstComponent      The first component.
         *      @param [in] secondComponent     The second component.
         *
         *      @return List of item / possible connected items pairs.
         */
        virtual QVector<QPair<QString, QVector<QString> > > findPossibleCombinations(
            QSharedPointer<AL_IPXACTModels::Component> firstComponent, 
            AL_KactusAPI::LibraryInterface* firstCompLibrary,
            QSharedPointer<AL_IPXACTModels::Component> secondComponent,
            AL_KactusAPI::LibraryInterface* secondCompLibrary
        ) const;

        /*!
         *  Find the names of the ports possible to be connected to the selected port.
         *
         *      @param [in] protDirection       Direction of the selected port.
         *      @param [in] secondItemPorts     List of the ports contained within the second component.
         *
         *      @return List of connectible port names.
         */
        QVector<QString> getConnectablePortNames(AL_IPXACTModels::DirectionTypes::Direction portDirection,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > secondItemPorts) const;

        /*!
         *  Get connectible port directions for the selected port direction.
         *
         *      @param [in] portDirection   The selected port direction.
         *
         *      @return List of connectible port directions.
         */
        virtual QVector<AL_IPXACTModels::DirectionTypes::Direction> getConnectableDirections(AL_IPXACTModels::DirectionTypes::Direction portDirection)
            const;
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
        QSharedPointer<AL_IPXACTModels::Design> design) const override;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

