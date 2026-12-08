//-----------------------------------------------------------------------------
// File: BusDefGroup.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (BusDefinitionEditorEx2)
// Description:
// BusDefGroup contains elements to set the properties of a Bus Definition.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/Editor/BusDefinitionEditorEx2/SystemGroupListEditor.h>

namespace AL_UI
{
    class VLNVDisplayer;
    class VLNVEditor;
}

namespace AL_UI_BUSDEF_EDITOR
{

//-----------------------------------------------------------------------------
//! BusDefGroup contains elements to set the properties of a Bus Definition.
//-----------------------------------------------------------------------------
// Changed: 11.09.2026 — AL_UI_EXPORT so Linux CONFIG+=plugin (-fvisibility=hidden)
// exports the Q_OBJECT vtable used by BusDefinitionEditor in libUI.so.
class AL_UI_EXPORT BusDefGroup : public QWidget
{
    Q_OBJECT

public:

    /*!
     * The constructor.
     * Added: 04.09.2026
     *
     * @param [in] libraryHandler Interface to the library.
     * @param [in] parent         The owner of this widget.
     */
    BusDefGroup(AL_KactusAPI::LibraryInterface* libraryHandler, QWidget* parent);

    //! The destructor.
    virtual ~BusDefGroup() = default;

    /*!
     * Set the bus definition that is being edited.
     * Added: 04.09.2026
     *
     * @param [in] busDef The bus definition.
     */
    void setBusDef(QSharedPointer<AL_IPXACTModels::BusDefinition> busDef);

private:

    BusDefGroup(const BusDefGroup& other);
    BusDefGroup& operator=(const BusDefGroup& other);

    void setupLayout();
    void setupExtendedBus();
    QSharedPointer<const AL_IPXACTModels::BusDefinition> getExtendedBus(
        QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition) const;
    void extendBusDefinition(QSharedPointer<const AL_IPXACTModels::BusDefinition> extendedBus);
    void removeSystemGroupsFromExtendedDefinition();
    void removeBusExtension();

    //! The library interface. Added: 04.09.2026
    AL_KactusAPI::LibraryInterface* library_;

    //! The bus definition to edit. Added: 04.09.2026
    QSharedPointer<AL_IPXACTModels::BusDefinition> busDef_;

    //! Check box to set the direct connection option. Added: 04.09.2026
    QCheckBox directConnection_;

    //! Check box to set the broadcast option. Added: 04.09.2026
    QCheckBox isBroadcast_;

    //! Check box to set the is addressable option. Added: 04.09.2026
    QCheckBox isAddressable_;

    //! Editor to set the maximum number of masters. Added: 04.09.2026
    QLineEdit maxMastersEditor_;

    //! Editor to set the maximum number of slaves. Added: 04.09.2026
    QLineEdit maxSlavesEditor_;

    //! Editor for system group names. Added: 04.09.2026
    SystemGroupListEditor systemGroupEditor_;

    //! Editor for bus definition description. Added: 04.09.2026
    QPlainTextEdit descriptionEditor_;

    //! Display for the bus definition VLNV (replaces DocumentNameGroupEditor). Added: 04.09.2026
    AL_UI::VLNVDisplayer* vlnvDisplay_;

    //! Editor for the bus definition extension. Added: 04.09.2026
    AL_UI::VLNVEditor* extendEditor_;

signals:

    //! Emitted when user changes the state of one of the elements.
    void contentChanged();

private slots:

    void onDirectConnectionChanged(bool checked);
    void onIsBroadcastChanged(bool checked);
    void onIsAddressableChanged(bool checked);
    void onMastersChanged();
    void onSlavesChanged();
    void onSystemNamesChanged();
    void onDescriptionChanged();
    void onExtendChanged();
};

} // namespace AL_UI_BUSDEF_EDITOR

