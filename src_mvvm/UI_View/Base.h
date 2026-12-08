#pragma once

#include <AL_View/BuildOptionsH.h>
#include <AL_Interface/View.h>
#include <AL_Interface/ViewModel.h>

namespace UI_View
{
    class UI_VIEW_EXPORT Base : public QQuickWidget
    {
        Q_OBJECT

    private:
        QString _Name;

    protected:
        explicit Base(QUrl qmlUrl, QWidget* parent, const QString& name="");

    public:
        virtual QString GetName();
    };
};

