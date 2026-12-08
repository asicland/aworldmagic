#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: InterfaceModeSelector.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 15.06.2012
//
// Description:
// The editor to select an interface mode for bus interface within a component.
//-----------------------------------------------------------------------------

#include "InterfaceModeSelector.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: InterfaceModeSelector::InterfaceModeSelector()
    // Changed: 10.09.2026 — Use setMode (text) instead of setCurrentIndex(INTERFACE_MODE_COUNT).
    //-----------------------------------------------------------------------------
    InterfaceModeSelector::InterfaceModeSelector(QWidget* parent, General::InterfaceMode mode, bool showMonitor):
    QComboBox(parent),
        showMonitor_(showMonitor)
    {
        initialize();

        // Changed: 10.09.2026 — Avoid invalid index when mode is INTERFACE_MODE_COUNT.
        setMode(mode);
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceModeSelector::~InterfaceModeSelector()
    //-----------------------------------------------------------------------------
    InterfaceModeSelector::~InterfaceModeSelector()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceModeSelector::initialize()
    // Changed: 10.09.2026 — QStringLiteral items; no blank entry; no AdjustToContents (popup width).
    // Changed: 10.09.2026 — Emit modeSelected from activated, not currentTextChanged→setMode loop.
    //-----------------------------------------------------------------------------
    void InterfaceModeSelector::initialize()
    {
        setEditable(false);

        // Changed: 10.09.2026 — AdjustToContents with short/empty labels collapsed the drop-down.
        setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        setMinimumContentsLength(14);

        addItem(QStringLiteral("master"));
        addItem(QStringLiteral("slave"));
        addItem(QStringLiteral("system"));
        addItem(QStringLiteral("mirroredMaster"));
        addItem(QStringLiteral("mirroredSlave"));
        addItem(QStringLiteral("mirroredSystem"));
        if (showMonitor_)
        {
            addItem(QStringLiteral("monitor"));
        }

        connect(this, QOverload<int>::of(&QComboBox::activated), this, [this](int) {
            emit modeSelected(selected());
        });

        setProperty("mandatoryField", true);
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceModeSelector::setMode()
    // Changed: 10.09.2026 — setCurrentText / index -1 for undefined (no invalid enum index).
    //-----------------------------------------------------------------------------
    void InterfaceModeSelector::setMode(const General::InterfaceMode mode)
    {
        if (!showMonitor_ && mode == General::MONITOR)
        {
            return;
        }

        QSignalBlocker blocker(this);

        if (mode == General::INTERFACE_MODE_COUNT)
        {
            setCurrentIndex(-1);
            return;
        }

        QString const modeText = General::interfaceMode2Str(mode);
        if (modeText.isEmpty() || modeText == QStringLiteral("undefined"))
        {
            setCurrentIndex(-1);
            return;
        }

        int const index = findText(modeText, Qt::MatchFixedString);
        setCurrentIndex(index);
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceModeSelector::setMode()
    // Changed: 10.09.2026 — Resolve by text; emit modeSelected via str2Interfacemode.
    //-----------------------------------------------------------------------------
    void InterfaceModeSelector::setMode(QString const& modeName)
    {
        QSignalBlocker blocker(this);

        QString const resolvedName =
            (modeName.compare(QStringLiteral("undefined"), Qt::CaseInsensitive) == 0)
                ? QString()
                : modeName.trimmed();

        if (resolvedName.isEmpty())
        {
            setCurrentIndex(-1);
            emit modeSelected(General::INTERFACE_MODE_COUNT);
            return;
        }

        int const index = findText(resolvedName, Qt::MatchFixedString);
        setCurrentIndex(index);
        if (index >= 0)
        {
            emit modeSelected(General::str2Interfacemode(resolvedName, General::INTERFACE_MODE_COUNT));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceModeSelector::selected()
    // Changed: 10.09.2026 — Resolve from currentText; do not cast combo index to InterfaceMode.
    //-----------------------------------------------------------------------------
    General::InterfaceMode InterfaceModeSelector::selected() const
    {
        if (currentIndex() < 0 || currentText().isEmpty())
        {
            return General::INTERFACE_MODE_COUNT;
        }
        return General::str2Interfacemode(currentText(), General::INTERFACE_MODE_COUNT);
    }

}; // end of 'namespace AL_UI'
