#pragma once

#include <UI/BuildOptionsH.h>

class VLNV;

namespace Ui
{
    class NewIODialog;
};

namespace AL_UI2
{
    class AL_UI2_EXPORT NewIODialog : public QDialog
    {
        Q_OBJECT

    public:
        /*!
         * Create dialog to collect VLNV for a new bus definition (I/O).
         * Added: 25.08.2026
         * Changed: 25.08.2026 — Accept ELibraryTarget so Project New emits Project Library signals.
         *
         * @param [in] target Global or Project library destination for the created bus.
         * @param [in] parent Parent widget.
         */
        explicit NewIODialog(ELibraryTarget target = ELibraryTarget::Global, QWidget *parent = nullptr);
        ~NewIODialog();

    private:
        Ui::NewIODialog *ui;

        //! Destination library for create request. Added: 25.08.2026
        ELibraryTarget _LibraryTarget;

        void setupLayout();

    signals:
        //! Signaled when new I/O should be created.
    //    void createIO(VLNV const& vlnv, QString const& directory);
        void createBus(VLNV const& vlnv);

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

