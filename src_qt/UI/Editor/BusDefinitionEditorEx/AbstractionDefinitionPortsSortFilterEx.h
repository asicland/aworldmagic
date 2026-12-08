//-----------------------------------------------------------------------------
// File: AbstractionDefinitionPortsSortFilterEx.h
//-----------------------------------------------------------------------------
// Project: AWM
// Author: P.H.G
// Date: 19.06.2024
//
// Description:
// Sort filter proxy model for abstraction definition ports.
//-----------------------------------------------------------------------------

#pragma once


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Sort filter proxy model for abstraction definition ports.
    //-----------------------------------------------------------------------------
    class AbstractionDefinitionPortsSortFilterEx : public QSortFilterProxyModel
    {

    public:

	    /*!
	     *  The constructor.
	     *
         *      @param [in] parent  Pointer to the owner of this model.
	     */
        AbstractionDefinitionPortsSortFilterEx(
            AL_KactusAPI::PortAbstractionInterface* portInterface, QObject *parent);

	    /*!
	     *  The destructor.
	     */
        virtual ~AbstractionDefinitionPortsSortFilterEx() = default;

        void setSourceModel(QAbstractItemModel* sourceModel) override;

	    /*!
	     *  Get the data for the specified item.
	     *
	     *      @param [in] index   Specifies the item that's data is requested.
	     *      @param [in] role    The role that defines what kind of data is requested.
         *
         *      @return QVariant contains the data for the item.
	     */
        virtual QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

    protected:

        /*!
         *  Get the background color for the selected index.
         *
         *      @param [in] index   Index of the selected item.
         *
         *      @return Background color for the selected index.
         */
        virtual QColor getBackgroundColorForIndex(QModelIndex const& index) const;

        //! Interface for accessing port abstractions.
        AL_KactusAPI::PortAbstractionInterface* portInterface_;

    private:
	    //! No copying. No assignment.
        AbstractionDefinitionPortsSortFilterEx(const AbstractionDefinitionPortsSortFilterEx& other);
        AbstractionDefinitionPortsSortFilterEx& operator=(const AbstractionDefinitionPortsSortFilterEx& other);

        /*!
         *  Check if the system group column is mandatory for the selected index.
         *
         *      @param [in] index   The selected index.
         *
         *      @return True, if the system group is mandatory, false otherwise.
         */
        bool isSystemGroupMandatory(QModelIndex const& index) const;

        /*!
         *  Check if the selected signal has an undefined mode.
         *
         *      @param [in] index   Model index of the selected signal.
         *
         *      @return True, if the selected signal has an undefined mode, false otherwise.
         */
        bool undefinedMode(QModelIndex const& index) const;

        /*!
         *  Check mode validity for a source row without calling Model ForegroundRole.
         */
        bool isModeInvalidForSourceRow(int sourceRow) const;

        /*!
         *  Rebuild per-proxy-row stripe colours in a single pass (no recursive BackgroundRole).
         */
        void rebuildRowStripeCache() const;

        void invalidateRowStripeCache();

        //! Stripe background per proxy row; invalidated on layout/model changes.
        mutable QVector<QColor> _RowStripeByProxyRow;

    };

}; // end of 'namespace AL_UI'

