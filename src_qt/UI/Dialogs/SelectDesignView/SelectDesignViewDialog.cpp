#include <UI/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Theme/Widgets/MetroListBox.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>

#include "SelectDesignViewDialog.h"

namespace AL_UI2
{

    //-----
    // Function: SelectDesignViewDialog::SelectDesignViewDialog()
    // Date: 12.10.2026
    // Component list and view list with Select / Cancel and a reserved error line.
    //-----
    SelectDesignViewDialog::SelectDesignViewDialog(QWidget* parent,
        MetroDialogSettings const& settings,
        QString const& libraryName)
        : MetroBaseDialog(parent, settings)
        , _LibraryName(libraryName)
        , _ComponentList(nullptr)
        , _ViewList(nullptr)
        , _GenerateVerilogCheck(nullptr)
        , _ErrorLabel(nullptr)
        , _SelectedVlnv()
        , _SelectedView()
        , _GenerateVerilog(false)
        , _Accepted(false)
    {
        SetTitle(QStringLiteral("Select Design View"));

        auto* bodyLayout = qobject_cast<QVBoxLayout*>(ContentHost()->layout());

        auto* listRow = new QWidget(ContentHost());
        auto* listLayout = new QHBoxLayout(listRow);
        listLayout->setContentsMargins(0, 0, 0, 0);
        listLayout->setSpacing(8);

        _ComponentList = new MetroListBox(listRow);
        _ComponentList->setMinimumSize(240, 280);
        _ViewList = new MetroListBox(listRow);
        _ViewList->setMinimumSize(240, 280);
        listLayout->addWidget(_ComponentList, 1);
        listLayout->addWidget(_ViewList, 1);
        bodyLayout->addWidget(listRow, 1);

        // Changed: 08.12.2026 — Generate Verilog replaces Legacy and starts checked.
        // Changed: 12.10.2026 — Legacy checkbox sits above the inline error and starts unchecked.
        _GenerateVerilogCheck = new QCheckBox(QStringLiteral("Generate Verilog"), ContentHost());
        _GenerateVerilogCheck->setChecked(true);
        bodyLayout->addWidget(_GenerateVerilogCheck);

        _ErrorLabel = new QLabel(ContentHost());
        _ErrorLabel->setStyleSheet(QStringLiteral("color: #E81123;"));
        _ErrorLabel->setWordWrap(true);
        _ErrorLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        _ErrorLabel->setMinimumHeight(24);
        _ErrorLabel->clear();
        bodyLayout->addWidget(_ErrorLabel);

        auto* buttonRow = new QWidget(ContentHost());
        auto* buttonLayout = new QHBoxLayout(buttonRow);
        buttonLayout->setContentsMargins(0, 16, 0, 16);
        buttonLayout->setSpacing(8);
        buttonLayout->addStretch(1);

        auto* selectButton = CreateDialogButton(settings.AffirmativeButtonText, false);
        buttonLayout->addWidget(selectButton);
        connect(selectButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });

        auto* cancelButton = CreateDialogButton(settings.NegativeButtonText, false);
        buttonLayout->addWidget(cancelButton);
        connect(cancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

        bodyLayout->addWidget(buttonRow);

        LoadComponents();
        connect(_ComponentList, &QListWidget::currentRowChanged,
            this, &SelectDesignViewDialog::slotComponentCurrentRowChanged);
        connect(_ViewList, &QListWidget::currentRowChanged,
            this, &SelectDesignViewDialog::slotViewCurrentRowChanged);
    }

    //-----
    // Function: SelectDesignViewDialog::LoadComponents()
    // Date: 12.10.2026
    // List Project Design COMPONENT documents whose library matches the child.
    //-----
    void SelectDesignViewDialog::LoadComponents()
    {
        _Components.clear();
        QStringList labels;
        AL_KactusAPI::ProjectDesignHandler* handler = AL_KactusAPI::ProjectDesignHandler::getInstance();
        if (handler != nullptr)
        {
            for (VLNV const& vlnv : handler->getAllVLNVs())
            {
                if (vlnv.getType() == VLNV::COMPONENT && vlnv.getLibrary() == _LibraryName)
                {
                    _Components.append(vlnv);
                    labels.append(vlnv.toString());
                }
            }
        }

        if (_ComponentList != nullptr)
        {
            _ComponentList->SetItems(labels);
        }
    }

    //-----
    // Function: SelectDesignViewDialog::SetErrorMessage()
    // Date: 12.10.2026
    // Fill the reserved line above Select. An empty string keeps the height.
    //-----
    void SelectDesignViewDialog::SetErrorMessage(QString const& message)
    {
        if (_ErrorLabel != nullptr)
        {
            _ErrorLabel->setText(message);
        }
    }

    //-----
    // Function: SelectDesignViewDialog::Finish()
    // Date: 12.10.2026
    // Snapshot the selection, then close the MetroWidgetDialog host.
    //-----
    void SelectDesignViewDialog::Finish(bool accepted)
    {
        _Accepted = accepted;
        if (!accepted)
        {
            _SelectedVlnv = VLNV();
            _SelectedView.clear();
            // Changed: 08.12.2026 — Cancel does not keep Generate Verilog.
            // Changed: 12.10.2026 — Cancel does not keep the Legacy checkbox.
            _GenerateVerilog = false;
        }
        emit signalFinished();
    }

    //-----
    // Function: SelectDesignViewDialog::OnAffirmative()
    // Date: 12.10.2026
    // Require one component row and one view row. Otherwise keep the card open.
    //-----
    void SelectDesignViewDialog::OnAffirmative()
    {
        int const componentRow = _ComponentList != nullptr ? _ComponentList->currentRow() : -1;
        int const viewRow = _ViewList != nullptr ? _ViewList->currentRow() : -1;
        QListWidgetItem* viewItem = (viewRow >= 0 && _ViewList != nullptr) ? _ViewList->currentItem() : nullptr;
        if (componentRow < 0 || componentRow >= _Components.size() || viewItem == nullptr)
        {
            SetErrorMessage(QStringLiteral("Select a component and a view."));
            return;
        }

        _SelectedVlnv = _Components.at(componentRow);
        _SelectedView = viewItem->text();
        // Changed: 08.12.2026 — Capture Generate Verilog before the host closes the card.
        // Changed: 12.10.2026 — Capture Legacy before the host closes the card.
        _GenerateVerilog = _GenerateVerilogCheck != nullptr && _GenerateVerilogCheck->isChecked();
        SetErrorMessage(QString());
        Finish(true);
    }

    //-----
    // Function: SelectDesignViewDialog::OnCancel()
    // Date: 12.10.2026
    // Cancel and Esc drop the selection.
    //-----
    void SelectDesignViewDialog::OnCancel()
    {
        Finish(false);
    }

    //-----
    // Function: SelectDesignViewDialog::slotComponentCurrentRowChanged()
    // Date: 12.10.2026
    // Show that component's view names and leave the view list unselected.
    //-----
    void SelectDesignViewDialog::slotComponentCurrentRowChanged(int row)
    {
        QStringList viewNames;
        if (row >= 0 && row < _Components.size())
        {
            AL_KactusAPI::ProjectDesignHandler* handler = AL_KactusAPI::ProjectDesignHandler::getInstance();
            if (handler != nullptr)
            {
                QSharedPointer<AL_IPXACTModels::Component const> component =
                    handler->getModelReadOnly(_Components.at(row))
                        .dynamicCast<AL_IPXACTModels::Component const>();
                if (component)
                {
                    viewNames = component->getViewNames();
                }
            }
        }

        if (_ViewList != nullptr)
        {
            _ViewList->SetItems(viewNames);
        }
        SetErrorMessage(QString());
    }

    //-----
    // Function: SelectDesignViewDialog::slotViewCurrentRowChanged()
    // Date: 12.10.2026
    // A chosen view clears the inline error left by Select.
    //-----
    void SelectDesignViewDialog::slotViewCurrentRowChanged(int row)
    {
        if (row >= 0)
        {
            SetErrorMessage(QString());
        }
    }

    //-----
    // Function: SelectDesignViewDialogChip::SelectDesignViewDialogChip()
    // Date: 12.10.2026
    // Child passes the chip library name into the base dialog.
    //-----
    SelectDesignViewDialogChip::SelectDesignViewDialogChip(QWidget* parent, MetroDialogSettings const& settings)
        : SelectDesignViewDialog(parent, settings, AwmConst::Inst()->GetDesignVlnvLibraryName_chip())
    {
    }

    //-----
    // Function: SelectDesignViewDialogPlatform::SelectDesignViewDialogPlatform()
    // Date: 12.10.2026
    // Child passes the platform library name into the base dialog.
    //-----
    SelectDesignViewDialogPlatform::SelectDesignViewDialogPlatform(QWidget* parent, MetroDialogSettings const& settings)
        : SelectDesignViewDialog(parent, settings, AwmConst::Inst()->GetDesignVlnvLibraryName_platform())
    {
    }

    //-----
    // Function: SelectDesignViewDialogSystem::SelectDesignViewDialogSystem()
    // Date: 12.10.2026
    // Child passes the system library name into the base dialog.
    //-----
    SelectDesignViewDialogSystem::SelectDesignViewDialogSystem(QWidget* parent, MetroDialogSettings const& settings)
        : SelectDesignViewDialog(parent, settings, AwmConst::Inst()->GetDesignVlnvLibraryName_system())
    {
    }

}
