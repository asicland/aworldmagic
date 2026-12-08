#pragma once

#include <AL_Comm/Synopsys/Verdi/HierarchyTree.h>

namespace AL_Interface
{

	class AL_INTERFACE_EXPORT BehaviorDesignToIPXact_VerdiExportHierachy
	{
	public:
		virtual QSharedPointer<AL_Comm::Synopsys::Verdi::HierarchyTree> ParseHierarchyTextFile(
			const QString& textFilePath,
			/*OUT*/ QString* errorMessage = nullptr,
			/*OUT*/ int* errorLine = nullptr
		) const = 0;
		
	};

	class AL_INTERFACE_EXPORT BehaviorDesignToIPXact_RtlList
	{
	public:
		virtual ~BehaviorDesignToIPXact_RtlList() = default;

		/*!
		 * Reads a VCS/Verilog-style \c .f list file, expands nested \c -f files, replaces \c $VAR / \c ${VAR}
		 * using \a environmentVariables (map keys without a leading \c '$'), skips lines starting with
		 * \c +incdir+, and returns ordinary source file paths in encounter order.
		 *
		 * \param listFilePath Absolute or relative path to the top-level list file (e.g. \c sim_list.f).
		 * \param environmentVariables Name-to-value map for shell-style variables (e.g. \c "REPO_DESIGN").
		 * \param errorMessage Optional human-readable message when the top-level file cannot be read.
		 */
		virtual QStringList CollectSourceFilesFromListFile(
			const QString& listFilePath,
			const QMap<QString, QString>& environmentVariables,
			QString* errorMessage = nullptr) const = 0;
	};


	class AL_INTERFACE_EXPORT BehaviorDesignToIPXact_VerilogParser
	{
	public:
		virtual ~BehaviorDesignToIPXact_VerilogParser() = default;

		/*!
		 * Returns whether \a verilogSourcePath refers to a readable file whose text contains a top-level
		 * Verilog \c module / \c macromodule definition named \a moduleName (case-sensitive).
		 */
		virtual bool SourceFileDefinesModule(
			const QString& verilogSourcePath,
			const QString& moduleName,
			QString* errorMessage = nullptr) const = 0;

		/*!
		 * Returns top-level Verilog \c module / \c macromodule names defined in \a verilogSourcePath,
		 * in file order. On read/parse failure returns an empty list and optionally sets \a errorMessage.
		 */
		virtual QStringList ListTopLevelModulesInSourceFile(
			const QString& verilogSourcePath,
			QString* errorMessage = nullptr) const = 0;
	};


	class AL_INTERFACE_EXPORT BehaviorDesignToIPXact_GenerateTemplateProject : public QObject
	{
		Q_OBJECT

	public:
		virtual ~BehaviorDesignToIPXact_GenerateTemplateProject() = default;

		virtual void Run() = 0;
	};

} // end of 'namespace AL_Interface'