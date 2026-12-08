#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <UI/SchematicEditor/AWMKactusComponentResolverBridge.h>

namespace AL_UI
{
    QSharedPointer<AL_IPXACTModels::Component const> AWMKactusComponentResolverBridge::resolveReadOnlyComponentDefinition(const VLNV& componentVLNV)
    {
        if (!componentVLNV.isValid() || componentVLNV.getType() != VLNV::COMPONENT)
        {
            return QSharedPointer<AL_IPXACTModels::Component const>();
        }

        AL_AwmApi::ProjectLibraryHandler* projectLibrary = AL_AwmApi::ProjectLibraryHandler::getInstance();

        if (projectLibrary == nullptr)
        {
            //qWarning()
            //    << "[AWM_KACTUS_COMPONENT_RESOLVER]"
            //    << "resolveFailed"
            //    << "source=ProjectLibrary"
            //    << "reason=project-library-null"
            //    << "componentVLNV="
            //    << componentVLNV.toString();

            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::DesignDiagram_General,
                ELogType::Warning,
                QStringLiteral("Resolve failed. Project Library is Null"));

            return QSharedPointer<AL_IPXACTModels::Component const>();
        }

        QSharedPointer<AL_IPXACTModels::Component const> component = projectLibrary->getModelReadOnly(componentVLNV).dynamicCast<AL_IPXACTModels::Component const>();

        if (component.isNull())
        {
            //qWarning()
            //    << "[AWM_KACTUS_COMPONENT_RESOLVER]"
            //    << "resolveFailed"
            //    << "source=ProjectLibrary"
            //    << "reason=component-not-found"
            //    << "componentVLNV="
            //    << componentVLNV.toString();

            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::DesignDiagram_General,
                ELogType::Warning,
                QStringLiteral("Resolve failed. IP file is not found on Project Library").arg(componentVLNV.toString()));

            return QSharedPointer<AL_IPXACTModels::Component const>();
        }

        return component;
    }
}
