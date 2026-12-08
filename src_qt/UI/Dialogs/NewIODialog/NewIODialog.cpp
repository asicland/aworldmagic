#include <UI/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>

//#include <Common/SettingManager.h>
#include "UI/MessageBox/AWMMessageBox.h"
#include "NewIODialog.h"
#include "ui_NewIODialog.h"

namespace AL_UI2
{

    //-----
    // Function: NewIODialog::NewIODialog()
    // Date: 25.08.2026
    // Stores library target so accept() emits Global or Project NewBus signal.
    //-----
    NewIODialog::NewIODialog(ELibraryTarget target, QWidget *parent) :
        QDialog(parent),
        ui(new Ui::NewIODialog),
        _LibraryTarget(target)
    {
        ui->setupUi(this);

        setupLayout();

        this->setWindowTitle(tr("New I/O"));
        setMinimumWidth(420);
        adjustSize();
    }

    NewIODialog::~NewIODialog()
    {
        delete ui;
    }

    //-----------------------------------------------------------------------------
    // Function: NewIODialog::setupLayout()
    // Changed: 26.08.2026 — Subtitle by target, Create as default, live VLNV preview.
    //-----------------------------------------------------------------------------
    void NewIODialog::setupLayout()
    {
        if (_LibraryTarget == ELibraryTarget::Project)
        {
            ui->subtitleLabel_->setText(tr("Create a new Bus Definition (VLNV) in the Project Library."));
        }
        else
        {
            ui->subtitleLabel_->setText(tr("Create a new Bus Definition (VLNV) in the Global Library."));
        }

        ui->okButton_->setDefault(true);
        ui->okButton_->setAutoDefault(true);
        ui->cancelButton_->setAutoDefault(false);

        connect(ui->okButton_, &QPushButton::clicked, this, &QDialog::accept);
        connect(ui->cancelButton_, &QPushButton::clicked, this, &QDialog::reject);

        connect(ui->vendorLineEdit_, &QLineEdit::textChanged, this, &NewIODialog::slotUpdateVlnvPreview);
        connect(ui->libraryLineEdit_, &QLineEdit::textChanged, this, &NewIODialog::slotUpdateVlnvPreview);
        connect(ui->nameLineEdit_, &QLineEdit::textChanged, this, &NewIODialog::slotUpdateVlnvPreview);
        connect(ui->versionLineEdit_, &QLineEdit::textChanged, this, &NewIODialog::slotUpdateVlnvPreview);

        slotUpdateVlnvPreview();
    }

    //-----
    // Function: NewIODialog::slotUpdateVlnvPreview()
    // Date: 26.08.2026
    // Show vendor:library:name:version preview under the form.
    //-----
    void NewIODialog::slotUpdateVlnvPreview()
    {
        auto partOrDash = [](QString const& text) -> QString {
            QString trimmed = text.trimmed();
            return trimmed.isEmpty() ? QStringLiteral("—") : trimmed;
        };

        ui->vlnvPreviewLabel_->setText(
            tr("VLNV: %1:%2:%3:%4")
                .arg(partOrDash(ui->vendorLineEdit_->text()),
                     partOrDash(ui->libraryLineEdit_->text()),
                     partOrDash(ui->nameLineEdit_->text()),
                     partOrDash(ui->versionLineEdit_->text())));
    }

    //-----------------------------------------------------------------------------
    // Function: NewIODialog::accept()
    // Changed: 25.08.2026 — Emit ProjectLibrary NewBus when target is Project; else Global.
    //-----------------------------------------------------------------------------
    void NewIODialog::accept()
    {
        if (ui->vendorLineEdit_->text().isEmpty()) {
            AWMMessageBox::warning(this, QCoreApplication::applicationName(), tr("Vendor field must be filled"));
            ui->vendorLineEdit_->setFocus();
            return;
        }

        if (ui->libraryLineEdit_->text().isEmpty()) {
            AWMMessageBox::warning(this, QCoreApplication::applicationName(), tr("Library field must be filled"));
            ui->libraryLineEdit_->setFocus();
            return;
        }

        if (ui->nameLineEdit_->text().isEmpty()) {
            AWMMessageBox::warning(this, QCoreApplication::applicationName(), tr("Name field must be filled"));
            ui->nameLineEdit_->setFocus();
            return;
        }

        if (ui->versionLineEdit_->text().isEmpty()) {
            AWMMessageBox::warning(this, QCoreApplication::applicationName(), tr("Version field must be filled"));
            ui->versionLineEdit_->setFocus();
            return;
        }

        QString vendor = ui->vendorLineEdit_->text();
        QString library = ui->libraryLineEdit_->text();
        QString name = ui->nameLineEdit_->text();
        QString version = ui->versionLineEdit_->text();

    //    QString path = SettingManager::getDefaultLibraryLocation();
    //    QString directory = path + "/" + vendor + "/" + library + "/" + name + "/" + version;

        VLNV vlnv;
#ifdef __AL_AWM_MODIFY__
        vlnv.setType(VLNV::BUSDEFINITION);
#else
        vlnv.setType(VLNV::COMPONENT);
#endif
        vlnv.setVendor(vendor);
        vlnv.setLibrary(library);
        vlnv.setName(name);
        vlnv.setVersion(version);

    //    emit createBus(vlnv, directory);
        //emit createBus(vlnv);
        // Changed: 25.08.2026 — Route create request by ELibraryTarget (Project never hits Global).
        if (_LibraryTarget == ELibraryTarget::Project)
        {
            emit AwmSignal2::GetInst()->signalProjectLibraryNewBusAddRequest(vlnv);
        }
        else
        {
            emit AwmSignal2::GetInst()->signalGlobalLibraryNewBusAddRequest(vlnv);
        }

        QDialog::accept();
    }

}; // end of 'namespace AL_UI'
