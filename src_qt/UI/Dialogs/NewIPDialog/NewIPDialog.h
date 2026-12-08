#pragma once

#include <UI/BuildOptionsH.h>





namespace Ui {
class NewIPDialog;
}

class VLNV;

namespace AL_UI2
{

    class AL_UI2_EXPORT NewIPDialog : public QDialog
{
    Q_OBJECT

public:
    /*!
     * Create dialog to collect VLNV for a new component (IP).
     * Added: 25.08.2026
     * Changed: 25.08.2026 — Accept ELibraryTarget so Project New uses project library path/signals.
     *
     * @param [in] target Global or Project library destination for the created component.
     * @param [in] parent Parent widget.
     */
    explicit NewIPDialog(ELibraryTarget target = ELibraryTarget::Global, QWidget *parent = nullptr);
    ~NewIPDialog();

    /*! Get the vendor of the VLNV.
     *
     *      @return The name of the vendor.
     */
    QString getVendor() const;

    /*! Get the library of the VLNV.
     *
     *      @return The name of the library
     */
    QString getLibrary() const;

    /*! Get the name of the IP item in VLNV.
     *
     *      @return The name of the IP item in VLNV.
     */
    QString getName() const;

    /*! Get the version of the VLNV.
     *
     *      @return the The version of the VLNV.
     */
    QString getVersion() const;

private:
    Ui::NewIPDialog *ui;

    //! Destination library for create request. Added: 25.08.2026
    ELibraryTarget _LibraryTarget;

    void setupLayout();

signals:
    /*!
     *  Signaled when a ip should be created.
     */
    //void createComponent(AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier, AL_IPXACTModels::KactusAttribute::Firmness firmness,
     //   QVector<AL_IPXACTModels::TagData> tags, VLNV const& vlnv, QString const& directory);

//    void createComponent(AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier, AL_IPXACTModels::KactusAttribute::Firmness firmness,
//        QVector<AL_IPXACTModels::TagData> tags, VLNV const& vlnv);

private slots:
    /*!
     * Refresh the VLNV preview label from the four form fields.
     * Added: 26.08.2026
     */
    void slotUpdateVlnvPreview();

    /*!
     *  Called when the user presses OK.
     */
    virtual void accept();
};

}; // end of 'namespace AL_UI'

