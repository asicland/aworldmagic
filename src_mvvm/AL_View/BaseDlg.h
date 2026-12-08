#pragma once

#include <AL_View/BuildOptionsH.h>
#include <AL_View/Base.h>

namespace AL_View
{
    class AL_VIEW_EXPORT BaseDlg : public Base
    {
        Q_OBJECT

    protected:
        explicit BaseDlg(QUrl qmlUrl, 
            QSharedPointer<AL_Interface::ViewModel> viewModel, 
            QWidget* parent, 
            const QString& name,
            int dlgWidth, int dlgHeight
        );
    
    };
};

