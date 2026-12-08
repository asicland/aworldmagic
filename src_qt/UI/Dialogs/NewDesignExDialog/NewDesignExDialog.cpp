#include <UI/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>

#include "NewDesignExDialog.h"
#include "ui_NewDesignExDialog.h"




#include "UI/MessageBox/AWMMessageBox.h"



namespace AL_UI2
{


    NewDesignExDialog::NewDesignExDialog(QWidget *parent) :
        QDialog(parent),
        settings_(this),
        ui(new Ui::NewDesignExDialog)
    {
        ui->setupUi(this);

        setupLayout();

        this->setWindowTitle(tr("New Design"));
    }

    NewDesignExDialog::NewDesignExDialog(VLNV vlnv, QWidget *parent) :
        QDialog(parent),
        settings_(this),
        ui(new Ui::NewDesignExDialog)
    {
        ui->setupUi(this);

        setupLayout();

        this->setWindowTitle(tr("New Design"));

        // Changed: 22.10.2026 — Seed library may also be subplat0 or subplat1.
        const QString libraryName = vlnv.getLibrary().trimmed().toLower();
        const QStringList allowedLibraries = {
            "system", "chip", "platform", "subplat0", "subplat1"
        };
        if (!allowedLibraries.contains(libraryName))
        {
            AWMMessageBox::warning(this, QCoreApplication::applicationName(),
                tr("Library must be one of: system, chip, platform, subplat0, subplat1."));
            reject();
            close();
            return;
        }

        ui->vendorLineEdit_->setText(vlnv.getVendor());
        ui->nameLineEdit_->setText(vlnv.getName());
        ui->versionLineEdit_->setText(vlnv.getVersion());

        int libraryIndex = ui->libraryComboBox_->findText(libraryName, Qt::MatchFixedString);
        if (libraryIndex >= 0)
        {
            ui->libraryComboBox_->setCurrentIndex(libraryIndex);
        }
    }

    NewDesignExDialog::~NewDesignExDialog()
    {
        delete ui;
    }

    //-----------------------------------------------------------------------------
    // Function: NewDesignExDialog::setupLayout()
    //-----------------------------------------------------------------------------
    void NewDesignExDialog::setupLayout()
    {
        connect(ui->okButton_, &QPushButton::clicked, this, &QDialog::accept);
        connect(ui->cancelButton_, &QPushButton::clicked, this, &QDialog::reject);
    }

    //-----------------------------------------------------------------------------
    // Function: NewDesignExDialog::getVLNV()
    //-----------------------------------------------------------------------------
    VLNV NewDesignExDialog::getVLNV() const
    {
        return VLNV(VLNV::COMPONENT, ui->vendorLineEdit_->text(), ui->libraryComboBox_->currentText(), ui->nameLineEdit_->text(), ui->versionLineEdit_->text());
    }

    //-----------------------------------------------------------------------------
    // Function: NewDesignExDialog::accept()
    //-----------------------------------------------------------------------------
    void NewDesignExDialog::accept()
    {
        if (ui->vendorLineEdit_->text().isEmpty()) {
            AWMMessageBox::warning(this, QCoreApplication::applicationName(), tr("Vendor field must be filled"));
            ui->vendorLineEdit_->setFocus();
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

        emit AwmSignal2::GetInst()->signalProjectNewDesignRun(getVLNV());

        QDialog::accept();
    }

}; // end of 'namespace AL_UI'