#pragma once

#include <AL_Model/Project/Provider/Synthesis/Base_syn.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Synthesis
			{
				/*!
				 * Demo Generate SDC: convert Project Library SDC files to synthesis/sdc.
				 * Added: 13.09.2026
				 *
				 * Output is demo-only and must not feed Run Synthesis / DC (REPO_IMPL/sdc).
				 */
				class generate_sdc : public Base
				{
					Q_OBJECT

				private:
					//! Concurrent worker completion watcher. Added: 13.09.2026
					QScopedPointer<QFutureWatcher<void>> _FutureWatcher;

					/*!
					 * Collect Project Library SDC paths that match supported IP module keys.
					 * Added: 13.09.2026
					 * Changed: 13.09.2026 — Non-const; GetModelSet() is non-const.
					 *
					 * @return List of (moduleKey, absoluteOriginPath) pairs.
					 */
					QList<QPair<QString, QString>> CollectSupportedSdcJobs();

					/*!
					 * Resolve an IP-XACT file name to an absolute local path.
					 * Added: 13.09.2026
					 *
					 * @param [in] fileNameFromXml Path as stored in the component XML.
					 * @param [in] componentXmlDir Directory of the component XML file.
					 * @return Absolute path, or empty when unresolved.
					 */
					QString ResolveSdcAbsolutePath(
						const QString& fileNameFromXml,
						const QString& componentXmlDir) const;

					/*!
					 * Match a supported module key inside a path or VLNV name.
					 * Added: 13.09.2026
					 *
					 * @param [in] haystack Path or name to search (case insensitive).
					 * @return Module key such as alcldma0100, or empty.
					 */
					QString MatchSupportedModuleKey(const QString& haystack) const;

					/*!
					 * Copy ROA_TOP SDC seeds from [SOC]_impl/sdc/ROA_TOP into the demo folder.
					 * Added: 13.09.2026
					 * Changed: 22.09.2026 — ROA_TOP.sdc keeps its name (no ALA53 rename).
					 *
					 * ROA_TOP.sdc and CMU_TOP.sdc keep their names.
					 * Missing source files are skipped with a log line.
					 *
					 * @param [in] outDir Demo synthesis/sdc destination directory.
					 */
					void CopyRoaTopSdcSeeds(const QString& outDir) const;

				public:
					explicit generate_sdc(
						QSharedPointer<AL_Model::Project::ModelSet> modelSet,
						QObject* parent);

				private slots:
					void slot_GenerateSdc();
					void slot_GenerateSdcFinished();
				};
			}
		}
	}
}
