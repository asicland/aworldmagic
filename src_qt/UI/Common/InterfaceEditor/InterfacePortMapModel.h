//-----------------------------------------------------------------------------
// File: InterfacePortMapModel.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 16.05.2016
//
// Description:
// Table model for visualizing interface port maps.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>








#include <UI/Common/graphicsItems/ConnectionEndpoint.h>
#include <IPXACTModels/Design/Design.h>

namespace AL_IPXACTModels
{
class ComponentInstance;
}


class AbstractionDefinition;
class ActiveInterface;
class BusInterface;

class ComponentParameterFinder;
class ConnectionEndpoint;
class Design;
class ExpressionParser;
class LibraryInterface;
class PortMap;

namespace AL_UI
{
    //-----------------------------------------------------------------------------
    //! Table model for visualizing interface port maps.
    //-----------------------------------------------------------------------------
    class AL_UI_EXPORT InterfacePortMapModel : public QAbstractTableModel
    {
        Q_OBJECT

    public:
        /*!
         *  The constructor.
         *
         *    @param [in] handler     The library handler.
         *    @param [in] parent      Pointer to the owner of this model.
         */
        InterfacePortMapModel(AL_KactusAPI::LibraryInterface* library, QObject* parent);

        /*!
         *  The destructor.
         */
        virtual ~InterfacePortMapModel();

        void setLock(bool locked);

        /*!
         *  Sets the interface data source being edited.
         *
         *    @param [in] busItem             The data source.
         *    @param [in] activeView          The active view of the item containing the selected bus item..
         *    @param [in] activeInterfaces    A list of active interfaces containing a reference to the selected item.
         */
        void setInterfaceData(ConnectionEndpoint* busItem, QString const& activeView,
            QList<QSharedPointer<AL_IPXACTModels::ActiveInterface> > activeInterfaces);

        /*!
         * Design component instance for the selected endpoint.
         * Added: 10.12.2026
         *
         * Null when the endpoint has no encompassing component. The design list
         * owns the object. The sdc button passes this pointer to Window.
         *
         * @return The design ipxact:componentInstance, or null.
         */
        AL_IPXACTModels::ComponentInstance* DesignComponentInstance() const;

        /*!
         * Design document that contains the selected endpoint.
         * Added: 10.12.2026
         *
         * The pointer is the diagram's design, not a copy. A hierarchical
         * endpoint has no component instance and still belongs to this design.
         *
         * @return The open design, or null when the endpoint has no diagram.
         */
        QSharedPointer<AL_IPXACTModels::Design> Design() const;

        /*!
         *  Returns the number of rows in the model.
         *
         *    @param [in] parent Model index of the parent of the item. Must be invalid because this is not a
         *                  hierarchical model.
         *
         *    @return Number of rows currently in the model.
         */
        virtual int rowCount(QModelIndex const& parent = QModelIndex()) const;

        // Changed: 10.12.2026 — Column count includes the Property sdc-button column.
        /*!
         *  Returns the number of columns in the model.
         *
         *    @param [in] parent Model index of the parent of the item. Must be invalid because this is not a
         *                  hierarchical model.
         *
         *    @return Number of columns in the port map table, including Property.
         */
        virtual int columnCount(QModelIndex const& parent = QModelIndex()) const;

        /*!
         *  Returns the data for the specified item for specified role.
         *
         *    @param [in] index  Identifies the item that's data is wanted.
         *    @param [in] role   Specifies what kind of data is wanted
         *
         *    @return QVariant containing the data.
         */
        virtual QVariant data(QModelIndex const& index, int role = Qt::DisplayRole) const;

        /*!
         *  Returns the data for the headers.
         *
         *    @param [in] section      The column that's header is wanted
         *    @param [in] orientation  Only Qt::Horizontal is supported
         *    @param [in] role         Specified the type of data that is wanted.
         *
         *    @return QVariant containing the data to be displayed.
         */
        virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;

        /*!
         *  Set the data for specified item.
         *
         *    @param [in] index  Specifies the item that's data is modified
         *    @param [in] value  The value to be set.
         *    @param [in] role   The role that is trying to modify the data. Only Qt::EditRole
         *                         is supported.
         *
         *    @return True if data was successfully set.
         */
        virtual bool setData(const QModelIndex& index, const QVariant& value, int role = Qt::EditRole);

        /*!
         *  Returns information on how specified item can be handled.
         *
         *    @param [in] index Specifies the item that's flags are wanted.
         *
         *    @return Qt::ItemFlags that define how object can be handled.
         */
        virtual Qt::ItemFlags flags(const QModelIndex& index) const;

    signals:
        /*!
         *  Emitted when contents of the model change.
         */
        void contentChanged();

    private:
        // Disable copying.
        InterfacePortMapModel(InterfacePortMapModel const& rhs);
        InterfacePortMapModel& operator=(InterfacePortMapModel const& rhs);

        /*!
         *  Check if a given port is excluded.
         *
         *    @param [in] portName    Name of the selected port.
         *
         *    @return True, if the selected port is excluded, otherwise false.
         */
        bool portIsExcluded(QString const& portName) const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Structure of a port mapping item.
        struct MappingItem
        {
            //! The logical port and its bounds.
            QString logicalPort_;

            //! Informs whether the logical port is ok or not.
            bool logicalIsOk_;

            //! The name of the physical port.
            QString physicalPortName_;

            //! The physical port and its bounds.
            QString physicalPort_;

            //! Informs whether the physical port is ok or not.
            bool physicalIsOk_;

            //! Is the mapped port excluded.
            bool isExcluded_;
        };

        //! The library handler
        AL_KactusAPI::LibraryInterface* libraryHandler_;

        //! List of the mapped port items.
        QList<MappingItem> mappingItems_;

        //! The component parameter finder.
        QSharedPointer<AL_KactusAPI::ComponentParameterFinder> componentFinder_;

        //! The used expression parser.
        QSharedPointer<AL_KactusAPI::ExpressionParser> parser_;

        //! List of the active interfaces referencing the selected end point.
        QList<QSharedPointer<AL_IPXACTModels::ActiveInterface> > activeInterfaces_;

        //! The selected end point.
        ConnectionEndpoint* endPoint_;

        bool locked_;

        //! Component instance name of the selected endpoint. Empty when the endpoint has no component. Added: 10.12.2026
        QString _InstanceName;

        //! Design ipxact:componentInstance for the selected endpoint. Null when there is no component. Added: 10.12.2026
        AL_IPXACTModels::ComponentInstance* _ComponentInstance;
    };
};

