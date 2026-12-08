//-----------------------------------------------------------------------------
// File: BusInterfacesFilter_AL.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 08.05.2019
//
// Description:
// Sorting proxy model for wire ports.
//-----------------------------------------------------------------------------
#pragma once

#include <UI/BuildOptionsH.h>
#include <UI/Editor/ComponentEditor/ports/PortsFilter.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Sorting proxy model for wire ports.
    //-----------------------------------------------------------------------------
    class BusInterfacesFilter_AL : public QSortFilterProxyModel
    {
        Q_OBJECT

    private:
        QString _FilterString;

    public:

        /*!
         *  Constructor.
         *
         *      @param [in] portsInterface     Interface for accessing the component ports.
         *      @param [in] parent             The parent object.
         */
        BusInterfacesFilter_AL(AL_KactusAPI::BusInterfaceInterface* busInterface, QObject* parent = 0);

        /*!
         *  Destructor.
         */
        virtual ~BusInterfacesFilter_AL() = default;

        // No copying. No assignments.
        //BusInterfacesFilter_AL(BusInterfacesFilter_AL const& rhs) = delete;
        //BusInterfacesFilter_AL& operator=(BusInterfacesFilter_AL const& rhs) = delete;

    protected:
        /*!
         *  Implementation of the row filtering.
         *
         *      @param [in] source_row      The row to check for filtering.
         *      @param [in] source_parent   The parent index of the row.
         *
         *      @return True, if the row passes the filters, otherwise false.
         */
        virtual bool filterAcceptsRow(int source_row, const QModelIndex& source_parent) const override;

    private:

        /*!
         *  Get the index of the name column.
         *
         *      @return Index of the name column.
         */
        //virtual int nameColumn() const override final;

        /*!
         *  Check if a port is filtered.
         *
         *      @param [in] portName    Name of the selected port.
         *
         *      @return True, if the port is accepted, false otherwise.
         */
        //virtual bool portIsAccepted(QString const& portName) const override final;

#ifdef __AL_AWM_MODIFY__
        //bool IsAvailThisName(QString const& portName) const;
#endif

    private slots:
        void slotComponentEditorBusInterfacesFilterStringSent(QString filterString);
    };

}; // end of 'namespace AL_UI'


