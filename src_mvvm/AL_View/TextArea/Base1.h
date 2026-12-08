#pragma once

#include <AL_View/BuildOptionsH.h>
#include <AL_View/Base.h>
#include <AL_View/TextArea/ClipboardHelper.h>

namespace AL_View
{
    namespace TextArea
    {
        class Base : public AL_View::Base
        {
            Q_OBJECT

        private:
            QScopedPointer<ClipboardHelper> _ClipboardHelper;

        public:
            explicit Base(QUrl, QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent);
        };
    }
};

