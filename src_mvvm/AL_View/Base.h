#pragma once

#include <AL_View/BuildOptionsH.h>
#include <AL_Interface/View.h>
#include <AL_Interface/ViewModel.h>

namespace AL_View
{
    class AL_VIEW_EXPORT Base : public AL_Interface::View
    {
        Q_OBJECT

    private:
        QSharedPointer<AL_Interface::ViewModel> _ViewModel;
        QString _Name;

    protected:
        explicit Base(QUrl qmlUrl, QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent, const QString& name="");

    public:
        virtual QString GetName() override;
    };
};

