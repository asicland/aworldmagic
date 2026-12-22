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
        //! QML file loaded by LoadQml() after context properties are ready. Added: 22.12.2026
        QUrl _QmlUrl;

    protected:
        explicit Base(QUrl qmlUrl, QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent, const QString& name="");

        /*!
         * Load the stored QML source after context properties are set.
         * Added: 22.12.2026
         *
         * Base no longer calls setSource() in the constructor so derived views
         * can expose ModelData, AwmSignal, and toolBarHostId before QML binds.
         * Resize mode is SizeRootObjectToView. QML load errors are written with qWarning.
         */
        void LoadQml();

    public:
        virtual QString GetName() override;
    };
};

