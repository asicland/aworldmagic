#include <UI/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>

#include "UI/MessageBox/AWMMessageBox.h"

#include "NewIPDialog.h"
#include "ui_NewIPDialog.h"

namespace AL_UI2
{


    //-----
    // Function: NewIPDialog::NewIPDialog()
    // Date: 25.08.2026
    // Stores library target so accept() uses Global or Project library root and signals.
    //-----
    NewIPDialog::NewIPDialog(ELibraryTarget target, QWidget *parent) :
        QDialog(parent),
        ui(new Ui::NewIPDialog),
        _LibraryTarget(target)
    {
        ui->setupUi(this);

        setupLayout();

        this->setWindowTitle(tr("New IP"));
        setMinimumWidth(420);
        adjustSize();
    }

    NewIPDialog::~NewIPDialog()
    {
        delete ui;
    }

    //-----------------------------------------------------------------------------
    // Function: NewIPDialog::setupLayout()
    // Changed: 26.08.2026 — Subtitle by target, Create as default, live VLNV preview.
    //-----------------------------------------------------------------------------
    void NewIPDialog::setupLayout()
    {
        if (_LibraryTarget == ELibraryTarget::Project)
        {
            ui->subtitleLabel_->setText(tr("Create a new Component (VLNV) in the Project Library."));
        }
        else
        {
            ui->subtitleLabel_->setText(tr("Create a new Component (VLNV) in the Global Library."));
        }

        ui->okButton_->setDefault(true);
        ui->okButton_->setAutoDefault(true);
        ui->cancelButton_->setAutoDefault(false);

        connect(ui->okButton_, &QPushButton::clicked, this, &QDialog::accept);
        connect(ui->cancelButton_, &QPushButton::clicked, this, &QDialog::reject);

        connect(ui->vendorLineEdit_, &QLineEdit::textChanged, this, &NewIPDialog::slotUpdateVlnvPreview);
        connect(ui->libraryLineEdit_, &QLineEdit::textChanged, this, &NewIPDialog::slotUpdateVlnvPreview);
        connect(ui->nameLineEdit_, &QLineEdit::textChanged, this, &NewIPDialog::slotUpdateVlnvPreview);
        connect(ui->versionLineEdit_, &QLineEdit::textChanged, this, &NewIPDialog::slotUpdateVlnvPreview);

        slotUpdateVlnvPreview();
    }

    //-----
    // Function: NewIPDialog::slotUpdateVlnvPreview()
    // Date: 26.08.2026
    // Show vendor:library:name:version preview under the form.
    //-----
    void NewIPDialog::slotUpdateVlnvPreview()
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
    // Function: NewIPDialog::accept()
    // Changed: 25.08.2026 — Project target uses Project_Default_awm()->library() and Project signal.
    //-----------------------------------------------------------------------------
    void NewIPDialog::accept()
    {
        if (ui->vendorLineEdit_->text().isEmpty()) {
            AL_UI2::AWMMessageBox::warning(this, QCoreApplication::applicationName(), tr("Vendor field must be filled"));
            ui->vendorLineEdit_->setFocus();
            return;
        }

        if (ui->libraryLineEdit_->text().isEmpty()) {
            AL_UI2::AWMMessageBox::warning(this, QCoreApplication::applicationName(), tr("Library field must be filled"));
            ui->libraryLineEdit_->setFocus();
            return;
        }


        if (ui->nameLineEdit_->text().isEmpty()) {
            AL_UI2::AWMMessageBox::warning(this, QCoreApplication::applicationName(), tr("Name field must be filled"));
            ui->nameLineEdit_->setFocus();
            return;
        }

        if (ui->versionLineEdit_->text().isEmpty()) {
            AL_UI2::AWMMessageBox::warning(this, QCoreApplication::applicationName(), tr("Version field must be filled"));
            ui->versionLineEdit_->setFocus();
            return;
        }

        QString vendor = ui->vendorLineEdit_->text();
        QString library = ui->libraryLineEdit_->text();
        QString name = ui->nameLineEdit_->text();
        QString version = ui->versionLineEdit_->text();

        // Changed: 25.08.2026 — Resolve output directory from Global or Project library root.
        QString path;
        if (_LibraryTarget == ELibraryTarget::Project)
        {
            path = AwmProperties::Inst()->Project_Default_awm()->library();
        }
        else
        {
            // Changed: 14.09.2026 — Write under QSettings G-Lib DefaultLocation (same scan root as New Bus).
            path = AwmProperties::Inst()->getDir_GlobalLibrary_Default();
        }
        QString directory = path + QDir::separator() + vendor + QDir::separator() + library + QDir::separator() + name + QDir::separator() + version;

        VLNV vlnv;
        vlnv.setType(VLNV::COMPONENT);
        vlnv.setVendor(vendor);
        vlnv.setLibrary(library);
        vlnv.setName(name);
        vlnv.setVersion(version);

        AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier = AL_IPXACTModels::KactusAttribute::ProductHierarchy::FLAT;
        AL_IPXACTModels::KactusAttribute::Firmness firmness = AL_IPXACTModels::KactusAttribute::Firmness::MUTABLE;
        QVector<AL_IPXACTModels::TagData> tags;

        //emit createComponent(prodHier, firmness, tags, vlnv, directory);
    //    emit createComponent(prodHier, firmness, tags, vlnv);
        // Changed: 25.08.2026 — Route create request by ELibraryTarget (Project never hits Global).
        if (_LibraryTarget == ELibraryTarget::Project)
        {
            emit AwmSignal2::GetInst()->signalProjectLibraryNewComponentAddRequest(prodHier, firmness, tags, vlnv, directory);
        }
        else
        {
            emit AwmSignal2::GetInst()->signalGlobalLibraryNewComponentAddRequest(prodHier, firmness, tags, vlnv, directory);
        }

        QDialog::accept();
    }

    //-----------------------------------------------------------------------------
    // Function: NewIPDialog::getVendor()
    //-----------------------------------------------------------------------------
    QString NewIPDialog::getVendor() const
    {
        return ui->vendorLineEdit_->text();
    }

    //-----------------------------------------------------------------------------
    // Function: NewIPDialog::getLibrary()
    //-----------------------------------------------------------------------------
    QString NewIPDialog::getLibrary() const
    {
        return ui->libraryLineEdit_->text();
    }

    //-----------------------------------------------------------------------------
    // Function: NewIPDialog::getName()
    //-----------------------------------------------------------------------------
    QString NewIPDialog::getName() const
    {
        return ui->nameLineEdit_->text();
    }

    //-----------------------------------------------------------------------------
    // Function: NewIPDialog::getVersion()
    //-----------------------------------------------------------------------------
    QString NewIPDialog::getVersion() const
    {
        return ui->versionLineEdit_->text();
    }

}; // end of 'namespace AL_UI'
