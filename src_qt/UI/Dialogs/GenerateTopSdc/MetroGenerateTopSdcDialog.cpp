#include <UI/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Theme/Widgets/MetroListBox.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <IPXACTModels/Component/Component.h>
#include <KactusAPI/ProjectDesignHandler.h>

#include "MetroGenerateTopSdcDialog.h"

namespace AL_UI2
{
namespace
{
namespace Local
{
//-----
// Function: Local::IsProjectDirectoryOpen()
// Date: 10.12.2026
// Same open-project test as Select Design View.
//-----
bool IsProjectDirectoryOpen()
{
    QSharedPointer<AL_Comm::Props::Project::Default const> project =
        AwmProperties::Inst()->Project_Default();
    QString const sourcePath = project ? project->Dir() : QString();
    return !sourcePath.isEmpty() && QDir(sourcePath).exists();
}
}
}

//-----
// Function: MetroGenerateTopSdcDialog::MetroGenerateTopSdcDialog()
// Changed: 15.12.2026 — Title comes from the caller (SDC / Synthesis / Generate TOP SDC).
// Date: 10.12.2026
// Chip component list and view list. There is no checkbox.
//-----
MetroGenerateTopSdcDialog::MetroGenerateTopSdcDialog(
    QWidget* parent,
    MetroDialogSettings const& settings,
    QString const& title)
    : MetroBaseDialog(parent, settings)
    , _ComponentList(nullptr)
    , _ViewList(nullptr)
    , _ErrorLabel(nullptr)
    , _SelectedVlnv()
    , _SelectedView()
    , _Accepted(false)
{
    SetTitle(title);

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
        this, &MetroGenerateTopSdcDialog::slotComponentCurrentRowChanged);
    connect(_ViewList, &QListWidget::currentRowChanged,
        this, &MetroGenerateTopSdcDialog::slotViewCurrentRowChanged);
}

//-----
// Function: MetroGenerateTopSdcDialog::Exec()
// Changed: 15.12.2026 — Forwards to the titled Exec overload.
// Date: 10.12.2026
// Host the card. Cancel and a missing project leave the outputs empty.
//-----
bool MetroGenerateTopSdcDialog::Exec(QWidget* owner, VLNV* componentVlnv, QString* viewName)
{
    return Exec(
        owner,
        QStringLiteral("Select Design View for Generate TOP SDC"),
        componentVlnv,
        viewName);
}

//-----
// Function: MetroGenerateTopSdcDialog::Exec()
// Date: 15.12.2026
// Host the chip card with the caller title. Cancel leaves the outputs empty.
//-----
bool MetroGenerateTopSdcDialog::Exec(
    QWidget* owner,
    QString const& title,
    VLNV* componentVlnv,
    QString* viewName)
{
    if (componentVlnv != nullptr)
    {
        *componentVlnv = VLNV();
    }
    if (viewName != nullptr)
    {
        viewName->clear();
    }

    if (!Local::IsProjectDirectoryOpen())
    {
        MetroMessageDialog::ShowError(
            owner,
            title,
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

    auto* dialog = new MetroGenerateTopSdcDialog(nullptr, settings, title);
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
    }
    window->deleteLater();
    return accepted;
}

//-----
// Function: MetroGenerateTopSdcDialog::ExecForSdc()
// Date: 15.12.2026
// Chip card for synthesis make sdc_* targets.
//-----
bool MetroGenerateTopSdcDialog::ExecForSdc(QWidget* owner, VLNV* componentVlnv, QString* viewName)
{
    return Exec(
        owner,
        QStringLiteral("Select Design View for SDC"),
        componentVlnv,
        viewName);
}

//-----
// Function: MetroGenerateTopSdcDialog::ExecForSynthesis()
// Date: 15.12.2026
// Chip card for synthesis make syn / all / vc_sdc / sta / vc_static.
//-----
bool MetroGenerateTopSdcDialog::ExecForSynthesis(QWidget* owner, VLNV* componentVlnv, QString* viewName)
{
    return Exec(
        owner,
        QStringLiteral("Select Design View for Synthesis"),
        componentVlnv,
        viewName);
}

//-----
// Function: MetroGenerateTopSdcDialog::LoadComponents()
// Date: 10.12.2026
// List Project Design COMPONENT documents whose library is chip.
//-----
void MetroGenerateTopSdcDialog::LoadComponents()
{
    _Components.clear();
    QStringList labels;
    QString const chipLibrary = AwmConst::Inst()->GetDesignVlnvLibraryName_chip();
    AL_KactusAPI::ProjectDesignHandler* handler = AL_KactusAPI::ProjectDesignHandler::getInstance();
    if (handler != nullptr)
    {
        for (VLNV const& vlnv : handler->getAllVLNVs())
        {
            if (vlnv.getType() == VLNV::COMPONENT && vlnv.getLibrary() == chipLibrary)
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
// Function: MetroGenerateTopSdcDialog::SetErrorMessage()
// Date: 10.12.2026
// Fill the reserved line above Select.
//-----
void MetroGenerateTopSdcDialog::SetErrorMessage(QString const& message)
{
    if (_ErrorLabel != nullptr)
    {
        _ErrorLabel->setText(message);
    }
}

//-----
// Function: MetroGenerateTopSdcDialog::Finish()
// Date: 10.12.2026
// Snapshot the selection, then close the Metro host.
//-----
void MetroGenerateTopSdcDialog::Finish(bool accepted)
{
    _Accepted = accepted;
    if (!accepted)
    {
        _SelectedVlnv = VLNV();
        _SelectedView.clear();
    }
    emit signalFinished();
}

//-----
// Function: MetroGenerateTopSdcDialog::OnAffirmative()
// Date: 10.12.2026
// Require one component row and one view row. Otherwise keep the card open.
//-----
void MetroGenerateTopSdcDialog::OnAffirmative()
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
    SetErrorMessage(QString());
    Finish(true);
}

//-----
// Function: MetroGenerateTopSdcDialog::OnCancel()
// Date: 10.12.2026
// Cancel and Esc drop the selection.
//-----
void MetroGenerateTopSdcDialog::OnCancel()
{
    Finish(false);
}

//-----
// Function: MetroGenerateTopSdcDialog::slotComponentCurrentRowChanged()
// Date: 10.12.2026
// Show that component's view names and leave the view list unselected.
//-----
void MetroGenerateTopSdcDialog::slotComponentCurrentRowChanged(int row)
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
// Function: MetroGenerateTopSdcDialog::slotViewCurrentRowChanged()
// Date: 10.12.2026
// Clear the inline error when a view row is chosen.
//-----
void MetroGenerateTopSdcDialog::slotViewCurrentRowChanged(int row)
{
    if (row >= 0)
    {
        SetErrorMessage(QString());
    }
}

}
