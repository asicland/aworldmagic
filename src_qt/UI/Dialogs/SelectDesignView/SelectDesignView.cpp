#include <UI/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>

#include "SelectDesignView.h"
#include "SelectDesignViewDialog.h"

namespace AL_UI2
{

namespace
{

    //-----
    // Function: ClearSelectDesignViewResult()
    // Changed: 08.12.2026 — Clear generateVerilog. Cancel stays false.
    // Changed: 12.10.2026 — Also clear generateVerilog.
    // Date: 12.10.2026
    // Drop a previous VLNV and view before the card opens or when it is canceled.
    //-----
    void ClearSelectDesignViewResult(VLNV* componentVlnv, QString* viewName, bool* generateVerilog)
    {
        if (componentVlnv != nullptr)
        {
            *componentVlnv = VLNV();
        }
        if (viewName != nullptr)
        {
            viewName->clear();
        }
        if (generateVerilog != nullptr)
        {
            *generateVerilog = false;
        }
    }

    //-----
    // Function: IsProjectDirectoryOpen()
    // Date: 12.10.2026
    // Same open-project test as ProjectExporter: a non-empty existing project directory.
    //-----
    bool IsProjectDirectoryOpen()
    {
        QSharedPointer<AL_Comm::Props::Project::Default const> project =
            AwmProperties::Inst()->Project_Default();
        QString const sourcePath = project ? project->Dir() : QString();
        return !sourcePath.isEmpty() && QDir(sourcePath).exists();
    }

    //-----
    // Function: ExecSelectDesignView()
    // Changed: 08.12.2026 — Copy the Generate Verilog checkbox into generateVerilog on Select.
    // Changed: 12.10.2026 — Copy the Legacy checkbox into generateVerilog on Select.
    // Date: 12.10.2026
    // Host one child dialog. The child supplies the library name.
    //-----
    template <typename DialogType>
    bool ExecSelectDesignView(QWidget* owner, VLNV* componentVlnv, QString* viewName, bool* generateVerilog)
    {
        ClearSelectDesignViewResult(componentVlnv, viewName, generateVerilog);
        if (!IsProjectDirectoryOpen())
        {
            MetroMessageDialog::ShowError(
                owner,
                QStringLiteral("Select Design View"),
                QStringLiteral("No project is open."));
            return false;
        }

        MetroDialogSettings settings;
        settings.AffirmativeButtonText = QStringLiteral("Select");
        settings.NegativeButtonText = QStringLiteral("Cancel");
        settings.ColorScheme = EMetroDialogColorScheme::Theme;
        settings.AnimateShow = false;
        settings.AnimateHide = false;
        settings.ContentSideMarginPx = 16;

        auto* dialog = new DialogType(nullptr, settings);
        auto* window = new MetroWidgetDialog(owner);
        window->SetShrinkToHintOnCenter(false);
        window->SetDialog(dialog);
        window->CenterOnOwner();
        QObject::connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
        window->exec();

        bool const accepted = dialog->Accepted();
        if (accepted)
        {
            if (componentVlnv != nullptr)
            {
                *componentVlnv = dialog->SelectedVlnv();
            }
            if (viewName != nullptr)
            {
                *viewName = dialog->SelectedView();
            }
            if (generateVerilog != nullptr)
            {
                *generateVerilog = dialog->IsGenerateVerilog();
            }
        }
        window->deleteLater();
        return accepted;
    }

}

    //-----
    // Function: SelectDesignViewChip()
    // Changed: 12.10.2026 — Pass generateVerilog through to the chip card.
    // Date: 12.10.2026
    // Public entry that constructs SelectDesignViewDialogChip.
    //-----
    bool SelectDesignViewChip(QWidget* owner, VLNV* componentVlnv, QString* viewName, bool* generateVerilog)
    {
        return ExecSelectDesignView<SelectDesignViewDialogChip>(owner, componentVlnv, viewName, generateVerilog);
    }

    //-----
    // Function: SelectDesignViewPlatform()
    // Changed: 12.10.2026 — Pass generateVerilog through to the platform card.
    // Date: 12.10.2026
    // Public entry that constructs SelectDesignViewDialogPlatform.
    //-----
    bool SelectDesignViewPlatform(QWidget* owner, VLNV* componentVlnv, QString* viewName, bool* generateVerilog)
    {
        return ExecSelectDesignView<SelectDesignViewDialogPlatform>(owner, componentVlnv, viewName, generateVerilog);
    }

    //-----
    // Function: SelectDesignViewSystem()
    // Changed: 12.10.2026 — Pass generateVerilog through to the system card.
    // Date: 12.10.2026
    // Public entry that constructs SelectDesignViewDialogSystem.
    //-----
    bool SelectDesignViewSystem(QWidget* owner, VLNV* componentVlnv, QString* viewName, bool* generateVerilog)
    {
        return ExecSelectDesignView<SelectDesignViewDialogSystem>(owner, componentVlnv, viewName, generateVerilog);
    }

}
