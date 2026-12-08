#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicDesignDiagramColorProfile.h>



namespace AL_UI
{
    class SchematicDesignDiagramColorProfileStore
    {
    public:
        static SchematicDesignDiagramColorProfile loadOrDefault();
        static bool save(const SchematicDesignDiagramColorProfile& profile);
        static QString profileFilePath();
        static QString currentUserId();

    private:
        static QJsonObject toJson(const SchematicDesignDiagramColorProfile& profile, const QString& userId);
        static SchematicDesignDiagramColorProfile fromJsonOrDefault(const QJsonObject& object);
        static QColor readColorOrDefault(const QJsonObject& colors, const QString& key, const QColor& defaultValue);
        static QString sanitizeUserId(const QString& userId);
        static void writeColor(QJsonObject& colors, const QString& key, const QColor& color);
    };
}



