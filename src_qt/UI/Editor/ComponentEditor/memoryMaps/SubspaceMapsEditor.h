//-----------------------------------------------------------------------------
// File: SubspaceMapsEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 25.01.2022
//
// Description:
// The editor to edit the subspace maps of a single memory map.
//-----------------------------------------------------------------------------

#pragma once














// Changed: 02.09.2026 — Forward-declare EditableTableView in AL_UI_BASE (Linux incomplete-type error).
namespace AL_UI_BASE
{
    class EditableTableView;
}

namespace AL_UI
{
    class SubspaceMapModel;

    //-----------------------------------------------------------------------------
    //! The editor to edit the subspace maps of a single memory map.
    //-----------------------------------------------------------------------------
    class SubspaceMapsEditor : public QGroupBox
    {
	    Q_OBJECT

    public:

        /*!
	     *  The constructor.
	     *
	     *      @param [in] component               The component being edited.
	     *      @param [in] parameterFinder         The parameter finder for component.
         *      @param [in] expressionParser        The expression parser.
         *      @param [in] subspaceMapInterface    Interface for accessing subspace maps.
         *      @param [in] blocks                  Pointer to the available memory blocks.
	     *      @param [in] parent                  The parent of this editor.
	     */
        SubspaceMapsEditor(QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
            AL_KactusAPI::SubspaceMapInterface* subspaceMapInterface,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::MemoryBlockBase> > > blocks,
            QWidget* parent = 0);

	    /*!
         *  The destructor.
         */
        virtual ~SubspaceMapsEditor() = default;

	    /*!
         *  Reload the information from the model to the editor.
	     */
	    virtual void refresh();

    signals:
    
        /*!
         *  Emitted when the contents of the widget change.
         */
        void contentChanged();

        /*!
         *  Informs of a need to redraw the visualization.
         */
        void graphicsChanged(int);

        /*!
         *  Emits an error message for the user.
         *
         *      @param [in] msg     The error message.
         */
        void errorMessage(const QString& msg) const;

        /*!
         *  Emits a notice message for the user.
         *
         *      @param [in] msg   [Description].
         */
        void noticeMessage(const QString& msg) const;

        /*!
         *  Increases the number of references to the given parameter.
         *
         *      @param [in] id  The target parameter.
         */
        void increaseReferences(QString id);

        /*!
         *  Decreases the number of references to the given parameter.
         *
         *      @param [in] id  The target parameter.
         */
        void decreaseReferences(QString id);

        /*!
         *  Assign new address unit bits for address blocks.
         *
         *      @param [in] newAddressUnitBits  The new address unit bits.
         */
        void assignNewAddressUnitBits(QString const& newAddressUnitBits);

        /*
         *  Informs of address block name change.
         *
         *      @param [in] oldName     The old name.
         *      @param [in] newName     The new name.
         */
        void subspaceMapNameChanged(QString const& oldName, QString const& newName);

        /*!
         *  Inform the other memory block editor to invalidate the filter.
         */
        void invalidateOtherFilter();

        /*!
         *  Inform this editor to invalidate the filter.
         */
        void invalidateThisFilter();
    
        /*!
         *  Informs of an added child.
         *
         *      @param [in] index   The index of the new child.
         */
        void childAdded(int index);

        /*!
         *  Informs of a removed child.
         *
         *      @param [in] index   The index of the removed child.
         */
        void childRemoved(int index);

        /*!
         *  Informs of a change in item addressing.
         *
         *      @param [in] index   Index of the item whose addressing is changed.
         */
        void childAddressingChanged(int index);

    private:
	
        //! No copying.	No assignment.
        SubspaceMapsEditor(const SubspaceMapsEditor& other);
        SubspaceMapsEditor& operator=(const SubspaceMapsEditor& other);

	    // Changed: 02.09.2026 — EditableTableView lives in AL_UI_BASE (Linux incomplete-type error).
	    //! The view to show the details of a memory map.
	    AL_UI_BASE::EditableTableView* view_;

	    //! The model that manages the items.
        SubspaceMapModel* model_;

        //! Interface for accessing address blocks.
        AL_KactusAPI::SubspaceMapInterface* interface_;

        //! Pointer to the available address blocks.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::MemoryBlockBase> > > blocks_;

        //! The containing component.
        QSharedPointer<AL_IPXACTModels::Component> component_;
    };

}; // end of 'namespace AL_UI'

