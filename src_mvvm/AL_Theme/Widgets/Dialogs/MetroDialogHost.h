#pragma once

#include <AL_Theme/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroDialogTypes.h>

class MetroBaseDialog;
class QAbstractAnimation;
class QVBoxLayout;

/*!
 * Full-window dim painted with animated alpha (no QGraphicsOpacityEffect).
 * Added: 31.08.2026
 */
class AL_THEME_EXPORT MetroDimLayer : public QWidget
{
public:
    explicit MetroDimLayer(QWidget* parent = nullptr);

    void SetOpacity(double value);
    double Opacity() const { return _Opacity; }

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    //! 0..0.7 MahApps OverlayOpacity. Added: 31.08.2026
    double _Opacity;
};

/*!
 * In-window overlay host (MahApps DialogManager + PART_OverlayBox).
 * Added: 31.08.2026
 *
 * Not a QDialog. Dim + stacked cards live as children of the owner window.
 */
class AL_THEME_EXPORT MetroDialogHost : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double dimOpacity READ DimOpacity WRITE SetDimOpacity)
    Q_PROPERTY(double cardSlideY READ CardSlideY WRITE SetCardSlideY)

public:
    explicit MetroDialogHost(QWidget* windowParent);

    /*!
     * Return the existing host on owner, or create one and filter resize.
     * Added: 31.08.2026
     */
    static MetroDialogHost* EnsureOn(QWidget* owner);

    void SetShowDialogsOverTitleBar(bool value);
    bool ShowDialogsOverTitleBar() const { return _ShowDialogsOverTitleBar; }

    double DimOpacity() const;
    void SetDimOpacity(double value);

    double CardSlideY() const { return _CardSlideY; }
    void SetCardSlideY(double value);

    /*!
     * Recompute overlay geometry (full window vs below TitleBar+Menu).
     * Added: 31.08.2026
     */
    void UpdateGeometryFromWindow();

    /*!
     * Re-apply Theme/Accent colors on stacked dialogs after a theme change.
     * Added: 31.08.2026
     */
    void RefreshTheme();

    /*!
     * Show a Metro card on this host (non-blocking fade-in).
     * Added: 31.08.2026
     */
    void ShowCard(MetroBaseDialog* dialog);

    void HideDialog(MetroBaseDialog* dialog);

    /*!
     * Block until the card emits signalFinished, then hide it.
     * Added: 31.08.2026
     */
    void WaitUntilFinished(MetroBaseDialog* dialog);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void PushDialog(MetroBaseDialog* dialog, bool animateShow);
    void PopDialog(MetroBaseDialog* dialog, bool animateHide);
    void FinishPopDialog(MetroBaseDialog* dialog);
    void ShowDim(bool animate);
    void StopDimAnimation();
    QAbstractAnimation* StartDimAnimation(double from, double to, bool animate);
    QAbstractAnimation* StartCardSlide(double from, double to, bool animate, int startDelayMs);

    //! Semi-transparent click-blocking dim. Added: 31.08.2026
    MetroDimLayer* _DimLayer;
    //! Container for the active dialog card. Added: 31.08.2026
    QWidget* _ActiveContainer;
    //! Layout of the active container (stretch / dialog / stretch). Added: 31.08.2026
    QVBoxLayout* _ActiveLayout;
    //! Container for stacked (inactive) dialogs under the dim. Added: 31.08.2026
    QWidget* _InactiveContainer;
    //! Currently shown dialog. Added: 31.08.2026
    MetroBaseDialog* _ActiveDialog;
    //! Dialogs parked while a nested dialog is open. Added: 31.08.2026
    QList<MetroBaseDialog*> _InactiveDialogs;
    //! Cover TitleBar when true (MahApps default). Added: 31.08.2026
    bool _ShowDialogsOverTitleBar;
    //! Running dim QPropertyAnimation. Added: 31.08.2026
    QAbstractAnimation* _DimAnimation;
    //! Current card slide offset in px. Added: 31.08.2026
    double _CardSlideY;
    //! Running card slide animation. Added: 31.08.2026
    QAbstractAnimation* _CardSlideAnimation;
    //! True while an async hide fade is in progress. Added: 31.08.2026
    bool _PopInProgress;
};
