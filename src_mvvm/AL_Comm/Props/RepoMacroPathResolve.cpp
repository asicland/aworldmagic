#include <AL_Comm/BuildOptions.h>

#include <AL_Comm/Props/RepoMacroPathResolve.h>
#include <AL_Comm/Props/AwmProperties.h>

namespace AL_Comm
{
	namespace Props
	{
		namespace
		{
			QString stripLeadingPathSeparators(QString s)
			{
				while (!s.isEmpty() && (s.at(0) == QLatin1Char('/') || s.at(0) == QLatin1Char('\\')))
				{
					s.remove(0, 1);
				}
				return s;
			}

			QString composeRepoRootAbsolutePath(const QString& repoRoot, QString remainder)
			{
				remainder = stripLeadingPathSeparators(remainder);
				if (remainder.isEmpty())
				{
					return QDir::cleanPath(repoRoot);
				}
				return QDir::cleanPath(QDir(repoRoot).absoluteFilePath(remainder));
			}

			QString normalizeAbsolutePath(const QString& path)
			{
				if (path.isEmpty())
				{
					return QString();
				}
				return QDir::cleanPath(QFileInfo(path).absoluteFilePath());
			}

#if (AWM_OS == AWM_OS_WIN)
			const Qt::CaseSensitivity kRepoPathCase = Qt::CaseInsensitive;
#else
			const Qt::CaseSensitivity kRepoPathCase = Qt::CaseSensitive;
#endif

			bool isPathUnderRepoRoot(const QString& fileAbs, const QString& rootAbs)
			{
				if (fileAbs.isEmpty() || rootAbs.isEmpty())
				{
					return false;
				}
				if (fileAbs.compare(rootAbs, kRepoPathCase) == 0)
				{
					return true;
				}
				const QString prefix = rootAbs + QLatin1Char('/');
				return fileAbs.startsWith(prefix, kRepoPathCase);
			}

			struct MacroRoot
			{
				const char* name;
				QString repoRoot;
			};

			namespace Local
			{
				// [IP Root]/repo/<folder>. Empty when the IP Root is unset. Added: 08.12.2026
				QString IpRepoDir(const QString& ipRoot, const char* folderName)
				{
					if (ipRoot.isEmpty())
					{
						return QString();
					}
					const QString child = QStringLiteral("repo/") + QString::fromLatin1(folderName);
					return QDir::cleanPath(QDir(ipRoot).filePath(child));
				}
			}

			// Leading $(NAME) or ${NAME} length, or -1. $(NAME) is tried first. Added: 13.11.2026
			int matchedRepoMacroPrefixLength(const QString& relPath, const char* name)
			{
				const QString macroName = QString::fromLatin1(name);
				const QString parenPrefix = QStringLiteral("$(") + macroName + QStringLiteral(")");
				if (relPath.startsWith(parenPrefix, Qt::CaseInsensitive))
				{
					return parenPrefix.size();
				}
				const QString bracePrefix = QStringLiteral("${") + macroName + QStringLiteral("}");
				if (relPath.startsWith(bracePrefix, Qt::CaseInsensitive))
				{
					return bracePrefix.size();
				}
				return -1;
			}

			// Changed: 16.11.2026 — Also fill REPO_AWM from Project_Default_awm.
			void fillProjectRepoMacroRoots(MacroRoot* maps, QString& designDir, QString& simDir,
				QString& implDir, QString& toolDir, QString& awmDir)
			{
				if (AwmProperties::Inst())
				{
					const auto dDesign = AwmProperties::Inst()->Project_Default_design();
					const auto dSim = AwmProperties::Inst()->Project_Default_sim();
					const auto dImpl = AwmProperties::Inst()->Project_Default_impl();
					const auto dTool = AwmProperties::Inst()->Project_Default_tool();
					const auto dAwm = AwmProperties::Inst()->Project_Default_awm();
					if (dDesign)
					{
						designDir = dDesign->Dir();
					}
					if (dSim)
					{
						simDir = dSim->Dir();
					}
					if (dImpl)
					{
						implDir = dImpl->Dir();
					}
					if (dTool)
					{
						toolDir = dTool->Dir();
					}
					if (dAwm)
					{
						awmDir = dAwm->Dir();
					}
				}

				maps[0] = { "REPO_DESIGN", designDir };
				maps[1] = { "REPO_SIM", simDir };
				maps[2] = { "REPO_IMPL", implDir };
				maps[3] = { "REPO_TOOL", toolDir };
				maps[4] = { "REPO_AWM", awmDir };
			}
		}

		//-----
		// Function: TryResolveRepoMacroFilePath()
		// Changed: 16.11.2026 — Match REPO_AWM against the caller-supplied awm root.
		// Date: 13.11.2026
		// Match $(REPO_*) or ${REPO_*} and compose against the caller-supplied roots.
		//-----
		bool TryResolveRepoMacroFilePath(
			const QString& relPath,
			const QString& repoDesignDir,
			const QString& repoSimDir,
			const QString& repoImplDir,
			const QString& repoToolDir,
			const QString& repoAwmDir,
			QString* absolutePath)
		{
			if (absolutePath == nullptr)
			{
				return false;
			}
			absolutePath->clear();

			const char* names[5] = { "REPO_DESIGN", "REPO_SIM", "REPO_IMPL", "REPO_TOOL", "REPO_AWM" };
			const QString roots[5] = { repoDesignDir, repoSimDir, repoImplDir, repoToolDir, repoAwmDir };
			for (int i = 0; i < 5; ++i)
			{
				const int matchedLength = matchedRepoMacroPrefixLength(relPath, names[i]);
				if (matchedLength < 0)
				{
					continue;
				}
				if (roots[i].isEmpty())
				{
					return true;
				}
				*absolutePath = composeRepoRootAbsolutePath(roots[i], relPath.mid(matchedLength));
				return true;
			}
			return false;
		}

		// Changed: 16.11.2026 — Pass the Project_Default_awm root for REPO_AWM.
		// Changed: 13.09.2026 — Share Project_Default_* roots with encodeRepoMacroFilePath().
		// Changed: 13.11.2026 — Delegate prefix matching to TryResolveRepoMacroFilePath so
		// ${REPO_*} uses the same Project_Default_* roots as $(REPO_*).
		//-----
		// Function: resolveRepoMacroFilePath()
		// Date: 04.09.2026
		// Map $(REPO_*) prefixes to Project_Default_* Dir() absolute paths for validation and UI.
		//-----
		QString ResolveRepoMacroFilePath(const QString& relPath)
		{
			QString designDir;
			QString simDir;
			QString implDir;
			QString toolDir;
			QString awmDir;
			MacroRoot maps[5];
			fillProjectRepoMacroRoots(maps, designDir, simDir, implDir, toolDir, awmDir);

			QString absolutePath;
			if (!TryResolveRepoMacroFilePath(
				relPath, designDir, simDir, implDir, toolDir, awmDir, &absolutePath))
			{
				return QString();
			}
			return absolutePath;
		}

		//-----
		// Function: FindIpRoot()
		// Date: 08.12.2026
		// IP Root is the directory of the component XML. Parent directories are not searched.
		//-----
		QString FindIpRoot(const QString& componentXmlPath)
		{
			if (componentXmlPath.isEmpty())
			{
				return QString();
			}
			return QDir::cleanPath(QFileInfo(componentXmlPath).absolutePath());
		}

		//-----
		// Function: ResolveGlobalLibraryRepoMacroFilePath()
		// Date: 08.12.2026
		// Map the five REPO_* macros to [IP Root]/repo/<folder>. Project_Default_* is not read.
		//-----
		QString ResolveGlobalLibraryRepoMacroFilePath(
			const QString& componentXmlPath,
			const QString& relPath)
		{
			const QString ipRoot = FindIpRoot(componentXmlPath);
			QString absolutePath;
			const bool knownRepoMacro = TryResolveRepoMacroFilePath(
				relPath,
				Local::IpRepoDir(ipRoot, "design"),
				Local::IpRepoDir(ipRoot, "sim"),
				Local::IpRepoDir(ipRoot, "impl"),
				Local::IpRepoDir(ipRoot, "tool"),
				Local::IpRepoDir(ipRoot, "awm"),
				&absolutePath);
			if (!knownRepoMacro)
			{
				return QString();
			}
			return absolutePath;
		}

		// Changed: 16.11.2026 — A path under Project_Default_awm encodes as $(REPO_AWM).
		// Changed: 13.11.2026 — MacroRoot stores the bare name; stored text stays $(REPO_*).
		//-----
		// Function: encodeRepoMacroFilePath()
		// Date: 13.09.2026
		// Map an on-disk path under Project_Default_* Dir() to $(REPO_*)/remainder.
		//-----
		QString EncodeRepoMacroFilePath(const QString& absolutePath)
		{
			const QString fileAbs = normalizeAbsolutePath(absolutePath);
			if (fileAbs.isEmpty())
			{
				return QString();
			}

			QString designDir;
			QString simDir;
			QString implDir;
			QString toolDir;
			QString awmDir;
			MacroRoot maps[5];
			fillProjectRepoMacroRoots(maps, designDir, simDir, implDir, toolDir, awmDir);

			int bestIndex = -1;
			int bestRootLen = -1;
			QString bestRootAbs;
			for (int i = 0; i < 5; ++i)
			{
				const QString rootAbs = normalizeAbsolutePath(maps[i].repoRoot);
				if (!isPathUnderRepoRoot(fileAbs, rootAbs))
				{
					continue;
				}
				if (rootAbs.size() > bestRootLen)
				{
					bestRootLen = rootAbs.size();
					bestIndex = i;
					bestRootAbs = rootAbs;
				}
			}
			if (bestIndex < 0)
			{
				return QString();
			}

			QString remainder = fileAbs.mid(bestRootAbs.size());
			remainder = stripLeadingPathSeparators(remainder);
			remainder.replace(QLatin1Char('\\'), QLatin1Char('/'));

			const QString macroPrefix = QStringLiteral("$(")
				+ QString::fromLatin1(maps[bestIndex].name)
				+ QStringLiteral(")");
			if (remainder.isEmpty())
			{
				return macroPrefix;
			}
			return macroPrefix + QLatin1Char('/') + remainder;
		}

	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
