#pragma once

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            class Manager;

            class Request
            {
            private:

                friend class Manager;
            private:
                Request();

            public:
                QString CommandString();
            };

        }
    }
}

