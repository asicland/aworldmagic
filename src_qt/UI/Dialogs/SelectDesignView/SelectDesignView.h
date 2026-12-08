#pragma once

#include <UI/BuildOptionsH.h>

class QWidget;

namespace AL_UI2
{

    /*!
     * Open the chip Select Design View card.
     * Added: 12.10.2026
     *
     * Shows an error card when no project directory is open.
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [out] componentVlnv Selected component. Cleared on Cancel or when no project is open.
     * @param [out] viewName Selected view name. Cleared on Cancel or when no project is open.
     * @param [out] generateVerilog Generate Verilog checkbox. Cleared to false on Cancel or when no project is open.
     * @return True when Select closed the card.
     */
    // Changed: 08.12.2026 — Return the Generate Verilog checkbox through generateVerilog.
    // Changed: 12.10.2026 — Return the Legacy checkbox through generateVerilog.
    AL_UI2_EXPORT bool SelectDesignViewChip(QWidget* owner, VLNV* componentVlnv, QString* viewName, bool* generateVerilog);

    /*!
     * Open the platform Select Design View card.
     * Added: 12.10.2026
     *
     * Shows an error card when no project directory is open.
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [out] componentVlnv Selected component. Cleared on Cancel or when no project is open.
     * @param [out] viewName Selected view name. Cleared on Cancel or when no project is open.
     * @param [out] generateVerilog Generate Verilog checkbox. Cleared to false on Cancel or when no project is open.
     * @return True when Select closed the card.
     */
    // Changed: 08.12.2026 — Return the Generate Verilog checkbox through generateVerilog.
    // Changed: 12.10.2026 — Return the Legacy checkbox through generateVerilog.
    AL_UI2_EXPORT bool SelectDesignViewPlatform(QWidget* owner, VLNV* componentVlnv, QString* viewName, bool* generateVerilog);

    /*!
     * Open the system Select Design View card.
     * Added: 12.10.2026
     *
     * Shows an error card when no project directory is open.
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [out] componentVlnv Selected component. Cleared on Cancel or when no project is open.
     * @param [out] viewName Selected view name. Cleared on Cancel or when no project is open.
     * @param [out] generateVerilog Generate Verilog checkbox. Cleared to false on Cancel or when no project is open.
     * @return True when Select closed the card.
     */
    // Changed: 08.12.2026 — Return the Generate Verilog checkbox through generateVerilog.
    // Changed: 12.10.2026 — Return the Legacy checkbox through generateVerilog.
    AL_UI2_EXPORT bool SelectDesignViewSystem(QWidget* owner, VLNV* componentVlnv, QString* viewName, bool* generateVerilog);

}
