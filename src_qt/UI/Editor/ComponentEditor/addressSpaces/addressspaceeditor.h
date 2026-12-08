#pragma once

#include <UI/BuildOptionsH.h>

#include "addressspacegeneraleditor.h"
#include "segmenteditor.h"
#include "localMemoryMap/localmemorymapeditor.h"
#include <UI/Widgets/nameGroupEditor/NameGroupEditor.h>
#include <KactusAPI/ParameterFinder.h>
#include <KactusAPI/ExpressionFormatter.h>
#include <UI/Editor/ComponentEditor/ItemEditor.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: addressspaceeditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 21.2.2012
//
// Description:
// Editor to edit and save settings of an address space within component editor.
//-----------------------------------------------------------------------------








//-----------------------------------------------------------------------------
//! Editor to edit and save settings of an address space within component editor.
//-----------------------------------------------------------------------------
class AddressSpaceEditor : public ItemEditor
{
	Q_OBJECT

public:

	/*!
	 *  The constructor.
	 *
	 *    @param [in] component               The component being edited.
	 *    @param [in] handler                 The instance managing the library.
	 *    @param [in] addrSpace               The address space being edited.
	 *    @param [in] parameterFinder         The parameter finder.
	 *    @param [in] expressionFormatter     The expression formatter.
     *    @param [in] expressionParser        The expression parser to use.
     *    @param [in] blockInterface          Interface for address blocks.
	 *    @param [in] parent                  The owner of this editor.
	 */
    AddressSpaceEditor(QSharedPointer<AL_IPXACTModels::Component> component,
        AL_KactusAPI::LibraryInterface* handler,
        QSharedPointer<AL_IPXACTModels::AddressSpace> addrSpace,
        QSharedPointer <AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer <AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        AL_KactusAPI::AddressBlockInterface* blockInterface,
        QWidget* parent = 0);

	//! The destructor.
	virtual ~AddressSpaceEditor() = default;

	/*!
     *  Reload the information from the model to the editor.
	 */
	virtual void refresh();

signals:

    /*!
     *  Assign new address unit bits for address blocks.
     *
     *    @param [in] newAddressUnitBits  The new address unit bits.
     */
    void signalAssignNewAddressUnitBits(QString const& newAddressUnitBits);

    /*!
     *  Inform the address block items of a change in address unit bits.
     */
    void signalNewAddressUnitBitsForAddressSpaceChildItems();

    void signalAddressingChanged();

    void signalChildAddressingChanged(int index);

    void signalChildGraphicsChanged(int index);

protected:

	//! Handler for widget's show event.
	virtual void showEvent(QShowEvent* event);

private:

	//! No copying. No assignment.
	AddressSpaceEditor(const AddressSpaceEditor& other);
	AddressSpaceEditor& operator=(const AddressSpaceEditor& other);

    //! Sets the widget layout.
    void setupLayout();

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

	//! The address space being edited.
	QSharedPointer<AL_IPXACTModels::AddressSpace> addrSpace_;

	//! The editor to set the name, display name and description.
	NameGroupEditor nameEditor_;

	//! The editor to set the general settings of address space.
	AddressSpaceGeneralEditor generalEditor_;

	//! The editor to set the segments of the address space.
	SegmentEditor segmentsEditor_;

	//! The editor to set the local memory map.
	LocalMemoryMapEditor localMemMapEditor_;
};


} // namespace AL_UI
