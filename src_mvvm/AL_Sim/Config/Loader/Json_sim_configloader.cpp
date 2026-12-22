#include <AL_Sim/BuildOptions.h>

#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Props/RepoMacroPathResolve.h>
#include <AL_Sim/Config/Loader/Json.h>

namespace
{
	namespace Local
	{
		//-----
		// Function: Local::ResolveRepoPrefix()
		// Date: 18.11.2026
		// Replaces a leading $(REPO_*) or ${REPO_*} with the matching root.
		// An empty string stays empty. A string with no known prefix is kept.
		//-----
		QString ResolveRepoPrefix(
			const QString& rawPath,
			const QString& repoDesignDir,
			const QString& repoSimDir,
			const QString& repoImplDir,
			const QString& repoToolDir,
			const QString& repoAwmDir)
		{
			if (rawPath.isEmpty())
			{
				return QString();
			}

			QString absolutePath;
			const bool matched = AL_Comm::Props::TryResolveRepoMacroFilePath(
				rawPath,
				repoDesignDir,
				repoSimDir,
				repoImplDir,
				repoToolDir,
				repoAwmDir,
				&absolutePath);
			if (matched)
			{
				return absolutePath;
			}

			return rawPath;
		}

		//-----
		// Function: Local::OsKeySuffix()
		// Date: 23.11.2026
		// Windows uses -win. Linux uses -linux. The suffix is appended to a
		// missing plain key, as in tc_build_sh_file-win.
		//-----
		QString OsKeySuffix()
		{
#if (AWM_OS == AWM_OS_WIN)
			return QStringLiteral("-win");
#elif (AWM_OS == AWM_OS_LINUX)
			return QStringLiteral("-linux");
#else
#error "AWM_OS is not defined"
#endif
		}

		//-----
		// Function: Local::ValueForKey()
		// Date: 23.11.2026
		// Returns the plain key when it is present. When it is absent, returns
		// key-win on Windows or key-linux on Linux. A present key of the wrong
		// JSON type is still returned. found is false only when both keys are absent.
		//-----
		QJsonValue ValueForKey(const QJsonObject& object, const QString& key, bool* found)
		{
			if (object.contains(key))
			{
				if (found != nullptr)
				{
					*found = true;
				}
				return object.value(key);
			}

			// OS-specific key used only when the plain key is absent. Added: 23.11.2026
			const QString osKey = key + OsKeySuffix();
			if (object.contains(osKey))
			{
				if (found != nullptr)
				{
					*found = true;
				}
				return object.value(osKey);
			}

			if (found != nullptr)
			{
				*found = false;
			}
			return QJsonValue(QJsonValue::Undefined);
		}

		//-----
		// Function: Local::ObjectForKey()
		// Date: 23.11.2026
		// Returns the object at key, or at key-win / key-linux when key is absent.
		// A missing object or a non-object value is empty.
		//-----
		QJsonObject ObjectForKey(const QJsonObject& object, const QString& key)
		{
			// True when the plain key or the OS key is present. Added: 23.11.2026
			bool found = false;
			const QJsonValue value = ValueForKey(object, key, &found);
			if (!found || !value.isObject())
			{
				return QJsonObject();
			}

			return value.toObject();
		}

		//-----
		// Function: Local::ResolveConfigPath()
		// Changed: 23.11.2026 — Read key, then key-win or key-linux when key is absent.
		// A present key of the wrong type stays empty and does not use the OS key.
		// Changed: 18.11.2026 — Prefix replacement is Local::ResolveRepoPrefix().
		// Changed: 16.11.2026 — Pass the REPO_AWM root through to the macro resolver.
		// Date: 16.11.2026
		// Resolves one string key. A missing or empty key returns empty and does not
		// affect any other key. A known repo macro uses the caller-supplied roots.
		// A path with no known macro is kept as written.
		//-----
		QString ResolveConfigPath(
			const QJsonObject& object,
			const QString& key,
			const QString& repoDesignDir,
			const QString& repoSimDir,
			const QString& repoImplDir,
			const QString& repoToolDir,
			const QString& repoAwmDir)
		{
			// True when the plain key or the OS key is present. Added: 23.11.2026
			bool found = false;
			const QJsonValue value = ValueForKey(object, key, &found);
			if (!found || !value.isString())
			{
				return QString();
			}

			const QString rawPath = value.toString().trimmed();
			if (rawPath.isEmpty())
			{
				return QString();
			}

			return ResolveRepoPrefix(
				rawPath,
				repoDesignDir,
				repoSimDir,
				repoImplDir,
				repoToolDir,
				repoAwmDir);
		}

		//-----
		// Function: Local::ToolServerObject()
		// Date: 27.11.2026
		// Returns tool_server when it is an object. A missing or non-object value is empty.
		//-----
		QJsonObject ToolServerObject(const QJsonObject& root)
		{
			const QJsonValue toolValue = root.value(QStringLiteral("tool_server"));
			if (!toolValue.isObject())
			{
				return QJsonObject();
			}

			return toolValue.toObject();
		}

		//-----
		// Function: Local::ToolServerRemoteObject()
		// Changed: 30.11.2026 — Choose remote.<userid> when that key is an object.
		// Otherwise use remote.default. A remote object that still has server_addr
		// directly is the previous single endpoint and is returned as-is.
		// Date: 27.11.2026
		// Returns tool_server.remote when it is an object. A missing or non-object value is empty.
		//-----
		QJsonObject ToolServerRemoteObject(const QJsonObject& root)
		{
			const QJsonObject toolObject = ToolServerObject(root);
			const QJsonValue remoteValue = toolObject.value(QStringLiteral("remote"));
			if (!remoteValue.isObject())
			{
				return QJsonObject();
			}

			const QJsonObject remoteObject = remoteValue.toObject();
			// Changed: 30.11.2026 — Keep a flat remote.server_addr file working.
			if (remoteObject.value(QStringLiteral("server_addr")).isString())
			{
				return remoteObject;
			}

			// Changed: 30.11.2026 — Match AwmConst userid. "default" is the fallback key, not a userid.
			const QString userId = AwmConst::Inst()->GetUserID();
			if (!userId.isEmpty())
			{
				const QStringList keys = remoteObject.keys();
				for (const QString& key : keys)
				{
					if (key.compare(QStringLiteral("default"), Qt::CaseInsensitive) == 0)
					{
						continue;
					}
					if (key.compare(userId, Qt::CaseInsensitive) != 0)
					{
						continue;
					}
					const QJsonValue entry = remoteObject.value(key);
					if (entry.isObject())
					{
						return entry.toObject();
					}
				}
			}

			const QJsonValue defaultValue = remoteObject.value(QStringLiteral("default"));
			if (defaultValue.isObject())
			{
				return defaultValue.toObject();
			}

			return QJsonObject();
		}

		//-----
		// Function: Local::ReadToolServerType()
		// Changed: 30.11.2026 — Read type, then type-win or type-linux, through ValueForKey.
		// Changed: 27.11.2026 — Read tool_server.type. remote, wsl, and local replace the bool flag.
		// local is Local_Win on Windows and Local_Linux on Linux. A missing or unknown value stays Remote.
		// Changed: 27.11.2026 — Read tool_server.remote. The object key matches test_case.
		// Changed: 23.11.2026 — Read tool-server.remote on Windows and Linux.
		// A missing object, a missing key, or a non-bool stays true.
		// Changed: 23.11.2026 — Linux always returns true and does not read the JSON.
		// Windows reads only remote-server.disabled-win. A missing object, a missing
		// key, or a non-bool stays false. disabled and disabled-winnote are ignored.
		// Changed: 23.11.2026 — Read disabled, then disabled-win or disabled-linux
		// when disabled is absent. disabled-winnote and disabled-linux-note are ignored.
		// Date: 23.11.2026
		// A missing object, a missing key, or an unknown string returns Remote.
		//-----
		AL_Sim::Config::Item::ToolServer::EType ReadToolServerType(const QJsonObject& root)
		{
			// Changed: 30.11.2026 — type-win and type-linux apply when the plain type key is absent.
			// A missing object, a missing key, or an unknown string stays Remote.
			if (!root.value(QStringLiteral("tool_server")).isObject())
			{
				return AL_Sim::Config::Item::ToolServer::EType::Remote;
			}

			bool typeFound = false;
			const QJsonValue typeValue = ValueForKey(ToolServerObject(root), QStringLiteral("type"), &typeFound);
			if (!typeFound || !typeValue.isString())
			{
				return AL_Sim::Config::Item::ToolServer::EType::Remote;
			}

			const QString typeName = typeValue.toString().trimmed();
			if (typeName.compare(QStringLiteral("remote"), Qt::CaseInsensitive) == 0)
			{
				return AL_Sim::Config::Item::ToolServer::EType::Remote;
			}
			else if (typeName.compare(QStringLiteral("wsl"), Qt::CaseInsensitive) == 0)
			{
				return AL_Sim::Config::Item::ToolServer::EType::WSL;
			}
			else if (typeName.compare(QStringLiteral("local"), Qt::CaseInsensitive) == 0)
			{
#if (AWM_OS == AWM_OS_WIN)
				return AL_Sim::Config::Item::ToolServer::EType::Local_Win;
#elif (AWM_OS == AWM_OS_LINUX)
				return AL_Sim::Config::Item::ToolServer::EType::Local_Linux;
#else
#error "AWM_OS is not defined"
#endif
			}
			else
			{
				return AL_Sim::Config::Item::ToolServer::EType::Remote;
			}
		}

		//-----
		// Function: Local::ReadToolServerAddr()
		// Changed: 30.11.2026 — Read the userid entry, or default, via ToolServerRemoteObject.
		// Changed: 27.11.2026 — Read tool_server.remote.server_addr. A missing object uses the soc_awm address.
		// Date: 27.11.2026
		// Returns tool_server.remote.server_addr. A missing or non-string value is the soc_awm address.
		//-----
		QString ReadToolServerAddr(const QJsonObject& root)
		{
			const QString fallback = AwmConst::Inst()->GetRemoveServerAddr_soc_awm();
			if (!root.value(QStringLiteral("tool_server")).isObject())
			{
				return fallback;
			}

			const QJsonValue addrValue = ToolServerRemoteObject(root).value(QStringLiteral("server_addr"));
			if (!addrValue.isString())
			{
				return fallback;
			}

			return addrValue.toString().trimmed();
		}

		//-----
		// Function: Local::ReadToolServerPort()
		// Changed: 30.11.2026 — Read the userid entry, or default, via ToolServerRemoteObject.
		// Changed: 27.11.2026 — Read tool_server.remote.server_port_number. A missing object uses the soc_awm port.
		// Date: 27.11.2026
		// Returns tool_server.remote.server_port_number. A missing or non-number value is the soc_awm port.
		//-----
		int ReadToolServerPort(const QJsonObject& root)
		{
			const int fallback = AwmConst::Inst()->GetRemoveServerPort_soc_awm();
			if (!root.value(QStringLiteral("tool_server")).isObject())
			{
				return fallback;
			}

			const QJsonValue portValue = ToolServerRemoteObject(root).value(QStringLiteral("server_port_number"));
			if (!portValue.isDouble())
			{
				return fallback;
			}

			return portValue.toInt();
		}

		//-----
		// Function: Local::ReadToolServerProjectRootPath()
		// Changed: 30.11.2026 — Read the userid entry, or default, via ToolServerRemoteObject.
		// Changed: 27.11.2026 — Read tool_server.remote.server_prject_root_path. A missing object stays empty.
		// Date: 27.11.2026
		// Returns tool_server.remote.server_prject_root_path. A missing or non-string value is empty.
		//-----
		QString ReadToolServerProjectRootPath(const QJsonObject& root)
		{
			if (!root.value(QStringLiteral("tool_server")).isObject())
			{
				return QString();
			}

			const QJsonValue rootValue = ToolServerRemoteObject(root).value(QStringLiteral("server_prject_root_path"));
			if (!rootValue.isString())
			{
				return QString();
			}

			return rootValue.toString().trimmed();
		}

		//-----
		// Function: Local::ReadJsonString()
		// Changed: 23.11.2026 — Read key, then key-win or key-linux when key is absent.
		// A present key of the wrong type stays empty and does not use the OS key.
		// Date: 18.11.2026
		// Returns one trimmed string value. A missing or non-string key is empty.
		// ${REPO_*}, ${AWM_*}, and #{...} stay in the text.
		//-----
		QString ReadJsonString(const QJsonObject& object, const QString& key)
		{
			// True when the plain key or the OS key is present. Added: 23.11.2026
			bool found = false;
			const QJsonValue value = ValueForKey(object, key, &found);
			if (!found || !value.isString())
			{
				return QString();
			}

			return value.toString().trimmed();
		}

		//-----
		// Function: Local::LookupJsonString()
		// Changed: 23.11.2026 — Each path segment uses the plain key, then the OS key
		// when that plain key is absent.
		// Changed: 18.11.2026 — Example key is test_bench.tb_path.
		// Date: 18.11.2026
		// Walks a dotted key from the document root. test_bench.tb_path is
		// root["test_bench"]["tb_path"]. Returns false when a step is missing
		// or the leaf is not a string.
		//-----
		bool LookupJsonString(const QJsonObject& root, const QString& dottedKey, QString* value)
		{
			if (value == nullptr)
			{
				return false;
			}
			value->clear();

			// Segments of a #{...} key, split on '.'. Added: 18.11.2026
			const QStringList parts = dottedKey.split(QLatin1Char('.'), Qt::SkipEmptyParts);
			if (parts.isEmpty())
			{
				return false;
			}

			QJsonValue current(root);
			for (const QString& part : parts)
			{
				if (!current.isObject())
				{
					return false;
				}
				const QJsonObject object = current.toObject();
				// True when this path segment or its OS key is present. Added: 23.11.2026
				bool found = false;
				const QJsonValue next = ValueForKey(object, part, &found);
				if (!found)
				{
					return false;
				}
				current = next;
			}
			if (!current.isString())
			{
				return false;
			}

			*value = current.toString();
			return true;
		}

		//-----
		// Function: Local::ExpandHashKeys()
		// Date: 18.11.2026
		// Replaces #{dotted.key} with that JSON string. The replacement is the
		// raw value, so ${REPO_*} and ${AWM_*} stay. A missing key leaves the
		// token. Nested #{...} in the replacement is expanded until depth 8.
		//-----
		QString ExpandHashKeys(const QString& text, const QJsonObject& root, int depth)
		{
			if (text.isEmpty() || depth > 8 || !text.contains(QStringLiteral("#{")))
			{
				return text;
			}

			// #{dotted.key}. Added: 18.11.2026
			static const QRegularExpression token(QStringLiteral(R"(#\{([^}]+)\})"));
			// Text with each #{...} replaced. Added: 18.11.2026
			QString expanded;
			expanded.reserve(text.size());
			// Index of the first character not yet copied. Added: 18.11.2026
			qsizetype last = 0;
			QRegularExpressionMatchIterator matches = token.globalMatch(text);
			while (matches.hasNext())
			{
				const QRegularExpressionMatch match = matches.next();
				expanded.append(text.mid(last, match.capturedStart() - last));
				// Dotted JSON key inside #{}. Added: 18.11.2026
				const QString key = match.captured(1).trimmed();
				// Raw string stored at that key. Added: 18.11.2026
				QString rawValue;
				if (!LookupJsonString(root, key, &rawValue))
				{
					expanded.append(match.captured(0));
				}
				else
				{
					expanded.append(ExpandHashKeys(rawValue, root, depth + 1));
				}
				last = match.capturedEnd();
			}
			expanded.append(text.mid(last));
			return expanded;
		}
	}
}

namespace AL_Sim
{
	namespace Config
	{
		namespace Loader
		{
			//-----
			// Function: Json::Json()
			// Changed: 14.12.2026 — Read synthesis.awm_gen_file_path, awm_gen_file_sdc_list, and
			// awm_gen_file_verilog_list. #{...} in the list paths is expanded before the repo
			// prefix. Context strings stay raw. A missing key leaves only that field empty.
			// Changed: 27.11.2026 — Store tool_server.remote_server_prject_root_path and rebuild
			// remote project roots before Windows remote path resolution. A missing path stays empty.
			// Changed: 24.11.2026 — Read synthesis.sh_path_file and awm_log_path_file.
			// ${AWM_*} stays in the stored paths. A missing object or key leaves that field empty.
			// Changed: 23.11.2026 — Read tool-server.remote on Windows and Linux.
			// A missing or non-bool stays true. Other keys still use the plain name, then key-win or key-linux.
			// Changed: 23.11.2026 — Linux always stores remote-server disabled true.
			// Windows reads only remote-server.disabled-win. A missing or non-bool stays false.
			// Other keys still use the plain name, then key-win or key-linux.
			// Changed: 23.11.2026 — Each key is read as the plain name, then key-win or
			// key-linux when that name is absent. disabled uses the same rule.
			// Changed: 23.11.2026 — Read remote-server["os.windows"] on Windows and
			// remote-server["os.linux"] on Linux. A missing or non-bool disabled stays
			// false on Windows and true on Linux. disabled-note is ignored.
			// Changed: 18.11.2026 — Read regression.sh_path_file and awm_log_path_file.
			// Context stays raw. A missing key leaves only that field empty.
			// Changed: 18.11.2026 — Read test_bench.sh_path_file, awm_log_path_file, tb_path,
			// tb_name, sim_rtl_flist_path, and sim_rtl_flist_name. Context stays raw.
			// #{...} in sim_rtl_flist_path is expanded before the repo prefix is resolved.
			// Changed: 18.11.2026 — Stored tokens stay. Getters do not replace date, time, or test-bench tokens.
			// Changed: 18.11.2026 — Resolve test_bench sim_rtl.f. #{dotted.key} is the raw JSON string.
			// Changed: 18.11.2026 — Stored path still keeps date and time tokens. Getters replace them.
			// Changed: 18.11.2026 — Resolve test_bench.path into Item::TestBench.
			// ${AWM_TEST_BENCH}, ${AWM_DATE_MMDD}, and ${AWM_TIME_HHmm} stay in the path.
			// Changed: 17.11.2026 — Resolve test_case.regression_sh_file, regression_log_path,
			// and regression_log_file_name. A missing key leaves only that field empty.
			// Changed: 17.11.2026 — Resolve test_case.tc_build_sh_file, tc_build_log_path,
			// and tc_build_log_file_name. A missing key leaves only that field empty.
			// Changed: 17.11.2026 — Resolve test_bench.log_path and test_bench.log_file_name.
			// log_path is a directory. log_file_name is resolved once. A missing key
			// leaves only that field empty.
			// Changed: 17.11.2026 — Resolve test_bench.log_file with the local roots and, on
			// Windows, the remote roots. A missing key leaves only the log paths empty.
			// Changed: 16.11.2026 — Build Item::TestCase and Item::TestBench. Windows also
			// resolves the same keys with the remote roots. Linux ignores those roots.
			// Changed: 16.11.2026 — Resolve REPO_AWM with the caller-supplied awm root.
			// Changed: 16.11.2026 — Read test_case.xml_file, test_case.path, and make_tb.sh_file.
			// Changed: 16.11.2026 — Resolve testcase_xml_file and testcase_path independently.
			// Date: 14.11.2026
			// Reads testcase_xml_file and resolves a leading repo macro with the caller roots.
			//-----
			Json::Json(
				const QString& simCfgJsonPath,
				const QString& repoDesignDir,
				const QString& repoSimDir,
				const QString& repoImplDir,
				const QString& repoToolDir,
				const QString& repoAwmDir,
				const QString& remoteRepoDesignDir,
				const QString& remoteRepoSimDir,
				const QString& remoteRepoImplDir,
				const QString& remoteRepoToolDir,
				const QString& remoteRepoAwmDir)
			{
				if (simCfgJsonPath.isEmpty())
				{
					return;
				}

				QFile file(simCfgJsonPath);
				if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
				{
					return;
				}

				const QByteArray bytes = file.readAll();
				file.close();

				QJsonParseError parseError;
				const QJsonDocument doc = QJsonDocument::fromJson(bytes, &parseError);
				if (parseError.error != QJsonParseError::NoError || !doc.isObject())
				{
					return;
				}

				const QJsonObject root = doc.object();
				// Changed: 27.11.2026 — Store tool_server.type and tool_server.remote.server_*.
				// local becomes Local_Win or Local_Linux. A missing type stays Remote.
				// A missing address or port uses the soc_awm host. A missing project root stays empty.
				// Changed: 27.11.2026 — Store tool_server.remote_server_prject_root_path.
				// A missing or non-string value stays empty.
				// Changed: 27.11.2026 — Store tool_server.remote, remote_server_addr, and
				// remote_server_port_number. A missing address or port uses the soc_awm host.
				// Changed: 23.11.2026 — Store tool-server.remote. A missing object, a missing
				// key, or a non-bool stays true on Windows and on Linux.
				// Changed: 23.11.2026 — Linux stores true without reading the JSON flag.
				// Windows stores remote-server.disabled-win, or false when that value is
				// missing or not a bool.
				// Changed: 23.11.2026 — Store remote-server.disabled. A missing disabled key
				// uses disabled-win or disabled-linux. A missing bool keeps the OS default.
				// Changed: 23.11.2026 — Store remote-server.disabled for this OS. A missing
				// or non-bool value keeps false on Windows and true on Linux.
				_ToolServer = Item::ToolServer(
					Local::ReadToolServerType(root),
					Local::ReadToolServerAddr(root),
					Local::ReadToolServerPort(root),
					Local::ReadToolServerProjectRootPath(root));
				// Changed: 27.11.2026 — Rebuild remote project roots from the loaded
				// tool_server.remote_server_prject_root_path before remote REPO resolution.
				// A missing path keeps REMOTE_PROJECT_ROOT_PATH. A missing file does not reach here.
				AwmProperties* props = AwmProperties::Inst();
				if (props != nullptr)
				{
					props->ResetRemoteProjectDefaults(_ToolServer.RemoteProjectRootPath());
				}
				// test_case.xml_file and test_case.source_path. A missing object leaves both empty. Added: 16.11.2026
				const QJsonObject testCase = Local::ObjectForKey(root, QStringLiteral("test_case"));
				const QString xmlLocal = Local::ResolveConfigPath(
					testCase,
					QStringLiteral("xml_file"),
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);
				const QString sourceLocal = Local::ResolveConfigPath(
					testCase,
					QStringLiteral("source_path"),
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);
				// test_case.tc_build_sh_file, tc_build_log_path, and tc_build_log_file_name.
				// A missing key leaves only that field empty. Added: 17.11.2026
				const QString tcBuildShLocal = Local::ResolveConfigPath(
					testCase,
					QStringLiteral("tc_build_sh_file"),
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);
				const QString tcBuildLogLocal = Local::ResolveConfigPath(
					testCase,
					QStringLiteral("tc_build_log_path"),
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);
				const QString tcBuildLogFileName = Local::ResolveConfigPath(
					testCase,
					QStringLiteral("tc_build_log_file_name"),
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);
				// test_case.regression_sh_file, regression_log_path, and regression_log_file_name.
				// A missing key leaves only that field empty. Added: 17.11.2026
				const QString regressionShLocal = Local::ResolveConfigPath(
					testCase,
					QStringLiteral("regression_sh_file"),
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);
				const QString regressionLogLocal = Local::ResolveConfigPath(
					testCase,
					QStringLiteral("regression_log_path"),
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);
				const QString regressionLogFileName = Local::ResolveConfigPath(
					testCase,
					QStringLiteral("regression_log_file_name"),
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);

				// Changed: 18.11.2026 — Key renamed from sh_file. A missing object leaves the script path empty.
				// test_bench.sh_path_file. The context is the raw JSON string. Added: 18.11.2026
				const QJsonObject testBench = Local::ObjectForKey(root, QStringLiteral("test_bench"));
				const QString shContext = Local::ReadJsonString(testBench, QStringLiteral("sh_path_file"));
				const QString shLocal = Local::ResolveRepoPrefix(
					shContext,
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);
				// test_bench.awm_log_path_file is one file path. A missing key leaves only that field empty.
				// Added: 18.11.2026
				const QString awmLogContext = Local::ReadJsonString(testBench, QStringLiteral("awm_log_path_file"));
				const QString awmLogLocal = Local::ResolveRepoPrefix(
					awmLogContext,
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);
				// test_bench.tb_path and test_bench.tb_name. ${AWM_*} tokens stay in both strings.
				// Added: 18.11.2026
				const QString tbPathContext = Local::ReadJsonString(testBench, QStringLiteral("tb_path"));
				const QString tbPathLocal = Local::ResolveRepoPrefix(
					tbPathContext,
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);
				const QString tbNameContext = Local::ReadJsonString(testBench, QStringLiteral("tb_name"));
				// test_bench.sim_rtl_flist_path / sim_rtl_flist_name. #{dotted.key} is replaced
				// with the raw JSON string, then the repo prefix is resolved. The stored context
				// keeps #{...}. A missing key leaves only that field empty. Added: 18.11.2026
				const QString simRtlPathContext = Local::ReadJsonString(testBench, QStringLiteral("sim_rtl_flist_path"));
				const QString simRtlNameContext = Local::ReadJsonString(testBench, QStringLiteral("sim_rtl_flist_name"));
				// Template after #{...} replacement, still containing ${REPO_*} and ${AWM_*}. Added: 18.11.2026
				const QString simRtlPathTemplate = Local::ExpandHashKeys(simRtlPathContext, root, 0);
				const QString simRtlPathLocal = Local::ResolveRepoPrefix(
					simRtlPathTemplate,
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);

				// Changed: 18.11.2026 — Read regression.sh_path_file and awm_log_path_file.
				// The context is the raw JSON string. A missing object or key leaves only that field empty.
				const QJsonObject regression = Local::ObjectForKey(root, QStringLiteral("regression"));
				const QString regressionShPathContext = Local::ReadJsonString(regression, QStringLiteral("sh_path_file"));
				const QString regressionShPathLocal = Local::ResolveRepoPrefix(
					regressionShPathContext,
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);
				const QString regressionAwmLogContext = Local::ReadJsonString(regression, QStringLiteral("awm_log_path_file"));
				const QString regressionAwmLogLocal = Local::ResolveRepoPrefix(
					regressionAwmLogContext,
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);

				// Changed: 24.11.2026 — Read synthesis.sh_path_file and awm_log_path_file.
				// The context is the raw JSON string. A missing object or key leaves only that field empty.
				const QJsonObject synthesis = Local::ObjectForKey(root, QStringLiteral("synthesis"));
				const QString synthesisShPathContext = Local::ReadJsonString(synthesis, QStringLiteral("sh_path_file"));
				const QString synthesisShPathLocal = Local::ResolveRepoPrefix(
					synthesisShPathContext,
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);
				const QString synthesisAwmLogContext = Local::ReadJsonString(synthesis, QStringLiteral("awm_log_path_file"));
				const QString synthesisAwmLogLocal = Local::ResolveRepoPrefix(
					synthesisAwmLogContext,
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);
				// Changed: 14.12.2026 — Read awm_gen_file_path. The context stays raw.
				const QString synthesisAwmGenFilePathContext = Local::ReadJsonString(synthesis, QStringLiteral("awm_gen_file_path"));
				const QString synthesisAwmGenFilePathLocal = Local::ResolveRepoPrefix(
					synthesisAwmGenFilePathContext,
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);
				// Changed: 14.12.2026 — Expand #{...} in the list paths before the repo prefix.
				// The context strings stay raw.
				const QString synthesisAwmGenFileSdcListContext = Local::ReadJsonString(synthesis, QStringLiteral("awm_gen_file_sdc_list"));
				const QString synthesisAwmGenFileSdcListTemplate = Local::ExpandHashKeys(synthesisAwmGenFileSdcListContext, root, 0);
				const QString synthesisAwmGenFileSdcListLocal = Local::ResolveRepoPrefix(
					synthesisAwmGenFileSdcListTemplate,
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);
				const QString synthesisAwmGenFileVerilogListContext = Local::ReadJsonString(synthesis, QStringLiteral("awm_gen_file_verilog_list"));
				const QString synthesisAwmGenFileVerilogListTemplate = Local::ExpandHashKeys(synthesisAwmGenFileVerilogListContext, root, 0);
				const QString synthesisAwmGenFileVerilogListLocal = Local::ResolveRepoPrefix(
					synthesisAwmGenFileVerilogListTemplate,
					repoDesignDir,
					repoSimDir,
					repoImplDir,
					repoToolDir,
					repoAwmDir);

				// Windows resolves the same keys against the remote roots. Linux leaves them empty. Added: 16.11.2026
				QString xmlRemote;
				QString sourceRemote;
				QString tcBuildShRemote;
				QString tcBuildLogRemote;
				QString regressionShRemote;
				QString regressionLogRemote;
				QString shRemote;
				QString awmLogRemote;
				QString tbPathRemote;
				QString simRtlPathRemote;
				QString regressionShPathRemote;
				QString regressionAwmLogRemote;
				QString synthesisShPathRemote;
				QString synthesisAwmLogRemote;
				QString synthesisAwmGenFilePathRemote;
				QString synthesisAwmGenFileSdcListRemote;
				QString synthesisAwmGenFileVerilogListRemote;
#if (AWM_OS == AWM_OS_WIN)
				// Changed: 27.11.2026 — Use the remote dirs rebuilt from
				// tool_server.remote_server_prject_root_path. The constructor arguments
				// are the roots from before that reset.
				QString remoteDesignDir = remoteRepoDesignDir;
				QString remoteSimDir = remoteRepoSimDir;
				QString remoteImplDir = remoteRepoImplDir;
				QString remoteToolDir = remoteRepoToolDir;
				QString remoteAwmDir = remoteRepoAwmDir;
				if (props != nullptr)
				{
					const auto remoteDesign = props->RemoteProject_Default_design();
					const auto remoteSim = props->RemoteProject_Default_sim();
					const auto remoteImpl = props->RemoteProject_Default_impl();
					const auto remoteTool = props->RemoteProject_Default_tool();
					const auto remoteAwm = props->RemoteProject_Default_awm();
					if (remoteDesign && remoteSim && remoteImpl && remoteTool && remoteAwm)
					{
						remoteDesignDir = remoteDesign->Dir();
						remoteSimDir = remoteSim->Dir();
						remoteImplDir = remoteImpl->Dir();
						remoteToolDir = remoteTool->Dir();
						remoteAwmDir = remoteAwm->Dir();
					}
				}
				// Changed: 28.11.2026 — Shell ${REPO_*} roots use Project_Default_*()->Dir().
				// WSL Dir() is /mnt/<drive>/... so bash source paths match the shell view.
				// A null project or an empty Dir() keeps the IsRemote() fallback for that root.
				// Changed: 23.11.2026 — remote false resolves remote strings with the local repo roots.
				const auto shellRoot = [&](const auto& project, const QString& remoteDir, const QString& repoDir) -> QString
				{
					if (project && !project->Dir().isEmpty())
					{
						return project->Dir();
					}
					if (_ToolServer.IsRemote())
					{
						return remoteDir;
					}
					return repoDir;
				};
				const QString designRoot = shellRoot(_ToolServer.Project_Default_design(), remoteDesignDir, repoDesignDir);
				const QString simRoot = shellRoot(_ToolServer.Project_Default_sim(), remoteSimDir, repoSimDir);
				const QString implRoot = shellRoot(_ToolServer.Project_Default_impl(), remoteImplDir, repoImplDir);
				const QString toolRoot = shellRoot(_ToolServer.Project_Default_tool(), remoteToolDir, repoToolDir);
				const QString awmRoot = shellRoot(_ToolServer.Project_Default_awm(), remoteAwmDir, repoAwmDir);
				xmlRemote = Local::ResolveConfigPath(
					testCase,
					QStringLiteral("xml_file"),
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				sourceRemote = Local::ResolveConfigPath(
					testCase,
					QStringLiteral("source_path"),
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				tcBuildShRemote = Local::ResolveConfigPath(
					testCase,
					QStringLiteral("tc_build_sh_file"),
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				tcBuildLogRemote = Local::ResolveConfigPath(
					testCase,
					QStringLiteral("tc_build_log_path"),
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				regressionShRemote = Local::ResolveConfigPath(
					testCase,
					QStringLiteral("regression_sh_file"),
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				regressionLogRemote = Local::ResolveConfigPath(
					testCase,
					QStringLiteral("regression_log_path"),
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				// Changed: 18.11.2026 — Remote root resolves sh_path_file. The context string is shared.
				shRemote = Local::ResolveRepoPrefix(
					shContext,
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				// Changed: 18.11.2026 — Remote root resolves awm_log_path_file as one file path.
				awmLogRemote = Local::ResolveRepoPrefix(
					awmLogContext,
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				// Changed: 18.11.2026 — Remote root resolves tb_path. ${AWM_*} tokens stay.
				tbPathRemote = Local::ResolveRepoPrefix(
					tbPathContext,
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				// Changed: 18.11.2026 — Remote root resolves the expanded sim_rtl_flist_path template.
				simRtlPathRemote = Local::ResolveRepoPrefix(
					simRtlPathTemplate,
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				// Changed: 18.11.2026 — Remote root resolves regression.sh_path_file and awm_log_path_file.
				regressionShPathRemote = Local::ResolveRepoPrefix(
					regressionShPathContext,
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				regressionAwmLogRemote = Local::ResolveRepoPrefix(
					regressionAwmLogContext,
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				// Changed: 24.11.2026 — Remote root resolves synthesis.sh_path_file and awm_log_path_file.
				synthesisShPathRemote = Local::ResolveRepoPrefix(
					synthesisShPathContext,
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				synthesisAwmLogRemote = Local::ResolveRepoPrefix(
					synthesisAwmLogContext,
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				// Changed: 14.12.2026 — Remote root resolves awm_gen_file_path and the expanded list paths.
				synthesisAwmGenFilePathRemote = Local::ResolveRepoPrefix(
					synthesisAwmGenFilePathContext,
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				synthesisAwmGenFileSdcListRemote = Local::ResolveRepoPrefix(
					synthesisAwmGenFileSdcListTemplate,
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
				synthesisAwmGenFileVerilogListRemote = Local::ResolveRepoPrefix(
					synthesisAwmGenFileVerilogListTemplate,
					designRoot,
					simRoot,
					implRoot,
					toolRoot,
					awmRoot);
#else
				Q_UNUSED(remoteRepoDesignDir);
				Q_UNUSED(remoteRepoSimDir);
				Q_UNUSED(remoteRepoImplDir);
				Q_UNUSED(remoteRepoToolDir);
				Q_UNUSED(remoteRepoAwmDir);
#endif
				_TestCase = Item::TestCase(
					xmlLocal,
					xmlRemote,
					sourceLocal,
					sourceRemote,
					tcBuildShLocal,
					tcBuildShRemote,
					tcBuildLogLocal,
					tcBuildLogRemote,
					tcBuildLogFileName,
					regressionShLocal,
					regressionShRemote,
					regressionLogLocal,
					regressionLogRemote,
					regressionLogFileName);
				_TestBench = Item::TestBench(
					shContext,
					shLocal,
					shRemote,
					awmLogContext,
					awmLogLocal,
					awmLogRemote,
					tbPathContext,
					tbPathLocal,
					tbPathRemote,
					tbNameContext,
					simRtlPathContext,
					simRtlPathLocal,
					simRtlPathRemote,
					simRtlNameContext);
				_Regression = Item::Regression(
					regressionShPathContext,
					regressionShPathLocal,
					regressionShPathRemote,
					regressionAwmLogContext,
					regressionAwmLogLocal,
					regressionAwmLogRemote);
				// Changed: 14.12.2026 — Also store awm_gen_file_path, awm_gen_file_sdc_list, and
				// awm_gen_file_verilog_list. List contexts keep #{...}.
				// Changed: 24.11.2026 — Store synthesis.sh_path_file and awm_log_path_file.
				_Synthesis = Item::Synthesis(
					synthesisShPathContext,
					synthesisShPathLocal,
					synthesisShPathRemote,
					synthesisAwmLogContext,
					synthesisAwmLogLocal,
					synthesisAwmLogRemote,
					synthesisAwmGenFilePathContext,
					synthesisAwmGenFilePathLocal,
					synthesisAwmGenFilePathRemote,
					synthesisAwmGenFileSdcListContext,
					synthesisAwmGenFileSdcListLocal,
					synthesisAwmGenFileSdcListRemote,
					synthesisAwmGenFileVerilogListContext,
					synthesisAwmGenFileVerilogListLocal,
					synthesisAwmGenFileVerilogListRemote);
			}

			//-----
			// Function: Json::GetTestCaseXmlFileName()
			// Changed: 18.11.2026 — Return the stored XML path. GetXmlLocalPathFileName() now expands date tokens.
			// Changed: 16.11.2026 — Return the local XML path stored on Item::TestCase.
			// Date: 14.11.2026
			// Returns the path stored by the constructor.
			//-----
			QString& Json::GetTestCaseXmlFileName()
			{
				return _TestCase.StoredXmlLocalPathFileName();
			}

			//-----
			// Function: Json::GetTestCasePath()
			// Changed: 18.11.2026 — Return the stored source directory. GetSourceLocalPathName() now expands date tokens.
			// Changed: 16.11.2026 — Return the local source directory stored on Item::TestCase.
			// Date: 16.11.2026
			// Returns the testcase directory stored by the constructor.
			//-----
			QString& Json::GetTestCasePath()
			{
				return _TestCase.StoredSourceLocalPathName();
			}

			//-----
			// Function: Json::GetMakeTbShFile()
			// Changed: 18.11.2026 — Return the local path stored from test_bench.sh_path_file.
			// Changed: 18.11.2026 — Return the stored script path. GetMakeTBShPathFileName() now expands date tokens.
			// Changed: 16.11.2026 — Return the local script path stored on Item::TestBench.
			// Date: 16.11.2026
			// Returns the make_tb.sh_file path stored by the constructor.
			//-----
			QString& Json::GetMakeTbShFile()
			{
				return _TestBench.StoredShLocalPathFileName();
			}

			//-----
			// Function: Json::GetTestCase()
			// Date: 16.11.2026
			// Returns the testcase item filled by the constructor.
			//-----
			const Item::TestCase& Json::GetTestCase() const
			{
				return _TestCase;
			}

			//-----
			// Function: Json::GetTestBench()
			// Date: 16.11.2026
			// Returns the testbench item filled by the constructor.
			//-----
			const Item::TestBench& Json::GetTestBench() const
			{
				return _TestBench;
			}

			//-----
			// Function: Json::GetRegression()
			// Date: 18.11.2026
			// Returns the regression item filled by the constructor.
			//-----
			const Item::Regression& Json::GetRegression() const
			{
				return _Regression;
			}

			//-----
			// Function: Json::GetSynthesis()
			// Date: 24.11.2026
			// Returns the synthesis item filled by the constructor.
			//-----
			const Item::Synthesis& Json::GetSynthesis() const
			{
				return _Synthesis;
			}

			//-----
			// Function: Json::GetToolServer()
			// Changed: 27.11.2026 — The stored item holds tool_server.type. A missing type stays Remote.
			// Changed: 23.11.2026 — Returns the tool-server item. remote stays true when no bool was read.
			// Date: 23.11.2026
			// Returns the tool-server item filled from tool_server.type and tool_server.remote.
			//-----
			const Item::ToolServer& Json::GetToolServer() const
			{
				return _ToolServer;
			}

		}; // end of 'namespace Loader'
	}; // end of 'namespace Config'
}; // end of 'namespace AL_Sim'
