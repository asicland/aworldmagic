#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            /*!
             * Copy Project Design Component + Design + DesignConfiguration to a dest VLNV.
             * Added: 15.09.2026
             */
            class CopyToDesign : public AL_Interface::BehaviorIPXact_ProjectDesignCopy
            {
            private:
                //! Project Design library handler. Added: 15.09.2026
                QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;

            public:
                explicit CopyToDesign(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler);

                AL_Interface::CopyToDesignResult Copy(
                    VLNV const& srcComponentVlnv,
                    VLNV const& destComponentVlnv,
                    std::function<void(int done, int total, QString const& status)> progress) override;
            };
        }
    }
}
