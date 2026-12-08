#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    class SchematicInterfaceDescriptor
    {
    public:
        SchematicInterfaceDescriptor();
        SchematicInterfaceDescriptor(const VLNV& componentVLNV,
            const QString& componentInstanceId,
            const VLNV& busDefVLNV,
            const VLNV& absDefVLNV,
            const QString& interfaceName,
            const QString& interfacePath,
            const QString& interfaceRole,
            const QString& interfaceMode,
            bool broken = false,
            const QString& brokenReason = QString());

        static QString canonicalComponentInterfacePath(const QString& interfaceName);
        static QString canonicalTopIoInterfacePath(const QString& interfaceName);

        QString canonicalIdentity() const;
        bool isComplete() const;
        bool isSemanticallyBound() const;
        bool isBroken() const;
        QString brokenReason() const;

    public:
        VLNV componentVLNV;
        QString componentInstanceId;
        VLNV busDefVLNV;
        VLNV absDefVLNV;
        QString interfaceName;
        QString interfacePath;
        QString interfaceRole;
        QString interfaceMode;

    private:
        bool broken_;
        QString brokenReason_;
    };
}



