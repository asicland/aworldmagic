//-----------------------------------------------------------------------------
// File: SystemGroupListEditor.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (BusDefinitionEditorEx2)
// Description:
// List editor for bus interface system groups (Ex2 / AL_UI_BUSDEF_EDITOR).
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI_BUSDEF_EDITOR
{

//-----------------------------------------------------------------------------
//! List editor for bus interface system groups.
//-----------------------------------------------------------------------------
// Changed: 11.09.2026 — AL_UI_EXPORT so Linux CONFIG+=plugin (-fvisibility=hidden)
// exports the Q_OBJECT vtable used by BusDefGroup in libUI.so.
class AL_UI_EXPORT SystemGroupListEditor : public QListWidget
{
    Q_OBJECT

public:

    /*!
     * The constructor.
     * Added: 04.09.2026
     *
     * @param [in] library Interface to the library.
     * @param [in] parent  The owner of this widget.
     */
    SystemGroupListEditor(AL_KactusAPI::LibraryInterface* library, QWidget* parent);

    //! The destructor.
    virtual ~SystemGroupListEditor() = default;

    /*!
     * Set the bus definition that is being edited.
     * Added: 04.09.2026
     *
     * @param [in] busDefinition The bus definition.
     */
    void setItems(QSharedPointer<AL_IPXACTModels::BusDefinition> busDefinition);

protected:

    virtual void contextMenuEvent(QContextMenuEvent* event);
    virtual void mouseDoubleClickEvent(QMouseEvent* event);

private:

    SystemGroupListEditor(const SystemGroupListEditor& other);
    SystemGroupListEditor& operator=(const SystemGroupListEditor& other);

    /*!
     * Get system group names from extended bus definitions.
     * Added: 04.09.2026
     */
    QStringList getExtendedSystemGroupNames(
        QSharedPointer<AL_IPXACTModels::BusDefinition> busDefinition) const;

    //! Action for creating new system group names. Added: 04.09.2026
    QAction* addAction_;

    //! Action for removing system group names. Added: 04.09.2026
    QAction* removeAction_;

    //! The library interface. Added: 04.09.2026
    AL_KactusAPI::LibraryInterface* library_;

signals:

    //! Emitted when user changes the state of one of the elements.
    void contentChanged();

private slots:

    void onAddNewAction();
    void onRemoveAction();
};

} // namespace AL_UI_BUSDEF_EDITOR

