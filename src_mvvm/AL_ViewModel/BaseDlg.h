#pragma once

#include <AL_ViewModel/BuildOptionsH.h>
#include <AL_ViewModel/Base.h>

namespace AL_ViewModel
{
    class BaseDlg : public Base
    {
        Q_OBJECT
    
    protected:
        explicit BaseDlg(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent);
      
    };
};

