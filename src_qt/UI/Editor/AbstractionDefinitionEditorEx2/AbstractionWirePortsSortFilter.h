#pragma once

//-----------------------------------------------------------------------------
// File: AbstractionWirePortsSortFilter.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Author: Mikko Teuho
// Date: 27.11.2019
//
// Description:
// Sort filter proxy model for abstraction definition wire ports.
//-----------------------------------------------------------------------------

#include <UI/BuildOptionsH.h>
#include "AbstractionDefinitionPortsSortFilter.h"

namespace AL_UI_ABSDEF_EDITOR
{

    //-----------------------------------------------------------------------------
    //! Sort filter proxy model for abstraction definition wire ports.
    //-----------------------------------------------------------------------------
    class AbstractionWirePortsSortFilter : public AbstractionDefinitionPortsSortFilter
    {

    public:

        /*!
         * Which wire rows this proxy shows.
         * Added: 30.10.2026
         *
         * Local is a mode the ancestor chain does not define. Inherit is an
         * ancestor mode whose presence is not illegal. Illegal is an ancestor
         * mode whose presence is illegal.
         */
        enum class WirePortScope
        {
            Local,
            Inherit,
            Illegal
        };

	    /*!
	     *  The constructor.
	     *
         *      @param [in] parent      Pointer to the owner of this model.
	     */
        AbstractionWirePortsSortFilter(AL_KactusAPI::PortAbstractionInterface* portInterface, QObject *parent);

	    /*!
	     *  The destructor.
	     */
        virtual ~AbstractionWirePortsSortFilter() = default;

        //! No copying. No assignment.
        AbstractionWirePortsSortFilter(const AbstractionWirePortsSortFilter& other) = delete;
        AbstractionWirePortsSortFilter& operator=(const AbstractionWirePortsSortFilter& other) = delete;

        /*!
         * Keep only wire rows whose logical name matches the wildcard.
         * Added: 29.10.2026
         *
         * Empty and "*" show every wire row. Matching is
         * AL_Comm::Utils::String::Filter::IsAvail, the same rules as
         * Component Editor Physical Ports.
         *
         * @param [in] filterString Wildcard applied to the logical port name.
         */
        void SetNameFilter(QString const& filterString);

        /*!
         * Keep only wire rows in this scope, then refresh the proxy.
         * Added: 30.10.2026
         *
         * @param [in] wirePortScope Local, inherited usable, or inherited illegal rows.
         */
        void SetWirePortScope(WirePortScope wirePortScope);

        /*!
         * True when this scope contains the logical port, ignoring the name filter.
         * Added: 30.10.2026
         *
         * @param [in] logicalPortName Logical port name to find.
         *
         * @return True when any in-scope wire row has this name.
         */
        bool ContainsLogicalPort(QString const& logicalPortName) const;

    protected:

        /*!
         *  Check if the filter accepts the selected row.
         *
         *      @param [in] source_row      The selected row.
         *      @param [in] source_parent   Parent index of the selected row.
         *
         *      @return True, if the row is accepted, false otherwise.
         */
        virtual bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override final;

        /*!
         * True when the source row is a wire row in _WirePortScope.
         * Added: 30.10.2026
         *
         * Does not apply the logical-name wildcard.
         *
         * @param [in] sourceRow Source-model row.
         *
         * @return True when the row belongs in this wire tab.
         */
        bool AcceptsWireScope(int sourceRow) const;

    private:
        //! Active logical-port name wildcard. Empty shows every wire row. Added: 29.10.2026
        QString _NameFilter;

        //! Wire rows this proxy keeps. Added: 30.10.2026
        WirePortScope _WirePortScope;

    };

} // namespace AL_UI_ABSDEF_EDITOR
