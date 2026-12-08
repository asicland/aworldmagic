#include <UI/BuildOptions.h>
#include <AL_Comm/Props/Project/Default_sim.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>

#include "MetroMakeTestBenchOptionDialog.h"

namespace AL_UI2
{

//-----
// Function: MetroMakeTestBenchOptionDialog::MetroMakeTestBenchOptionDialog()
// Date: 20.11.2026
// Four file-sync checkboxes loaded from Default_sim, plus OK and Cancel.
//-----
MetroMakeTestBenchOptionDialog::MetroMakeTestBenchOptionDialog(
    QWidget* parent,
    MetroDialogSettings const& settings)
    : MetroBaseDialog(parent, settings)
    , _SyncAwmFile(nullptr)
    , _SyncDesignFile(nullptr)
    , _SyncSimFile(nullptr)
    , _SyncToolFile(nullptr)
    , _Accepted(false)
{
    SetTitle(QStringLiteral("Make TestBench Options"));
    SetupForm();
}

//-----
// Function: MetroMakeTestBenchOptionDialog::Exec()
// Date: 20.11.2026
// Modal Metro host. OK has already written the four options before this returns.
//-----
bool MetroMakeTestBenchOptionDialog::Exec(QWidget* owner)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("OK");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;
    settings.ContentSideMarginPx = 16;

    auto* dialog = new MetroMakeTestBenchOptionDialog(nullptr, settings);
    auto* window = new MetroWidgetDialog(owner);
    window->SetShrinkToHintOnCenter(false);
    window->SetDialog(dialog);
    window->CenterOnOwner();
    QObject::connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    window->exec();

    bool const accepted = dialog->Accepted();
    window->deleteLater();
    return accepted;
}

//-----
// Function: MetroMakeTestBenchOptionDialog::SetupForm()
// Date: 20.11.2026
// Loads each checkbox from Default_sim. OK and Cancel close the card.
//-----
void MetroMakeTestBenchOptionDialog::SetupForm()
{
    QWidget* host = ContentHost();
    auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
    if (!rootLayout)
    {
        rootLayout = new QVBoxLayout(host);
    }
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(10);

    _SyncAwmFile = new QCheckBox(QStringLiteral("Sync AWM files"), host);
    _SyncDesignFile = new QCheckBox(QStringLiteral("Sync Design files"), host);
    _SyncSimFile = new QCheckBox(QStringLiteral("Sync Simulation files"), host);
    _SyncToolFile = new QCheckBox(QStringLiteral("Sync Tool files"), host);

    _SyncAwmFile->setChecked(AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncAwmFile());
    _SyncDesignFile->setChecked(AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncDesignFile());
    _SyncSimFile->setChecked(AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncSimFile());
    _SyncToolFile->setChecked(AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncToolFile());

    rootLayout->addWidget(_SyncAwmFile);
    rootLayout->addWidget(_SyncDesignFile);
    rootLayout->addWidget(_SyncSimFile);
    rootLayout->addWidget(_SyncToolFile);

    auto* buttonRow = new QWidget(host);
    auto* buttonLayout = new QHBoxLayout(buttonRow);
    buttonLayout->setContentsMargins(0, 16, 0, 16);
    buttonLayout->setSpacing(8);
    buttonLayout->addStretch(1);

    auto* okButton = CreateDialogButton(_Settings.AffirmativeButtonText, false);
    buttonLayout->addWidget(okButton);
    connect(okButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });

    auto* cancelButton = CreateDialogButton(_Settings.NegativeButtonText, false);
    buttonLayout->addWidget(cancelButton);
    connect(cancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

    rootLayout->addWidget(buttonRow);
}

//-----
// Function: MetroMakeTestBenchOptionDialog::OnAffirmative()
// Date: 20.11.2026
// Writes the four Make TestBench file-sync options, then closes the card.
//-----
void MetroMakeTestBenchOptionDialog::OnAffirmative()
{
    AL_Comm::Props::Project::Default_sim::Set_MakeTbOption_SyncAwmFile(_SyncAwmFile->isChecked());
    AL_Comm::Props::Project::Default_sim::Set_MakeTbOption_SyncDesignFile(_SyncDesignFile->isChecked());
    AL_Comm::Props::Project::Default_sim::Set_MakeTbOption_SyncSimFile(_SyncSimFile->isChecked());
    AL_Comm::Props::Project::Default_sim::Set_MakeTbOption_SyncToolFile(_SyncToolFile->isChecked());
    _Accepted = true;
    emit signalFinished();
}

//-----
// Function: MetroMakeTestBenchOptionDialog::OnCancel()
// Date: 20.11.2026
// Closes the card without writing the user ini.
//-----
void MetroMakeTestBenchOptionDialog::OnCancel()
{
    _Accepted = false;
    emit signalFinished();
}

}
