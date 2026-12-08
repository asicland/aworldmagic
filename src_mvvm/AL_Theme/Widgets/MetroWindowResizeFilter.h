#pragma once

#include <AL_Theme/BuildOptionsH.h>

class QWidget;

/*!
 * Edge hit-test event filter enabling frameless window resize via startSystemResize.
 * Added: 27.08.2026
 *
 * Uses _IsUpdatingCursor so unsetCursor/setCursor cannot re-enter eventFilter
 * (avoids stack overflow on showMaximized).
 */
class AL_THEME_EXPORT MetroWindowResizeFilter : public QObject
{
    Q_OBJECT

public:
    explicit MetroWindowResizeFilter(QWidget* targetWindow, QObject* parent = nullptr);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    Qt::Edges HitTestEdges(QPoint const& localPos) const;
    void UpdateCursor(Qt::Edges edges);
    void ClearResizeCursor();

    //! Frameless top-level window that receives resize. Added: 27.08.2026
    QWidget* _TargetWindow;
    //! Edge thickness in device pixels for resize grip. Added: 27.08.2026
    int _BorderWidth;
    //! Blocks re-entrant eventFilter while setCursor/unsetCursor runs. Added: 27.08.2026
    bool _IsUpdatingCursor;
};
