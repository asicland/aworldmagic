#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/ProjectDesign/ComponentTemp.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            ComponentTemp::ComponentTemp()
            {

            }

            QList<VLNV> ComponentTemp::GetDesingSystemComponentVlnvList(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjHdl)
            {
                QList<VLNV> result;
                if (!prjHdl)
                    return result;

                QList<VLNV> allVlnvs = prjHdl->getAllVLNVs();
                for (const VLNV& vlnv : allVlnvs)
                {
                    if (prjHdl->getDocumentType(vlnv) != VLNV::COMPONENT)
                        continue;

                    if (vlnv.IsLibrary_system_component())
                    {
                        result.append(vlnv);
                    }

                    //if (vlnv.getLibrary() == QStringLiteral("system"))
                      //  result.append(vlnv);
                }
                return result;
            }


            bool ComponentTemp::GetFirstDesingVlnv(const VLNV& designCompVlnv, QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjHdl, VLNV* retVlnv)
            {
                bool bRet = false;

                QSharedPointer<AL_IPXACTModels::Document const> systemDocument = prjHdl->getModelReadOnly(designCompVlnv);
                Q_ASSERT(systemDocument != nullptr);

                QSharedPointer<AL_IPXACTModels::Component const> systemComponent = systemDocument.dynamicCast<AL_IPXACTModels::Component const>();
                Q_ASSERT(systemComponent != nullptr);

                QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation>>> systemDesignConfigInstansList = systemComponent->getDesignConfigurationInstantiations();
                for (auto designConfigInst : *systemDesignConfigInstansList)
                {
                    // read disign.config vlnv
                    VLNV vlnv = *(designConfigInst->getDesignConfigurationReference());
                    ALOGD("desing config vlnv =" << vlnv.toDisplayString());

                    //get disng configuration object
                    QSharedPointer<AL_IPXACTModels::Document const> systemDesignConfigDocument = prjHdl->getModelReadOnly(vlnv);
                    Q_ASSERT(systemDesignConfigDocument != nullptr);

                    QSharedPointer<AL_IPXACTModels::DesignConfiguration const> systemDesignConfiguration = systemDesignConfigDocument.dynamicCast<AL_IPXACTModels::DesignConfiguration const>();
                    Q_ASSERT(systemDesignConfiguration != nullptr);

                    // get desing vlnv
                    VLNV designRefVlnv = systemDesignConfiguration->getDesignRef();
                    //ALOGD("design vlnv =" << designRef.toDisplayString());

                    //get design object
                    QSharedPointer<AL_IPXACTModels::Document const> systemDesignDocument = prjHdl->getModelReadOnly(designRefVlnv);
                    Q_ASSERT(systemDesignDocument != nullptr);
                    //QSharedPointer<AL_IPXACTModels::Design const> systemDesign = systemDesignDocument.dynamicCast<AL_IPXACTModels::Design const>();
                    //Q_ASSERT(systemDesign != nullptr);

                    if (retVlnv) *retVlnv = designRefVlnv;

                    bRet = true;

                    break;
                    //ALOGD("designConfigInst->displayName()=" << designConfigInst->displayName());
                    //ALOGD("designConfigInst->displayName()=" << designConfigInst->getDesignConfigurationReference()->toDisplayString());
                }

                return bRet;
            }

            QSharedPointer<AL_IPXACTModels::Component> ComponentTemp::GetComponent(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl,
                const VLNV& designCompVlnv)
            {
                QSharedPointer<AL_IPXACTModels::Document> systemDocument = prjDesignHdl->getModel(designCompVlnv);
                Q_ASSERT(systemDocument != nullptr);

                QSharedPointer<AL_IPXACTModels::Component> systemComponent = systemDocument.dynamicCast<AL_IPXACTModels::Component>();
                Q_ASSERT(systemComponent != nullptr);

                return systemComponent;
            }

            QSharedPointer<AL_IPXACTModels::DesignConfiguration> ComponentTemp::GetFirstDesignConfiguration(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl,
                QSharedPointer<AL_IPXACTModels::Component> designComp)
            {
                QSharedPointer<AL_IPXACTModels::DesignConfiguration> retDesignConfiguration = nullptr;

                QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation>>> systemDesignConfigInstansList = designComp->getDesignConfigurationInstantiations();
                for (auto designConfigInst : *systemDesignConfigInstansList)
                {
                    // read disign.config vlnv
                    VLNV vlnv = *(designConfigInst->getDesignConfigurationReference());
                    //ALOGD("desing config vlnv =" << vlnv.toDisplayString());

                    //get disng configuration object
                    QSharedPointer<AL_IPXACTModels::Document> designConfigDocument = prjDesignHdl->getModel(vlnv);
                    Q_ASSERT(designConfigDocument != nullptr);

                    QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConfiguration = designConfigDocument.dynamicCast<AL_IPXACTModels::DesignConfiguration>();
                    Q_ASSERT(designConfiguration != nullptr);

                    retDesignConfiguration = designConfiguration;

                    break;
                    //ALOGD("designConfigInst->displayName()=" << designConfigInst->displayName());
                    //ALOGD("designConfigInst->displayName()=" << designConfigInst->getDesignConfigurationReference()->toDisplayString());
                }

                return retDesignConfiguration;
            }

            QSharedPointer<AL_IPXACTModels::Design> ComponentTemp::GetDesign(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl,
                QSharedPointer<AL_IPXACTModels::DesignConfiguration> desingConfiguration)
            {
                QSharedPointer<AL_IPXACTModels::Design> retDesign = nullptr;

                // get desing vlnv
                VLNV designRefVlnv = desingConfiguration->getDesignRef();
                //ALOGD("design vlnv =" << designRef.toDisplayString());

                //get design object
                QSharedPointer<AL_IPXACTModels::Document> designDocument = prjDesignHdl->getModel(designRefVlnv);
                Q_ASSERT(designDocument != nullptr);
                QSharedPointer<AL_IPXACTModels::Design> design = designDocument.dynamicCast<AL_IPXACTModels::Design>();
                Q_ASSERT(design != nullptr);

                return design;
            }

            bool ComponentTemp::Get_Component_FirstDesignConfiguration_Design(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl,
                const VLNV& designCompVlnv,
                /* OUT */ QSharedPointer<AL_IPXACTModels::Component>* retDesignComp,
                /* OUT */ QSharedPointer<AL_IPXACTModels::DesignConfiguration>* retDesignConfiguration,
                /* OUT */ QSharedPointer<AL_IPXACTModels::Design>* retDesign
            )
            {
                QSharedPointer<AL_IPXACTModels::Component> designComp;
                QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConfiguration;
                QSharedPointer<AL_IPXACTModels::Design> design;

                designComp = this->GetComponent(prjDesignHdl, designCompVlnv);
                Q_ASSERT(designComp);

                designConfiguration = this->GetFirstDesignConfiguration(prjDesignHdl, designComp);
                Q_ASSERT(designConfiguration);

                design = this->GetDesign(prjDesignHdl, designConfiguration);
                Q_ASSERT(design);

                if (retDesignComp) *retDesignComp = designComp;
                if (retDesignConfiguration) *retDesignConfiguration = designConfiguration;
                if (retDesign) *retDesign = design;

                return true;
            }

            QSharedPointer<AL_IPXACTModels::Design> ComponentTemp::GetDesignFromCompVlnv(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl, const VLNV& compVlnv)
            {
                //QSharedPointer<AL_IPXACTModels::Component> designComp;
                //QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConfiguration;
                QSharedPointer<AL_IPXACTModels::Design> design;

                this->Get_Component_FirstDesignConfiguration_Design(prjDesignHdl, compVlnv, NULL, NULL, &design);

                return design;
            }

            VLNV ComponentTemp::GetChipVlnvFromSystem(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl, const VLNV& systemVlnvName)
            {
                QSharedPointer<AL_IPXACTModels::Design> design;

                return VLNV();
            }


        }
    }
};

