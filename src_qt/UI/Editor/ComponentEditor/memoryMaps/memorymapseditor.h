#pragma once

#include <UI/BuildOptionsH.h>

#include "memorymapsdelegate.h"
#include <UI/Editor/ComponentEditor/ItemEditor.h>
#include <KactusAPI/ParameterFinder.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: memorymapseditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 11.04.2012
//
// Description:
// Editor for editing the memory maps of a component.
//-----------------------------------------------------------------------------





class MemoryMapsView;
class MemoryMapsModel;
class EditableTreeSortFilter;

//-----------------------------------------------------------------------------
//! Editor for editing the memory maps of a component.
//-----------------------------------------------------------------------------
class MemoryMapsEditor : public ItemEditor
{
	Q_OBJECT

public:

	//! The default height and width of the editor.
	enum Sizes
    {
		HEIGHT = 300,
		WIDTH = 700
	};

	/*!
	 *  The constructor.
	 *
     *    @param [in] mapInterface        Interface for memory maps.
	 *    @param [in] component           The component being edited.
	 *    @param [in] parameterFinder     The parameter finder.
     *    @param [in] expressionParser    The used expression parser.
	 *    @param [in] handler             The instance managing the library.
	 *    @param [in] parent              The owner of this editor.
	 */
	MemoryMapsEditor(AL_KactusAPI::MemoryMapInterface* mapInterface,
        QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
		AL_KactusAPI::LibraryInterface* handler,
        QWidget *parent = 0);
	
	//! The destructor.
	virtual ~MemoryMapsEditor();

	/*!
     *  Reload the information from the model to the editor.
	 */
	virtual void refresh();

	/*!
     *  The size hint for the editor.
	 *
	 *    @return QSize contains the size hint.
	 */
	virtual QSize sizeHint() const;

signals:

	//! Emitted when a bus interface editor should be opened.
	void signalSelectBusInterface(const QString& interfaceName);

    /*!
     *  Emitted when address unit bits are changed.
     *
     *    @param [in] memoryMapIndex   The index of the changed memory map.
     */
    void signalChangeInAddressUnitBitsOnRow(int memoryMapIndex);

    /*!
     *  Inform of the added memory remap.
     *
     *    @param [in] memoryRemapIndex        The index of the new memory remap.
     *    @param [in] parentMemoryMapName     Name of the owner of the new memory remap.
     */
    void signalMemoryRemapAdded(int memoryRemapIndex, QString const& parentMemoryMapName);

    /*!
     *  Inform of the removed memory remap.
     *
     *    @param [in] memoryRemapIndex        The index of the removed memory remap.
     *    @param [in] parentMemoryMapName     Name of the owner of the removed memory remap.
     */
    void signalMemoryRemapRemoved(int memoryRemapIndex, QString const& parentMemoryMapName);
    
    /*
     *  Informs of memory map name change.
     *
     *    @param [in] oldName     The old name.
     *    @param [in] newName     The new name.
     */
    void signalMemoryMapNameChanged(QString const& oldName, QString const& newName);

    /*
     *  Informs of memory remap name change.
     *
     *    @param [in] parentName  Name of the containing memory map.
     *    @param [in] oldName     The old name.
     *    @param [in] newName     The new name.
     */
    void signalMemoryRemapNameChanged(QString const& parentName, QString const& oldName, QString const& newName);

protected:

	//! Handler for widget's show event.
	virtual void showEvent(QShowEvent* event);

private slots:

	//! Handler for view's doubleClicked-signal.
	virtual void slotDoubleClick(const QModelIndex& index);

private:
	
	//! No copying.
	MemoryMapsEditor(const MemoryMapsEditor& other);

	//! No assignment.
	MemoryMapsEditor& operator=(const MemoryMapsEditor& other);

    /*!
     *  Gets the names of the components remap states.
     *
     *    @return A list containing all the names of the remap states.
     */
    QStringList getRemapStateNames() const;

    /*!
     *  Connect signals.
     */
    void connectSignals();

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

	//! The view to display the table.
    MemoryMapsView* view_;

	//! The proxy that does the sorting of items.
    EditableTreeSortFilter* proxy_;

	//! The model that manages the memory maps.
	MemoryMapsModel* model_;

    //! The delegate of the view.
    MemoryMapsDelegate* delegate_;

    //! Interface for memory maps.
    AL_KactusAPI::MemoryMapInterface* interface_;

    //! AL_IPXACTModels::Component containing the memory maps.
    QSharedPointer<AL_IPXACTModels::Component> component_;
};


} // namespace AL_UI
