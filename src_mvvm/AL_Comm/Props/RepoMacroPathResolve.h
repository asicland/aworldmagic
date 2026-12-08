#pragma once

#include <AL_Comm/BuildOptionsH.h>

namespace AL_Comm
{
	namespace Props
	{
		// Changed: 16.11.2026 — Also matches REPO_AWM against repoAwmDir.
		/*!
		 * Resolve a leading $(REPO_*) or ${REPO_*} prefix against the supplied roots.
		 * Added: 13.11.2026
		 *
		 * Names are REPO_DESIGN, REPO_SIM, REPO_IMPL, REPO_TOOL, and REPO_AWM.
		 * $(NAME) is tried before ${NAME}. Comparison is case-insensitive. This is
		 * the single matcher used by ResolveRepoMacroFilePath() and
		 * File::GetAbsolutePathFileName().
		 *
		 * @param [in] relPath Path that may start with a repo macro.
		 * @param [in] repoDesignDir Absolute $(REPO_DESIGN) / ${REPO_DESIGN} root.
		 * @param [in] repoSimDir Absolute REPO_SIM root.
		 * @param [in] repoImplDir Absolute REPO_IMPL root.
		 * @param [in] repoToolDir Absolute REPO_TOOL root.
		 * @param [in] repoAwmDir Absolute REPO_AWM root.
		 * @param [out] absolutePath Composed path when the matching root is set.
		 *        Cleared when the prefix matches but that root is empty.
		 * @return True when relPath starts with a known repo macro in either delimiter.
		 */
		AL_COMM_EXPORT bool TryResolveRepoMacroFilePath(
			const QString& relPath,
			const QString& repoDesignDir,
			const QString& repoSimDir,
			const QString& repoImplDir,
			const QString& repoToolDir,
			const QString& repoAwmDir,
			QString* absolutePath);

		// Changed: 16.11.2026 — Also resolves REPO_AWM from Project_Default_awm.
		// Changed: 13.11.2026 — Also accepts ${REPO_*}. Still reads Project_Default_* roots only.
		/*!
		 * Resolve $(REPO_DESIGN), $(REPO_SIM), $(REPO_IMPL), $(REPO_TOOL), $(REPO_AWM) to an absolute path.
		 * Added: 04.09.2026
		 *
		 * Uses AwmProperties Project_Default_* Dir() roots. Ver1 sim root is
		 * [ProjectRoot]/[SOC]_sim via Default_sim. ${REPO_*} is accepted by the same
		 * matcher. Callers that pass remote roots use TryResolveRepoMacroFilePath().
		 *
		 * @param [in] relPath Path that may start with a $(REPO_*) or ${REPO_*} macro.
		 * @return Absolute path, or empty when no known macro prefix or repo root is unset.
		 */
		AL_COMM_EXPORT QString ResolveRepoMacroFilePath(const QString& relPath);

		/*!
		 * Directory that contains a Global Library component XML file.
		 * Added: 08.12.2026
		 *
		 * This directory is the IP Root. Parents are not searched. Global Library
		 * REPO_* macros are folders under IP Root/repo. Project roots are not used.
		 *
		 * @param [in] componentXmlPath Path of the component XML file.
		 * @return Absolute directory of that file, or empty when the path is empty.
		 */
		AL_COMM_EXPORT QString FindIpRoot(const QString& componentXmlPath);

		/*!
		 * Resolve a Global Library $(REPO_*) or ${REPO_*} path under the component XML directory.
		 * Added: 08.12.2026
		 *
		 * REPO_DESIGN, REPO_AWM, REPO_SIM, REPO_IMPL, and REPO_TOOL map to
		 * [IP Root]/repo/design, awm, sim, impl, and tool. A known macro is not
		 * resolved with Project_Default_*. An unknown prefix returns empty so the
		 * caller can keep an XML-relative path.
		 *
		 * @param [in] componentXmlPath Path of the component XML file. Its directory is the IP Root.
		 * @param [in] relPath Path that may start with a $(REPO_*) or ${REPO_*} macro.
		 * @return Absolute path, or empty when the prefix is unknown or the IP Root is unset.
		 */
		AL_COMM_EXPORT QString ResolveGlobalLibraryRepoMacroFilePath(
			const QString& componentXmlPath,
			const QString& relPath);

		// Changed: 16.11.2026 — Paths under Project_Default_awm encode as $(REPO_AWM).
		/*!
		 * Encode an absolute path as $(REPO_DESIGN|SIM|IMPL|TOOL|AWM)/remainder when it
		 * sits under a project repo root.
		 * Added: 13.09.2026
		 *
		 * Remainder uses forward slashes. Returns empty when the file is not under
		 * any configured repo root so callers can keep XML-relative paths.
		 *
		 * @param [in] absolutePath Local filesystem path (absolute or relative).
		 * @return Macro path, or empty when no repo root contains the file.
		 */
		AL_COMM_EXPORT QString EncodeRepoMacroFilePath(const QString& absolutePath);
	}

}; // end of 'namespace AL_Comm'
