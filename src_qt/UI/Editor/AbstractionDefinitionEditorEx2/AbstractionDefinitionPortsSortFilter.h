#pragma once

//-----------------------------------------------------------------------------
// File: AbstractionDefinitionPortsSortFilter.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Author: Mikko Teuho
// Date: 21.11.2017
//
// Description:
// Sort filter proxy model for abstraction definition ports.
//-----------------------------------------------------------------------------


namespace AL_UI_ABSDEF_EDITOR
{

    //-----------------------------------------------------------------------------
    //! Sort filter proxy model for abstraction definition ports.
    //-----------------------------------------------------------------------------
    class AbstractionDefinitionPortsSortFilter : public QSortFilterProxyModel
    {

    public:

	    /*!
	     *  The constructor.
	     *
         *      @param [in] parent  Pointer to the owner of this model.
	     */
        AbstractionDefinitionPortsSortFilter(
            AL_KactusAPI::PortAbstractionInterface* portInterface, QObject *parent);

	    /*!
	     *  The destructor.
	     */
        virtual ~AbstractionDefinitionPortsSortFilter() = default;

        /*!
         * Replace the source model and drop the row-stripe cache.
         * Added: 29.10.2026
         *
         * @param [in] sourceModel Model that provides the logical-port rows.
         */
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

        // Changed: 29.10.2026 — Band colour comes from the stripe cache, not the previous row.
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
	    AbstractionDefinitionPortsSortFilter(const AbstractionDefinitionPortsSortFilter& other);
	    AbstractionDefinitionPortsSortFilter& operator=(const AbstractionDefinitionPortsSortFilter& other);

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
         * Rebuild per-proxy-row stripe colours in one pass.
         * Added: 29.10.2026
         *
         * Reads logical names with DisplayRole only. Does not call BackgroundRole,
         * which previously recursed once per row and overflowed the stack.
         */
        void rebuildRowStripeCache() const;

        /*!
         * Drop the stripe cache so the next paint rebuilds it.
         * Added: 29.10.2026
         */
        void invalidateRowStripeCache();

        //! Stripe background per proxy row. Empty until the next background paint. Added: 29.10.2026
        mutable QVector<QColor> _RowStripeByProxyRow;

        //! True while rebuildRowStripeCache is writing _RowStripeByProxyRow. Added: 29.10.2026
        mutable bool _BuildingStripeCache;

    };

} // namespace AL_UI_ABSDEF_EDITOR
