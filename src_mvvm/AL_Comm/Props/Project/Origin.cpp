#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Props/Project/Origin.h>
#include "Define.h"

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			namespace
			{
				QString ProjectVersionTypeToString(EProjectVersionType projectVersionType)
				{
					switch (projectVersionType)
					{
						case EProjectVersionType::Ver_1:
							return QStringLiteral("Ver_1");
						case EProjectVersionType::Ver_0:
						default:
							return QStringLiteral("Ver_0");
					}
				}

				EProjectVersionType ProjectVersionTypeFromString(const QString& text)
				{
					if (text.compare(QStringLiteral("Ver_1"), Qt::CaseInsensitive) == 0)
					{
						return EProjectVersionType::Ver_1;
					}
					return EProjectVersionType::Ver_0;
				}
			} // namespace

			//-----
			// Function: Origin::MetaFilePath()
			// Date: 11.09.2026
			// Resolve awm.project.json under the project root.
			//-----
			QString Origin::MetaFilePath(const QString& projectRoot)
			{
				return QDir(projectRoot).filePath(QStringLiteral(AWM_PROJECT_META_FILE_NAME));
			}

			//-----
			// Function: Origin::Exists()
			// Date: 11.09.2026
			//-----
			bool Origin::Exists(const QString& projectRoot)
			{
				if (projectRoot.isEmpty())
				{
					return false;
				}
				return QFileInfo::exists(MetaFilePath(projectRoot));
			}

			//-----
			// Function: Origin::MakeForNewFromSeed()
			// Date: 11.09.2026
			// Fill NewFromSeed provenance; sourceTemplateId from core template folder name.
			//-----
			Origin Origin::MakeForNewFromSeed(
				const QString& projectName,
				const QString& vendor,
				const QString& ipxactVersion,
				EProjectVersionType projectVersionType,
				ECpuType cpuType,
				const QString& socName)
			{
				Origin origin;
				origin._SchemaVersion = 1;
				origin._CreationKind = QStringLiteral("NewFromSeed");
				origin._CreatedAt = QDateTime::currentDateTime().toString(Qt::ISODate);
				origin._CreatedByAwmVersion = QCoreApplication::applicationVersion();
				origin._CpuType = cpuType;
				origin._ProjectVersionType = projectVersionType;
				origin._Vendor = vendor;
				origin._ProjectName = projectName;
				origin._IpxactVersion = ipxactVersion;
				origin._SocName = socName;
				origin._LoadedFromJson = true;

				const QString templatePath =
					AwmProperties::Inst()->getDir_AMagic_core_project(cpuType, projectVersionType);
				if (!templatePath.isEmpty())
				{
					origin._SourceTemplateId = QDir(templatePath).dirName();
				}
				return origin;
			}

			//-----
			// Function: Origin::Write()
			// Date: 11.09.2026
			// Persist awm.project.json under projectRoot.
			//-----
			bool Origin::Write(const QString& projectRoot, Origin const& origin)
			{
				if (projectRoot.isEmpty())
				{
					return false;
				}

				QDir().mkpath(projectRoot);

				QJsonObject root;
				root.insert(QStringLiteral("schemaVersion"), origin._SchemaVersion);
				root.insert(QStringLiteral("creationKind"), origin._CreationKind);
				root.insert(QStringLiteral("createdAt"), origin._CreatedAt);
				root.insert(QStringLiteral("createdByAwmVersion"), origin._CreatedByAwmVersion);
				root.insert(QStringLiteral("sourceTemplateId"), origin._SourceTemplateId);
				root.insert(
					QStringLiteral("cpuType"),
					AwmConst::Inst()->GetECpuTypeToString(origin._CpuType));
				root.insert(
					QStringLiteral("projectVersionType"),
					ProjectVersionTypeToString(origin._ProjectVersionType));
				root.insert(QStringLiteral("vendor"), origin._Vendor);
				root.insert(QStringLiteral("projectName"), origin._ProjectName);
				root.insert(QStringLiteral("ipxactVersion"), origin._IpxactVersion);
				root.insert(QStringLiteral("socName"), origin._SocName);

				const QByteArray bytes = QJsonDocument(root).toJson(QJsonDocument::Indented);
				QFile file(MetaFilePath(projectRoot));
				if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
				{
					return false;
				}
				const qint64 written = file.write(bytes);
				file.close();
				return written == bytes.size();
			}

			//-----
			// Function: Origin::WriteIfMissing()
			// Date: 11.09.2026
			//-----
			bool Origin::WriteIfMissing(const QString& projectRoot, Origin const& origin)
			{
				if (Exists(projectRoot))
				{
					return true;
				}
				return Write(projectRoot, origin);
			}

			//-----
			// Function: Origin::Read()
			// Date: 11.09.2026
			//-----
			Origin Origin::Read(const QString& projectRoot)
			{
				Origin origin;
				if (projectRoot.isEmpty())
				{
					return origin;
				}

				QFile file(MetaFilePath(projectRoot));
				if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
				{
					return origin;
				}
				const QByteArray bytes = file.readAll();
				file.close();

				QJsonParseError parseError;
				const QJsonDocument doc = QJsonDocument::fromJson(bytes, &parseError);
				if (parseError.error != QJsonParseError::NoError || !doc.isObject())
				{
					return origin;
				}

				const QJsonObject root = doc.object();
				origin._SchemaVersion = root.value(QStringLiteral("schemaVersion")).toInt(0);
				origin._CreationKind = root.value(QStringLiteral("creationKind")).toString();
				origin._CreatedAt = root.value(QStringLiteral("createdAt")).toString();
				origin._CreatedByAwmVersion =
					root.value(QStringLiteral("createdByAwmVersion")).toString();
				origin._SourceTemplateId =
					root.value(QStringLiteral("sourceTemplateId")).toString();
				origin._CpuType = AwmConst::Inst()->GetECpuTypeFromString(
					root.value(QStringLiteral("cpuType")).toString());
				origin._ProjectVersionType = ProjectVersionTypeFromString(
					root.value(QStringLiteral("projectVersionType")).toString());
				origin._Vendor = root.value(QStringLiteral("vendor")).toString();
				origin._ProjectName = root.value(QStringLiteral("projectName")).toString();
				origin._IpxactVersion = root.value(QStringLiteral("ipxactVersion")).toString();
				origin._SocName = root.value(QStringLiteral("socName")).toString();
				origin._LoadedFromJson = (origin._SchemaVersion >= 1);
				return origin;
			}

			//-----
			// Function: Origin::ReadWithFallback()
			// Date: 11.09.2026
			// Prefer json; else Project/cpuType from awm.conf for legacy projects.
			//-----
			Origin Origin::ReadWithFallback(const QString& projectRoot)
			{
				if (Exists(projectRoot))
				{
					return Read(projectRoot);
				}

				Origin origin;
				if (projectRoot.isEmpty())
				{
					return origin;
				}

				const QString confPath =
					QDir(projectRoot).filePath(QStringLiteral(AWM_PROJECT_CONF_FILE_NAME));
				if (!QFileInfo::exists(confPath))
				{
					return origin;
				}

				const QSettings settings(confPath, QSettings::IniFormat);
				const QString cpuText = settings.value(QStringLiteral("Project/cpuType")).toString();
				if (!cpuText.isEmpty())
				{
					origin._CpuType = AwmConst::Inst()->GetECpuTypeFromString(cpuText);
				}
				origin._LoadedFromJson = false;
				return origin;
			}

			//-----
			// Function: Origin::IsKnown()
			// Date: 11.09.2026
			//-----
			bool Origin::IsKnown() const
			{
				return _LoadedFromJson && _SchemaVersion >= 1;
			}

			int Origin::SchemaVersion() const
			{
				return _SchemaVersion;
			}

			const QString& Origin::CreationKind() const
			{
				return _CreationKind;
			}

			const QString& Origin::CreatedAt() const
			{
				return _CreatedAt;
			}

			const QString& Origin::CreatedByAwmVersion() const
			{
				return _CreatedByAwmVersion;
			}

			const QString& Origin::SourceTemplateId() const
			{
				return _SourceTemplateId;
			}

			ECpuType Origin::CpuType() const
			{
				return _CpuType;
			}

			EProjectVersionType Origin::ProjectVersionType() const
			{
				return _ProjectVersionType;
			}

			const QString& Origin::Vendor() const
			{
				return _Vendor;
			}

			const QString& Origin::ProjectName() const
			{
				return _ProjectName;
			}

			const QString& Origin::IpxactVersion() const
			{
				return _IpxactVersion;
			}

			const QString& Origin::SocName() const
			{
				return _SocName;
			}

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
