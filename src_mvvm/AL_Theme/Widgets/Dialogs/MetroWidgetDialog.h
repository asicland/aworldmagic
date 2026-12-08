#pragma once

#include <AL_Theme/BuildOptionsH.h>

class MetroBaseDialog;

/*!
 * QDialog host for Metro cards: no DIM, Accent frame, exec()/open().
 * Added: 31.08.2026
 * Changed: 31.08.2026 — Default chrome is a 2px Accent ring; the card uses Theme fill.
 *
 * Sample Dialogs (QtThemaAccectSample) counterpart. Linux/X11 overlay DIM is
 * too slow; this window keeps Metro chrome on a QDialog.
 */
class AL_THEME_EXPORT MetroWidgetDialog : public QDialog
{
    Q_OBJECT

public:
    explicit MetroWidgetDialog(QWidget* owner);

    /*!
     * Host a MetroBaseDialog card and size the QDialog to its hint.
     * Added: 31.08.2026
     */
    void SetDialog(MetroBaseDialog* dialog);

    /*!
     * Center this QDialog on the owner window.
     * Added: 31.08.2026
     */
    void CenterOnOwner();

    /*!
     * When true (default), CenterOnOwner() calls adjustSize() before move/clamp.
     * Added: 04.09.2026
     *
     * Busy cards set false so SetDialog() 640x160 is not shrunk back to sizeHint.
     *
     * @param [in] shrink True to keep ExecCard / Progress Show behavior.
     */
    void SetShrinkToHintOnCenter(bool shrink);

    /*!
     * Show card in a modal QDialog until signalFinished, then delete the window.
     * Added: 31.08.2026
     *
     * @param [in] owner  Parent window (typically MainWindow).
     * @param [in] dialog Card that emits signalFinished on Create/Cancel.
     */
    static void ExecCard(QWidget* owner, MetroBaseDialog* dialog);

private:
    /*!
     * Accent frame around the hosted card (layout inset + Accent fill).
     * Changed: 31.08.2026 — Theme (window-colored) cards need a visible Accent ring.
     * Added: 31.08.2026
     */
    void ApplyAccentChrome();

    //! Owner used for centering and default width. Added: 31.08.2026
    QWidget* _Owner;
    //! Hosted Metro card; recolored when Accent changes. Added: 31.08.2026
    MetroBaseDialog* _Dialog;
    //! True: CenterOnOwner adjustSize (New Project / Import Show). Added: 04.09.2026
    bool _ShrinkToHintOnCenter;

protected:
    /*!
     * Swallow Enter/Return so QDialog does not click a default button.
     * Added: 10.09.2026
     */
    void keyPressEvent(QKeyEvent* event) override;

public slots:
    void slotThemeChanged();
};
