#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include <UI/SchematicEditor/SchematicDesignDiagramColorProfileStore.h>

#include <AL_Comm/AwmConst.h>

#include <KactusAPI/utils.h>



namespace AL_UI
{
    namespace
    {
        const char* const kProfileFileNamePrefix = "schematic_color_profile_";
        const char* const kProfileFileNameSuffix = ".json";

        QString colorName(const QColor& color)
        {
            return color.name().toUpper();
        }
    }

    SchematicDesignDiagramColorProfile SchematicDesignDiagramColorProfileStore::loadOrDefault()
    {
        const QString path = profileFilePath();

        QFile file(path);

        if (!file.exists())
        {
            return SchematicDesignDiagramColorProfile::defaultProfile();
        }

        if (!file.open(QIODevice::ReadOnly))
        {
            //qWarning("AWM008_COLOR_PROFILE_LOAD_FAILED path=%s reason=open_failed", qPrintable(path));

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_Preference, ELogType::Warning, QStringLiteral("Fail to load Color Profile file (%1). Open fail.").arg(path)); // DEV FEATURE

            return SchematicDesignDiagramColorProfile::defaultProfile();
        }

        QJsonParseError parseError;

        const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &parseError);

        if (parseError.error != QJsonParseError::NoError || !document.isObject())
        {
            //qWarning("AWM008_COLOR_PROFILE_LOAD_FAILED path=%s reason=invalid_json error=%s",
            //    qPrintable(path),
            //    qPrintable(parseError.errorString()));

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_Preference, ELogType::Warning, QStringLiteral("Color Profile file (%1) is not valid. Invalid Json file. Log : %2").arg(path).arg(parseError.errorString())); // DEV FEATURE

            return SchematicDesignDiagramColorProfile::defaultProfile();
        }

        return fromJsonOrDefault(document.object());
    }

    bool SchematicDesignDiagramColorProfileStore::save(const SchematicDesignDiagramColorProfile& profile)
    {
        const QString path = profileFilePath();

        QDir dir(QFileInfo(path).absolutePath());

        if (!dir.exists() && !dir.mkpath(QStringLiteral(".")))
        {
            //qWarning("AWM008_COLOR_PROFILE_SAVE_FAILED path=%s reason=mkdir_failed", qPrintable(path));

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_Preference, ELogType::Error, QStringLiteral("Fail to save Color Profile file (%1) while making new directroy. Make directory fail.").arg(path)); // DEV FEATURE

            return false;
        }

        QFile file(path);

        if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        {
            //qWarning("AWM008_COLOR_PROFILE_SAVE_FAILED path=%s reason=open_failed", qPrintable(path));

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_Preference, ELogType::Error, QStringLiteral("Fail to save Color Profile file (%1) while opening file. Open fail.").arg(path)); // DEV FEATURE

            return false;
        }

        const QJsonDocument document(toJson(profile, currentUserId()));

        if (file.write(document.toJson(QJsonDocument::Indented)) < 0)
        {
            //qWarning("AWM008_COLOR_PROFILE_SAVE_FAILED path=%s reason=write_failed", qPrintable(path));

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_Preference, ELogType::Error, QStringLiteral("Fail to save Color Profile file (%1) while writing file. Write fail.").arg(path)); // DEV FEATURE

            return false;
        }

        //qInfo("AWM008_COLOR_PROFILE_SAVED path=%s userId=%s", qPrintable(path), qPrintable(currentUserId()));

        return true;
    }

    QString SchematicDesignDiagramColorProfileStore::profileFilePath()
    {
        QString basePath = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);

        if (basePath.isEmpty())
        {
            basePath = QDir::homePath() + QStringLiteral("/.config");
        }

        QDir dir(basePath);
        dir.mkpath(QStringLiteral("AWorldMagic"));
        dir.cd(QStringLiteral("AWorldMagic"));

        return dir.filePath(QStringLiteral("%1%2%3").arg(QString::fromLatin1(kProfileFileNamePrefix), currentUserId(), QString::fromLatin1(kProfileFileNameSuffix)));
    }

    QString SchematicDesignDiagramColorProfileStore::currentUserId()
    {
        QString userId = AwmConst::Inst()->GetUserID().trimmed();

        if (userId.isEmpty())
        {
            userId = QStringLiteral("local");
        }

        return sanitizeUserId(userId);
    }

    QJsonObject SchematicDesignDiagramColorProfileStore::toJson(const SchematicDesignDiagramColorProfile& profile, const QString& userId)
    {
        QJsonObject colors;
        writeColor(colors, QStringLiteral("editorBackground"), profile.editorBackground);
        writeColor(colors, QStringLiteral("toolboxBackground"), profile.toolboxBackground);
        writeColor(colors, QStringLiteral("toolboxPanelBackground"), profile.toolboxPanelBackground);

        writeColor(colors, QStringLiteral("blockBackground"), profile.blockBackground);
        writeColor(colors, QStringLiteral("topIoBlockBackground"), profile.topIoBlockBackground);
        writeColor(colors, QStringLiteral("blockTitleBand"), profile.blockTitleBand);
        writeColor(colors, QStringLiteral("topIoTitleBand"), profile.topIoTitleBand);
        writeColor(colors, QStringLiteral("ioMasterBackground"), profile.ioMasterBackground);
        writeColor(colors, QStringLiteral("ioSlaveBackground"), profile.ioSlaveBackground);
        writeColor(colors, QStringLiteral("ioSystemBackground"), profile.ioSystemBackground);

        writeColor(colors, QStringLiteral("blockOutline"), profile.blockOutline);
        writeColor(colors, QStringLiteral("topIoBlockOutline"), profile.topIoBlockOutline);
        writeColor(colors, QStringLiteral("ioOutline"), profile.ioOutline);
        writeColor(colors, QStringLiteral("ioSlaveOutline"), profile.ioSlaveOutline);
        writeColor(colors, QStringLiteral("ioSystemOutline"), profile.ioSystemOutline);
        writeColor(colors, QStringLiteral("wireOutline"), profile.wireOutline);

        writeColor(colors, QStringLiteral("blockLabel"), profile.blockLabel);
        writeColor(colors, QStringLiteral("ioLabel"), profile.ioLabel);

        writeColor(colors, QStringLiteral("blockHighlightOutline"), profile.blockHighlightOutline);
        writeColor(colors, QStringLiteral("ioHighlightOutline"), profile.ioHighlightOutline);
        writeColor(colors, QStringLiteral("wireHighlightOutline"), profile.wireHighlightOutline);
        writeColor(colors, QStringLiteral("wireClockHighlightOutline"), profile.wireClockHighlightOutline);
        writeColor(colors, QStringLiteral("wireResetHighlightOutline"), profile.wireResetHighlightOutline);

        writeColor(colors, QStringLiteral("errorBlockBackground"), profile.errorBlockBackground);
        writeColor(colors, QStringLiteral("errorIoBackground"), profile.errorIoBackground);
        writeColor(colors, QStringLiteral("errorWireOutline"), profile.errorWireOutline);

        QJsonObject root;
        root.insert(QStringLiteral("version"), 1);
        root.insert(QStringLiteral("profileName"), QStringLiteral("default"));
        root.insert(QStringLiteral("userId"), userId);
        root.insert(QStringLiteral("colors"), colors);

        return root;
    }

    SchematicDesignDiagramColorProfile SchematicDesignDiagramColorProfileStore::fromJsonOrDefault(const QJsonObject& object)
    {
        SchematicDesignDiagramColorProfile profile = SchematicDesignDiagramColorProfile::defaultProfile();

        if (!object.contains(QStringLiteral("colors")) || !object.value(QStringLiteral("colors")).isObject())
        {
            //qWarning("AWM008_COLOR_PROFILE_LOAD_FALLBACK reason=missing_colors");

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_Preference, ELogType::Error, QStringLiteral("Fail to load color on Color Profile. Missing colors.")); // DEV FEATURE

            return profile;
        }

        const QJsonObject colors = object.value(QStringLiteral("colors")).toObject();

        profile.editorBackground = readColorOrDefault(colors, QStringLiteral("editorBackground"), profile.editorBackground);
        profile.toolboxBackground = readColorOrDefault(colors, QStringLiteral("toolboxBackground"), profile.toolboxBackground);
        profile.toolboxPanelBackground = readColorOrDefault(colors, QStringLiteral("toolboxPanelBackground"), profile.toolboxPanelBackground);

        profile.blockBackground = readColorOrDefault(colors, QStringLiteral("blockBackground"), profile.blockBackground);
        profile.topIoBlockBackground = readColorOrDefault(colors, QStringLiteral("topIoBlockBackground"), profile.topIoBlockBackground);
        profile.blockTitleBand = readColorOrDefault(colors, QStringLiteral("blockTitleBand"), profile.blockTitleBand);
        profile.topIoTitleBand = readColorOrDefault(colors, QStringLiteral("topIoTitleBand"), profile.topIoTitleBand);
        profile.ioMasterBackground = readColorOrDefault(colors, QStringLiteral("ioMasterBackground"), profile.ioMasterBackground);
        profile.ioSlaveBackground = readColorOrDefault(colors, QStringLiteral("ioSlaveBackground"), profile.ioSlaveBackground);
        profile.ioSystemBackground = readColorOrDefault(colors, QStringLiteral("ioSystemBackground"), profile.ioSystemBackground);

        profile.blockOutline = readColorOrDefault(colors, QStringLiteral("blockOutline"), profile.blockOutline);
        profile.topIoBlockOutline = readColorOrDefault(colors, QStringLiteral("topIoBlockOutline"), profile.topIoBlockOutline);
        profile.ioOutline = readColorOrDefault(colors, QStringLiteral("ioOutline"), profile.ioOutline);
        profile.ioSlaveOutline = readColorOrDefault(colors, QStringLiteral("ioSlaveOutline"), profile.ioSlaveOutline);
        profile.ioSystemOutline = readColorOrDefault(colors, QStringLiteral("ioSystemOutline"), profile.ioSystemOutline);
        profile.wireOutline = readColorOrDefault(colors, QStringLiteral("wireOutline"), profile.wireOutline);

        profile.blockLabel = readColorOrDefault(colors, QStringLiteral("blockLabel"), profile.blockLabel);
        profile.ioLabel = readColorOrDefault(colors, QStringLiteral("ioLabel"), profile.ioLabel);

        profile.blockHighlightOutline = readColorOrDefault(colors, QStringLiteral("blockHighlightOutline"), profile.blockHighlightOutline);
        profile.ioHighlightOutline = readColorOrDefault(colors, QStringLiteral("ioHighlightOutline"), profile.ioHighlightOutline);
        profile.wireHighlightOutline = readColorOrDefault(colors, QStringLiteral("wireHighlightOutline"), profile.wireHighlightOutline);
        profile.wireClockHighlightOutline = readColorOrDefault(colors, QStringLiteral("wireClockHighlightOutline"), profile.wireClockHighlightOutline);
        profile.wireResetHighlightOutline = readColorOrDefault(colors, QStringLiteral("wireResetHighlightOutline"), profile.wireResetHighlightOutline);

        profile.errorBlockBackground = readColorOrDefault(colors, QStringLiteral("errorBlockBackground"), profile.errorBlockBackground);
        profile.errorIoBackground = readColorOrDefault(colors, QStringLiteral("errorIoBackground"), profile.errorIoBackground);
        profile.errorWireOutline = readColorOrDefault(colors, QStringLiteral("errorWireOutline"), profile.errorWireOutline);

        return profile;
    }

    QColor SchematicDesignDiagramColorProfileStore::readColorOrDefault(const QJsonObject& colors, const QString& key, const QColor& defaultValue)
    {
        const QString value = colors.value(key).toString();

        if (value.isEmpty())
        {
            return defaultValue;
        }

        const QColor color(value);

        return color.isValid() ? color : defaultValue;
    }

    QString SchematicDesignDiagramColorProfileStore::sanitizeUserId(const QString& userId)
    {
        QString sanitized;

        for (const QChar& ch : userId)
        {
            sanitized.append(ch.isLetterOrNumber() || ch == QLatin1Char('_') || ch == QLatin1Char('-') ? ch : QLatin1Char('_'));
        }

        return sanitized.isEmpty() ? QStringLiteral("local") : sanitized;
    }

    void SchematicDesignDiagramColorProfileStore::writeColor(QJsonObject& colors, const QString& key, const QColor& color)
    {
        colors.insert(key, colorName(color));
    }
}
