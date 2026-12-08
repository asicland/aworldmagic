#pragma once

#include <AL_Interface/BuildOptionsH.h>

namespace AL_Interface
{
    class AL_INTERFACE_EXPORT View : public QQuickWidget
    {
        Q_OBJECT
    
    protected:
        explicit View(QWidget *parent);

    public:
        virtual QString GetName() = 0;
    };

    class AL_INTERFACE_EXPORT MainMenuBar : public QObject
    {
        Q_OBJECT

    protected:
        explicit MainMenuBar();
    };

    class AL_INTERFACE_EXPORT MainWindow
    {
    protected:
        explicit MainWindow();
    };


}; // end of 'namespace AL_Interface'

