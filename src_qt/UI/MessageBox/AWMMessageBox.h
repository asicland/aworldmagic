#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI2
{

    class AWMMessageBox : public QMessageBox
    {
        Q_OBJECT

    public:
        explicit AWMMessageBox(QWidget *parent = 0);
        ~AWMMessageBox();

    };

}; // end of 'namespace AL_UI'

