#pragma once

#include <UI/BuildOptionsH.h>

namespace Ui {
class NewDesignExDialog;
}

class VLNV;

namespace AL_UI2
{

    class AL_UI2_EXPORT NewDesignExDialog : public QDialog
{
    Q_OBJECT

public:
    explicit NewDesignExDialog(QWidget *parent = 0);
    explicit NewDesignExDialog(VLNV vlnv, QWidget *parent = 0);
    ~NewDesignExDialog();

private:
    Ui::NewDesignExDialog *ui;

protected:
    QSettings settings_;

private:
    void setupLayout();

protected:
    /*!
     *  Generates a VLNV that matches the contents of the editor.
     */
    VLNV getVLNV() const;


private slots:
    /*!
     *  Called when the user presses OK.
     */
    virtual void accept();
};

}; // end of 'namespace AL_UI'

