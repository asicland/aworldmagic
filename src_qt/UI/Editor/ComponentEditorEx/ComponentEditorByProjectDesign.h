//-----------------------------------------------------------------------------
// File: ComponentEditorByProjectDesign.h
//-----------------------------------------------------------------------------
// Project: AWM
// Author: P.H.G
// Date: 17.07.2024
//
// Description:
// The editor to edit/packet IP-Xact components.
//-----------------------------------------------------------------------------
#pragma once

#include <UI/BuildOptionsH.h>

#include <UI/Widgets/TabDocument/TabDocument.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentTreeView.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorTreeModel.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorGroupSlot.h>
#include <UI/Editor/ComponentEditor/treeStructure/ComponentEditorTreeSortProxyModel.h>
#include <UI/Editor/ComponentEditor/referenceCounter/ComponentParameterReferenceCounter.h>

namespace AL_UI
{
	class ComponentParameterReferenceTree;
	class ParameterReferenceTreeWindow;
	class ComponentEditorPortsItem;

	//-----------------------------------------------------------------------------
	//! The editor to edit/packet IP-Xact components.
	//-----------------------------------------------------------------------------
	class AL_UI_EXPORT ComponentEditorByProjectDesign : public TabDocument
	{
		Q_OBJECT

	public:

		/*! The constructor.
		 *
		 *      @param [in] libHandler  The instance that manages the component library.
		 *      @param [in] component   The component being edited.
		 *      @param [in] parent      Parent widget of the editor.
		 *
		 */
		ComponentEditorByProjectDesign(AL_KactusAPI::LibraryInterface* designInterface,
								 AL_KactusAPI::LibraryInterface* libHandler,
								 QSharedPointer<AL_IPXACTModels::Component> component,
								 QWidget *parent);

		//! The destructor
		~ComponentEditorByProjectDesign();

		/*! Get the VLNV that can be used to identify the component.
		 *
		 *      @return The VLNV of the component.
		*/
		virtual VLNV getIdentifyingVLNV() const;

		/*! Get the vlnv of the current component.
		 *
		 *      @return VLNV of the component being edited.
		*/
		virtual VLNV getDocumentVLNV() const;

		/*!
		 * Absolute path of this design-library component XML.
		 * Added: 19.10.2026
		 *
		 * @return Design-interface path of the identifying VLNV, or empty.
		 */
		QString DocumentXmlPath() const override;

		/*!
		 * True when this component XML is stored by the Project Library handler.
		 * Added: 30.10.2026
		 *
		 * Follows ComponentFileWriter(): a non-empty design path stays on the
		 * Project Design Open XML signal. An empty design path with a library
		 * path uses the Project Library signal.
		 *
		 * @return True when the library handler owns the file.
		 */
		bool OpenXmlUsesProjectLibrary() const override;

		/*! Check if the editor is editing a hardware implementation or not.
		 *
		 *      @return True if the component is a hardware component.
		*/
		virtual bool isHWImplementation() const;

		//! Refreshes the editor to display the changes made.
		virtual void refresh();

		/*!
		 *  Applies the current settings into use.
		 *
		 *      @param [in] settings   The settings file.
		 */
		void applySettings(QSettings& settings);

		/*!
		 *  Gets the names of all component editor items for HW component.
		 *
		 *      @return The names of the items.
		 */
		static QStringList getHwItemNames();

		/*!
		 *  Gets the names of all component editor items for SW component.
		 *
		 *      @return The names of the items.
		 */
		static QStringList getSwItemNames();

		/*!
		 *  Open item editor for a component.
		 *
		 *      @param [in] itemIdentifierChain     List of string identifying the item to be opened.
		 */
		void openItemEditor(QVector<QString> itemIdentifierChain);

		QSharedPointer<AL_IPXACTModels::Component> getComponent() const;

#ifdef __AL_AWM_MODIFY__
		QString GetCurrentSelectedPageName();
		bool IsCurrentSelectedPage_Port();
		void Port_List();

		const ComponentTreeView& NavigationView() const { return navigationView_; }
		const ComponentEditorTreeProxyModel& NavigationProxy() const { return proxy_; }

		/*!
		 * Open the bus interface port-map page and focus one logical port.
		 * Added: 04.11.2026
		 *
		 * Project Design tabs use the same jump as ComponentEditorEx. A log
		 * entry can land on the port map when this editor is already open.
		 *
		 * @param [in] busInterfaceName  Name of the bus interface item.
		 * @param [in] abstractionVlnv   Abstraction reference shown on the port-map tab.
		 * @param [in] logicalPortName   Logical port row to focus.
		 *
		 * @return True when the port-map page was opened.
		 */
		bool NavigateToBusInterfacePortMap(
			QString const& busInterfaceName,
			QString const& abstractionVlnv,
			QString const& logicalPortName);
#endif

	public slots:

		/*!
		 *  Validates the document against the IP-XACT standard.
		 *
		 *      @param [in] errorList   Error message list for reporting standard violations.
		 *
		 *      @return True if the document is valid. False if there were any violations.
		 */
		virtual bool validate(QVector<QString>& errorList);

		//! Saves the document and resets the modified state.
		virtual bool save();

		//! Saves the document as new object and resets modifies state
		virtual bool saveAs();

		/*! Set the protection state of the document.
		 *
		 *      @param [in] locked True for locked state, false for unlocked.
		 *
		*/
		virtual void setProtection(bool locked);

		/*!
		 *  Set the visibility of rows in tree view.
		 */
		void setRowVisibility(QSettings& settings);

	private slots:

		/*! This slot is called when an item is selected in the navigation tree.
		 *
		 *      @param [in] index The index identifying the item.
		 *
		*/
		void onItemActivated(const QModelIndex& index);

		/*! This slot is called when navigation tree sends a selectItem signal.
		 * 
		 * This function tells navigation view to select the index in the tree and then
		 * calls ComponentEditorByProjectDesign::onItemActivated() slot.
		 * 
		 *      @param [in] index Model index that identifies the item to select.
		 *
		*/
		void onNavigationTreeSelection(const QModelIndex& index);

		/*! This slot is called when navigation tree sends an expandItem signal.
		 * 
		 * This function tells navigation view to expand the index in the tree.
		 * 
		 *      @param [in] index Model index that identifies the item to expand.
		 *
		*/
		void onExpand(const QModelIndex& index);
    
		/*! \brief Display an error dialog to user with given text.
		 *
		 *      @param [in] message Contains the text to display in the error dialog.
		*/
		void onErrorDialog(const QString& message);

	signals:
		/*!
		 *  Opens the specific C source file of the given component.
		 *
		 *      @param [in] filename   The name of the file to open.
		 *      @param [in] component  The component containing the file.
		 */
		void openCSource(QString const& filename, QSharedPointer<AL_IPXACTModels::Component> component);

	private:

		//! No copying
		ComponentEditorByProjectDesign(const ComponentEditorByProjectDesign& other);

		//! No assignment
		ComponentEditorByProjectDesign& operator=(const ComponentEditorByProjectDesign& other);

		/*!
		 *  Creates the root item for the navigation model for the given component.
		 *
		 *      @param [in] component   The component for which to create the root item.
		 *
		 *      @return The root item for the navigation model for the component.
		 */
		QSharedPointer<ComponentEditorRootItem> createNavigationRootForComponent(QSharedPointer<AL_IPXACTModels::Component> component);

		//! Setups the editor layout.
		void setupLayout();

		/*!
		 *  Update component files of a target component.
		 *
		 *      @param [in] targetComponent     The component whose files are being updated.
		 *      @param [in] otherComponent      The other component.
		 *      @param [in] sourcePath          Source path.
		 *      @param [in] targetPath          Target path.
		 */
		void updateComponentFiles(QSharedPointer<AL_IPXACTModels::Component> targetComponent, QSharedPointer<AL_IPXACTModels::Component> otherComponent,
			QString const& sourcePath, QString const& targetPath);

		/*!
		 *  Get a list of the file names of a component.
		 *
		 *      @param [in] component   The component whose file names are being looked.
		 *
		 *      @return A list of file names contained within a component.
		 */
		QStringList getComponentFileNames(QSharedPointer<AL_IPXACTModels::Component> component) const;

		/*!
		 *  Handler that owns this component XML on disk.
		 *  Added: 24.10.2026
		 *
		 *  Project Design contains() is true for a Project Library VLNV, while
		 *  getPath() stays empty unless that file is in the design cache. Save
		 *  uses the handler whose path is the real file.
		 *
		 *      @return Design handler when it has a path, otherwise the library
		 *              handler, or null when neither has a path.
		 */
		AL_KactusAPI::LibraryInterface* ComponentFileWriter() const;

		/*!
		 *  Change the name of a single file.
		 *
		 *      @param [in] from        The original file name.
		 *      @param [in] to          The new file name.
		 *      @param [in] component   The component containing the file.
		 */
		void changeFileName(QString const& from, QString const& to, QSharedPointer<AL_IPXACTModels::Component> component) const;

		//-----------------------------------------------------------------------------
		// Data.
		//-----------------------------------------------------------------------------

		//! Design interface.
		AL_KactusAPI::LibraryInterface* designInterface_;

		//! Pointer to the instance that manages the library.
		AL_KactusAPI::LibraryInterface* libHandler_;

		//! The component being edited.
		QSharedPointer<AL_IPXACTModels::Component> component_;

		//! The splitter to contain the navigation tree.
		QSplitter navigationSplitter_;

		//! The splitter to display the editors and visualizers.
		QSplitter editorVisualizerSplitter_;

		//! The model to control the navigation view.
		ComponentEditorTreeModel navigationModel_;

		//! The tree view to navigate in the editor.
		ComponentTreeView navigationView_;

		//! The proxy model for sorting the tree items.
		ComponentEditorTreeProxyModel proxy_;

		//! The slot to display the editors in.
		ComponentEditorGroupSlot editorSlot_;

		//! The slot to display the visualizers in.
		ComponentEditorGroupSlot visualizerSlot_;

		//! Finds the specified parameter inside the component (does not include instantiations).
		QSharedPointer<AL_KactusAPI::ComponentParameterFinder> parameterFinder_;

		//! Parameter finder for all the contained parameters (includes instantiations).
		QSharedPointer<AL_KactusAPI::ComponentAndInstantiationsParameterFinder> fullParameterFinder_;

		//! The counter that increases the amount of references to parameters.
		QSharedPointer<ComponentParameterReferenceCounter> referenceCounter_;

		//! The expression formatter used to change ids to names in expressions.
		QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter_;

		//! The used expression parser.
		QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

		//! The used component validator.
		AL_KactusAPI::Validator::ComponentValidator validator_;

		//! Parameter reference tree.
		ComponentParameterReferenceTree* parameterReferenceTree_;

		//! Window for the parameter reference tree.
		ParameterReferenceTreeWindow* parameterReferenceWindow_;

#ifdef __AL_AWM_MODIFY__
		QSharedPointer<ComponentEditorPortsItem> _PortsItem;
#endif
	};

}; // end of 'namespace AL_UI'


