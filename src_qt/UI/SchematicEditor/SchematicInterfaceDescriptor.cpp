#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicInterfaceDescriptor.h>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase3InterfaceDescriptor, "phase3.interfacedescriptor")

    SchematicInterfaceDescriptor::SchematicInterfaceDescriptor()
        : componentVLNV()
        , componentInstanceId()
        , busDefVLNV()
        , absDefVLNV()
        , interfaceName()
        , interfacePath()
        , interfaceRole()
        , interfaceMode()
        , broken_(false)
        , brokenReason_()
    {

    }

    SchematicInterfaceDescriptor::SchematicInterfaceDescriptor(const VLNV& componentVLNV_,
        const QString& componentInstanceId_,
        const VLNV& busDefVLNV_,
        const VLNV& absDefVLNV_,
        const QString& interfaceName_,
        const QString& interfacePath_,
        const QString& interfaceRole_,
        const QString& interfaceMode_,
        bool broken,
        const QString& brokenReason)
        : componentVLNV(componentVLNV_)
        , componentInstanceId(componentInstanceId_)
        , busDefVLNV(busDefVLNV_)
        , absDefVLNV(absDefVLNV_)
        , interfaceName(interfaceName_)
        , interfacePath(interfacePath_)
        , interfaceRole(interfaceRole_)
        , interfaceMode(interfaceMode_)
        , broken_(broken)
        , brokenReason_(brokenReason)
    {
        //qInfo(lcPhase3InterfaceDescriptor) << "[PHASE3][INTERFACE_DESCRIPTOR]"
        //    << "instance=" << componentInstanceId
        //    << "interface=" << interfacePath
        //    << "busDefVLNV=" << busDefVLNV.toString()
        //    << "absDefVLNV=" << absDefVLNV.toString()
        //    << "complete=" << isComplete();

        if (isBroken())
        {
            qWarning(lcPhase3InterfaceDescriptor) << "[PHASE3][BROKEN_IO]"
                << "instance=" << componentInstanceId
                << "interface=" << interfacePath
                << "reason=" << this->brokenReason();
        }

        if (!absDefVLNV.isValid())
        {
            qCritical(lcPhase3InterfaceDescriptor) << "[PHASE3][ERROR]"
                << "type=AbsDefOutOfScope"
                << "requested=" << absDefVLNV.toString();
        }
    }

    QString SchematicInterfaceDescriptor::canonicalComponentInterfacePath(const QString& interfaceName)
    {
        return interfaceName.isEmpty() ? QString() : QStringLiteral("/busInterfaces/%1").arg(interfaceName);
    }

    QString SchematicInterfaceDescriptor::canonicalTopIoInterfacePath(const QString& interfaceName)
    {
        return interfaceName.isEmpty() ? QString() : QStringLiteral("/topIo/%1").arg(interfaceName);
    }

    QString SchematicInterfaceDescriptor::canonicalIdentity() const
    {
        if (componentInstanceId.isEmpty() || interfacePath.isEmpty())
        {
            return QString();
        }

        return componentInstanceId + QStringLiteral("::") + interfacePath;
    }

    bool SchematicInterfaceDescriptor::isComplete() const
    {
        return componentVLNV.isValid() &&
            !componentInstanceId.isEmpty() &&
            busDefVLNV.isValid() &&
            absDefVLNV.isValid() &&
            !interfaceName.isEmpty() &&
            !interfacePath.isEmpty();
    }

    bool SchematicInterfaceDescriptor::isSemanticallyBound() const
    {
        return !broken_ && isComplete();
    }

    bool SchematicInterfaceDescriptor::isBroken() const
    {
        return broken_ || !isComplete();
    }

    QString SchematicInterfaceDescriptor::brokenReason() const
    {
        return brokenReason_;
    }
}