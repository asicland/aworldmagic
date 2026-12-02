#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/Props/Project/Default_sim.h>
#include "Define.h"

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			Default_sim::Default_sim(QSharedPointer<Default const> defaultObj)
			{
				if (defaultObj->eProjectVersionType() == EProjectVersionType::Ver_1) {
					_Root = QStringLiteral("%1/%2_" PROJECT_V1_SUBDIR_SIM)
						.arg(defaultObj->Dir(), defaultObj->Vendor());
				}
				else {
					_Root = defaultObj->Dir();
				}

				_sim = _Root + QStringLiteral("/sim");
				_sim__test_case_xml = _sim + QStringLiteral("/test_case.xml");
				
				_source = _Root + QStringLiteral("/source");
				_source_testcase = _source + QStringLiteral("/test_case");
			}

			const QString& Default_sim::Dir() const
			{
				return _Root;
			}

			const QString& Default_sim::sim() const
			{
				return _sim;
			}

			const QString& Default_sim::sim__testcase_xml() const
			{
				return _sim__test_case_xml;
			}

			const QString& Default_sim::source() const
			{
				return _source;
			}

			const QString& Default_sim::source_testcase() const
			{
				return _source_testcase;
			}

			QString Default_sim::source_testcase(const QString& tcName) const
			{
				 return QStringLiteral("%1/%2").arg(this->source_testcase()).arg(tcName);
			}

			namespace
			{
				namespace Local
				{
					//-----
					// Function: Local::ReadMakeTbOption()
					// Date: 20.11.2026
					// Reads one Make TestBench option. A missing key stays on.
					//-----
					bool ReadMakeTbOption(const QString& key)
					{
						return QSettings().value(key, true).toBool();
					}

					//-----
					// Function: Local::WriteMakeTbOption()
					// Date: 20.11.2026
					// Stores one Make TestBench option and flushes the user ini.
					//-----
					void WriteMakeTbOption(const QString& key, bool enabled)
					{
						QSettings settings;
						settings.setValue(key, enabled);
						settings.sync();
					}
				}
			}

			//-----
			// Function: Default_sim::Get_MakeTbOption_SyncAwmFile()
			// Date: 20.11.2026
			// Reads Simulation/MakeTestBenchOption/SyncAwmFile. Missing stays on.
			//-----
			bool Default_sim::Get_MakeTbOption_SyncAwmFile()
			{
				return Local::ReadMakeTbOption(QStringLiteral("Simulation/MakeTestBenchOption/SyncAwmFile"));
			}

			//-----
			// Function: Default_sim::Set_MakeTbOption_SyncAwmFile()
			// Date: 20.11.2026
			// Writes Simulation/MakeTestBenchOption/SyncAwmFile and flushes the user ini.
			//-----
			void Default_sim::Set_MakeTbOption_SyncAwmFile(bool enabled)
			{
				Local::WriteMakeTbOption(QStringLiteral("Simulation/MakeTestBenchOption/SyncAwmFile"), enabled);
			}

			//-----
			// Function: Default_sim::Get_MakeTbOption_SyncDesignFile()
			// Date: 20.11.2026
			// Reads Simulation/MakeTestBenchOption/SyncDesignFile. Missing stays on.
			//-----
			bool Default_sim::Get_MakeTbOption_SyncDesignFile()
			{
				return Local::ReadMakeTbOption(QStringLiteral("Simulation/MakeTestBenchOption/SyncDesignFile"));
			}

			//-----
			// Function: Default_sim::Set_MakeTbOption_SyncDesignFile()
			// Date: 20.11.2026
			// Writes Simulation/MakeTestBenchOption/SyncDesignFile and flushes the user ini.
			//-----
			void Default_sim::Set_MakeTbOption_SyncDesignFile(bool enabled)
			{
				Local::WriteMakeTbOption(QStringLiteral("Simulation/MakeTestBenchOption/SyncDesignFile"), enabled);
			}

			//-----
			// Function: Default_sim::Get_MakeTbOption_SyncSimFile()
			// Date: 20.11.2026
			// Reads Simulation/MakeTestBenchOption/SyncSimFile. Missing stays on.
			//-----
			bool Default_sim::Get_MakeTbOption_SyncSimFile()
			{
				return Local::ReadMakeTbOption(QStringLiteral("Simulation/MakeTestBenchOption/SyncSimFile"));
			}

			//-----
			// Function: Default_sim::Set_MakeTbOption_SyncSimFile()
			// Date: 20.11.2026
			// Writes Simulation/MakeTestBenchOption/SyncSimFile and flushes the user ini.
			//-----
			void Default_sim::Set_MakeTbOption_SyncSimFile(bool enabled)
			{
				Local::WriteMakeTbOption(QStringLiteral("Simulation/MakeTestBenchOption/SyncSimFile"), enabled);
			}

			//-----
			// Function: Default_sim::Get_MakeTbOption_SyncToolFile()
			// Date: 20.11.2026
			// Reads Simulation/MakeTestBenchOption/SyncToolFile. Missing stays on.
			//-----
			bool Default_sim::Get_MakeTbOption_SyncToolFile()
			{
				return Local::ReadMakeTbOption(QStringLiteral("Simulation/MakeTestBenchOption/SyncToolFile"));
			}

			//-----
			// Function: Default_sim::Set_MakeTbOption_SyncToolFile()
			// Date: 20.11.2026
			// Writes Simulation/MakeTestBenchOption/SyncToolFile and flushes the user ini.
			//-----
			void Default_sim::Set_MakeTbOption_SyncToolFile(bool enabled)
			{
				Local::WriteMakeTbOption(QStringLiteral("Simulation/MakeTestBenchOption/SyncToolFile"), enabled);
			}

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
