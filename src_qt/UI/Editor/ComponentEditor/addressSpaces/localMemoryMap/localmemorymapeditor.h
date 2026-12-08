#pragma once

#include <UI/BuildOptionsH.h>

#include <KactusAPI/ParameterFinder.h>

namespace AL_UI_BASE
{
class EditableTableView;
}

namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: localmemorymapeditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 13.10.2012
//
// Description:
// LocalMemoryMapEditor is used to edit a local memory map of an address space.
//-----------------------------------------------------------------------------




class MemoryMapModel;
class NameGroupEditor;


//-----------------------------------------------------------------------------
//! LocalMemoryMapEditor is used to edit a local memory map of an address space.
//-----------------------------------------------------------------------------
class LocalMemoryMapEditor : public QGroupBox
{
	Q_OBJECT

public:

	/*!
	 *  The constructor.
	 *
	 *    @param [in] addressSpace        Pointer to the local memory map being edited.
	 *    @param [in] component           Pointer to the component being edited.
	 *    @param [in] handler             Pointer to the instance managing the library.
	 *    @param [in] parameterFinder     Pointer to the parameter finder.
     *    @param [in] blockInterface      Interface for address blocks.
	 *    @param [in] parent              Pointer to the owner of the editor.
	 */
	LocalMemoryMapEditor(QSharedPointer<AL_IPXACTModels::AddressSpace> addressSpace,
		QSharedPointer<AL_IPXACTModels::Component> component,
		AL_KactusAPI::LibraryInterface* handler,
        QSharedPointer <AL_KactusAPI::ParameterFinder> parameterFinder,
        AL_KactusAPI::AddressBlockInterface* blockInterface,
		QWidget *parent);
	
	//! The destructor.
	virtual ~LocalMemoryMapEditor() = default;

    //! No copying. No assignment.
    LocalMemoryMapEditor(const LocalMemoryMapEditor& other) = delete;
    LocalMemoryMapEditor& operator=(const LocalMemoryMapEditor& other) = delete;

	//! Reload the information from the model to the editor.
	void refresh();

signals:

	//! Emitted when the contents of the model change.
	void signalContentChanged();

    //! Emitted when the changes should be reflected in visualization.
    void graphicsChanged();

    //! Emitted when the changes should be reflected in visualization.
    void signalChildGraphicsChanged(int index);

	//! Emitted when a new memory map item is added to the given index.
	void signalItemAdded(int index);

	//! Emitted when a memory map item is removed from the given index.
	void signalItemRemoved(int index);

    //! Prints an error message to the user.
    void errorMessage(const QString& msg) const;

    /*!
     *  Increase the amount of references to a parameter.
     *
     *    @param [in] id  The id of the parameter.
     */
    void increaseReferences(QString id);

    /*!
     *  Decrease the amount of references to a parameter.
     *
     *    @param [in] id  The id of the parameter.
     */
    void decreaseReferences(QString id);

    /*!
     *  Assign the new address unit bits for address blocks.
     *
     *    @param [in] newAddressUnitBits  The new address unit bits.
     */
    void signalAssignNewAddressUnitBits(QString const& newAddressUnitBits);

    void signalAddressingChanged();

    void signalChildAddressingChanged(int index);

public slots:

    /*!
     *  The check state has been changed.
     */
    void slotCheckStateChanged();

private:

    //! The address space being edited.
    QSharedPointer<AL_IPXACTModels::AddressSpace> addressSpace_;

	//! Pointer to the local memory map being edited.
	QSharedPointer<AL_IPXACTModels::MemoryMapBase> localMemoryMap_;

	//! Used to edit the name, display name and description.
	NameGroupEditor* nameEditor_;

	//! The view to display the table of local memory address blocks
	AL_UI_BASE::EditableTableView* view_;

	//! The model that manages the items.
	MemoryMapModel* model_;

	//! Pointer to the component being edited.
	QSharedPointer<AL_IPXACTModels::Component> component_;

	//! Pointer to the instance managing the library.
	AL_KactusAPI::LibraryInterface* handler_;
};


} // namespace AL_UI
