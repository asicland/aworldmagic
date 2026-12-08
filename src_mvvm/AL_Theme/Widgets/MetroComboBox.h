#pragma once

#include <AL_Theme/BuildOptionsH.h>

class QComboBox;
class QLabel;
class QToolButton;

/*!
 * MahApps ComboBox with floating watermark and clear button (sample ComboBox type 4).
 * Changed: 10.09.2026 — Inner combo paints a visible chevron and keeps the popup list below.
 * Changed: 11.09.2026 — setFocusProxy(inner combo) so dialog Tab order reaches the control.
 * Changed: 11.09.2026 — Paint Accent focus border (match MetroLineEdit).
 * Added: 31.08.2026
 */
class AL_THEME_EXPORT MetroComboBox : public QWidget
{
    Q_OBJECT

public:
    explicit MetroComboBox(QWidget* parent = nullptr);

    QComboBox* ComboBox() const { return _ComboBox; }

    /*!
     * Set the floating / placeholder watermark text.
     * Added: 31.08.2026
     */
    void SetWatermark(QString const& text);

    /*!
     * Enable the two-line floating watermark layout (36px height).
     * Added: 31.08.2026
     */
    void SetFloatingWatermark(bool enabled);

    /*!
     * Show MahApps PART_ClearText when an item is selected.
     * Added: 31.08.2026
     */
    void SetClearButton(bool enabled);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void showEvent(QShowEvent* event) override;

private:
    void ClearSelection();
    void UpdateFloatingLabel();
    void UpdateFloatingLabelStyle();
    void UpdateClearButton();
    void UpdateComboPadding();
    void UpdateOverlayGeometry();

    //! Inner non-editable combo. Added: 31.08.2026
    QComboBox* _ComboBox;
    //! Clear (x) overlay on the combo. Added: 31.08.2026
    QToolButton* _ClearButton;
    //! Accent floating watermark label. Added: 31.08.2026
    QLabel* _FloatingLabel;
    //! When true, clear is shown for a selected index. Added: 31.08.2026
    bool _ClearButtonEnabled;
    //! Two-line floating watermark layout. Added: 31.08.2026
    bool _FloatingWatermark;

private slots:
    void slotClearClicked();
    void slotCurrentIndexChanged(int index);
};
