#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    class SchematicComponentVLNVRegistry
    {
    public:
        SchematicComponentVLNVRegistry();

        bool bindComponentVLNV(const QString& componentInstanceId, const VLNV& componentVLNV);
        bool hasComponent(const QString& componentInstanceId) const;
        VLNV componentVLNVOf(const QString& componentInstanceId) const;
        QHash<QString, VLNV> bindings() const;
        void clearComponentBinding(const QString& componentInstanceId);
        void clear();

        bool reserveComponentInstanceId(const QString& componentInstanceId, const VLNV& componentVLNV);
        QString issueNextComponentInstanceId(const QString& baseName, const VLNV& componentVLNV);

    private:
        QString vlnvKey(const VLNV& componentVLNV) const;
        QString normalizedBaseName(const QString& baseName) const;
        int reservedIndexForId(const QString& componentInstanceId, const QString& baseName) const;

    private:
        QHash<QString, VLNV> componentBindings_;
        QMap<QString, int> nextIndexByVlnvKey_;
    };
}



