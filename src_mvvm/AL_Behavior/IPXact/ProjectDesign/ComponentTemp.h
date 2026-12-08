#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            class ComponentTemp : public AL_Interface::BehaviorIPXact_DesignComponentTemp1
            {
            private:

            public:
                explicit ComponentTemp();

            public:
                bool GetFirstDesingVlnv(const VLNV& designCompVlnv, QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjHdl, VLNV* retVlnv) override final;
                QSharedPointer<AL_IPXACTModels::Component> GetComponent(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl, const VLNV& designCompVlnv) override final;
                QSharedPointer<AL_IPXACTModels::DesignConfiguration> GetFirstDesignConfiguration(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl, QSharedPointer<AL_IPXACTModels::Component> designComp) override final;
                QSharedPointer<AL_IPXACTModels::Design> GetDesign(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl, QSharedPointer<AL_IPXACTModels::DesignConfiguration> desingConfiguration) override final;
                QSharedPointer<AL_IPXACTModels::Design> GetDesignFromCompVlnv(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl, const VLNV& compVlnv) override final;

                bool Get_Component_FirstDesignConfiguration_Design(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl,
                    const VLNV& designCompVlnv,
                    /* OUT */ QSharedPointer<AL_IPXACTModels::Component>* designComp,
                    /* OUT */ QSharedPointer<AL_IPXACTModels::DesignConfiguration>* desingConfiguration,
                    /* OUT */ QSharedPointer<AL_IPXACTModels::Design>* design
                ) override final;

                QList<VLNV> GetDesingSystemComponentVlnvList(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjHdl);
                VLNV GetChipVlnvFromSystem(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl, const VLNV& systemVlnvName) override final;
            };
        }
    }
};

