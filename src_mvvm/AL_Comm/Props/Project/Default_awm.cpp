#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/Props/Project/Default_awm.h>
#include "Define.h"

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			Default_awm::Default_awm(QSharedPointer<Default const> defaultObj, bool isRemoteRole)
				: _IsRemoteRole(isRemoteRole)
			{
				if (defaultObj->eProjectVersionType() == EProjectVersionType::Ver_1) {
					_Root = QStringLiteral("%1/%2_" PROJECT_V1_SUBDIR_AWM)
						.arg(defaultObj->Dir(), defaultObj->Vendor());
				}
				else {
					_Root = defaultObj->Dir();
				}

				_designs = _Root + QStringLiteral(DIR_seperator DIR_Project_designs);
				_library = _Root + QStringLiteral(DIR_seperator DIR_Project_library);

				_simulation = _Root + QStringLiteral(DIR_seperator DIR_Project_simulation);
				_simulation_Makefile = _simulation + QStringLiteral(DIR_seperator "Makefile");
				_simulation_testcase = _simulation + QStringLiteral(DIR_seperator DIR_Project_simulation_testcase);
				_simulation_testbench = _simulation + QStringLiteral(DIR_seperator DIR_Project_simulation_testbench);
				_simulation_testbench__system_rtl_f = _simulation_testbench
					+ QStringLiteral(DIR_seperator DIR_Project_simulation_testbench__system_rtl_f);
				_simulation_testbench__soc_rtl_f = _simulation_testbench
					+ QStringLiteral(DIR_seperator DIR_Project_simulation_testbench__soc_rtl_f);
				_simulation_testbench__ref_rtl_f = _simulation_testbench
					+ QStringLiteral(DIR_seperator DIR_Project_simulation_testbench__ref_rtl_f);
				_simulation_output = _simulation + QStringLiteral(DIR_seperator DIR_Project_simulation_output);
				_simulation_output_irun_regress_smoke = _simulation_output
					+ QStringLiteral(DIR_seperator DIR_Project_simulation_output_irun_regress_smoke);

				_sh_remote_simulation__maketestbench_config = _Root + QStringLiteral(ConfigFile_maketestbench);
				_sh_remote_simulation__testcaseregression_config = _Root + QStringLiteral(ConfigFile_testcaseregression);
				_sh_remote_simulation__testcasebuild_config = _Root + QStringLiteral(ConfigFile_testcasebuild);
				// Changed: 13.11.2026 — Join awm root with /config/awm.sim_cfg.json.
				// Same constructor covers the remote root. Do not check that the file exists.
				_config_awm_sim_cfg = _Root + QStringLiteral(ConfigFile_awm_sim_cfg);

				_synthesis = _Root + QStringLiteral(DIR_seperator DIR_Project_synthesis);
				// Changed: 13.09.2026 — Demo Generate SDC output folder (isolated from REPO_IMPL/sdc).
				_synthesis_sdc = _synthesis + QStringLiteral(DIR_seperator DIR_Project_synthesis_sdc);
				// Changed: 13.09.2026 — Demo Generate Verilog List folder (isolated from analyze/system_rtl.f).
				_synthesis_f_list = _synthesis + QStringLiteral(DIR_seperator DIR_Project_synthesis_f_list);
				_synthesis_analyze = _synthesis + QStringLiteral(DIR_seperator DIR_Project_synthesis_analyze);
				_synthesis_elaborate = _synthesis + QStringLiteral(DIR_seperator DIR_Project_synthesis_elaborate);
				_synthesis_compile = _synthesis + QStringLiteral(DIR_seperator DIR_Project_synthesis_compile);
				_synthesis_output = _synthesis + QStringLiteral(DIR_seperator DIR_Project_synthesis_output);
				_synthesis_output_dcshell = _synthesis_output + QStringLiteral(DIR_seperator DIR_Project_synthesis_output_dcshell);
				_synthesis_output_dcshell__analyze_log = _synthesis_output_dcshell
					+ QStringLiteral(DIR_seperator DIR_Project_synthesis_output_dcshell__analyze_log);
				_synthesis_output_dcshell__elaborate_log = _synthesis_output_dcshell
					+ QStringLiteral(DIR_seperator DIR_Project_synthesis_output_dcshell__elaborate_log);
				_synthesis_analyze__system_rtl_f = _synthesis_analyze
					+ QStringLiteral(DIR_seperator DIR_Project_synthesis_analyze__system_rtl_f);
				_synthesis_analyze__system_rtl_soc_f = _synthesis_analyze
					+ QStringLiteral(DIR_seperator DIR_Project_synthesis_analyze__system_rtl_soc_f);
				_synthesis_analyze__syn_list_f = _synthesis_analyze
					+ QStringLiteral(DIR_seperator DIR_Project_synthesis_analyze__syn_list_f);

				_sh_remote_synthesis__synopsys_config = _Root + QStringLiteral(ConfigFile_synthesis_synopsys);
				_sh_remote_synthesis__analyze_config = _Root + QStringLiteral(ConfigFile_synthesis_analyze_config);
				_sh_remote_synthesis__analyze_tcl = _Root + QStringLiteral(ConfigFile_synthesis_analyze_tcl);
				_sh_remote_synthesis__elaborate_config = _Root + QStringLiteral(ConfigFile_synthesis_elaborate_config);
				_sh_remote_synthesis__elaborate_tcl = _Root + QStringLiteral(ConfigFile_synthesis_elaborate_tcl);
				_sh_remote_synthesis__compile_config = _Root + QStringLiteral(ConfigFile_synthesis_compile_config);
				_sh_remote_synthesis__compile_tcl = _Root + QStringLiteral(ConfigFile_synthesis_compile_tcl);

				#if (AWM_SERVER == AWM_SERVER_SOC_AWM)
				_filesync = _Root + QStringLiteral(DIR_seperator "filesync/soc_awm");
				#elif (AWM_SERVER == AWM_SERVER_SW02)
				_filesync = _Root + QStringLiteral(DIR_seperator "filesync/sw02");
				#else
				#error "ERROR: Select AWM_SERVER"				
				#endif
			}

			const QString& Default_awm::Dir() const
			{
				return _Root;
			}

			const QString& Default_awm::designs() const
			{
				return _designs;
			}

			QString Default_awm::designs_vlnv(const VLNV& vlnv) const
			{
				QString s = _designs + QStringLiteral(DIR_seperator);
				s += vlnv.getVendor() + QStringLiteral(DIR_seperator);
				s += vlnv.getLibrary() + QStringLiteral(DIR_seperator);
				s += vlnv.getName() + QStringLiteral(DIR_seperator);
				s += vlnv.getVersion();
				return s;
			}

			const QString& Default_awm::library() const
			{
				return _library;
			}

			QString Default_awm::library_vlnv(const VLNV& vlnv) const
			{
				QString s = _library + QStringLiteral(DIR_seperator);
				s += vlnv.getVendor() + QStringLiteral(DIR_seperator);
				s += vlnv.getLibrary() + QStringLiteral(DIR_seperator);
				s += vlnv.getName() + QStringLiteral(DIR_seperator);
				s += vlnv.getVersion();
				return s;
			}

			const QString& Default_awm::simulation() const
			{
				return _simulation;
			}

			const QString& Default_awm::simulation_testcase() const
			{
				return _simulation_testcase;
			}

			QString Default_awm::simulation_testcase(const QString& tcName) const
			{
				return _simulation_testcase + QStringLiteral(DIR_seperator) + tcName;
			}

			const QString& Default_awm::simulation_testbench() const
			{
				return _simulation_testbench;
			}

			const QString& Default_awm::simulation_testbench__system_rtl_f() const
			{
				return _simulation_testbench__system_rtl_f;
			}

			const QString& Default_awm::simulation_testbench__soc_rtl_f() const
			{
				return _simulation_testbench__soc_rtl_f;
			}

			const QString& Default_awm::simulation_testbench__ref_rtl_f() const
			{
				return _simulation_testbench__ref_rtl_f;
			}

			const QString& Default_awm::simulation_Makefile() const
			{
				return _simulation_Makefile;
			}

			const QString& Default_awm::simulation_output() const
			{
				return _simulation_output;
			}

			const QString& Default_awm::simulation_output_irun_regress_smoke() const
			{
				return _simulation_output_irun_regress_smoke;
			}

			QString Default_awm::simulation_output_irun_regress_smoke(const QString& tcName) const
			{
				return _simulation_output_irun_regress_smoke + QStringLiteral(DIR_seperator) + tcName;
			}

			QString Default_awm::simulation_output_irun_regress_smoke_tcname__log(const QString& tcName) const
			{
				return simulation_output_irun_regress_smoke(tcName)
					+ QStringLiteral(DIR_seperator DIR_Project_simulation_output_irun_regress_smoke_tcname__build_log);
			}

			QString Default_awm::simulation_output_testcasebuild_log(
				const QString& tbName, const QString& tcName) const
			{
				const char* logFileName = _IsRemoteRole
					? DIR_Project_simulation_output_testcasebuild_remote_log
					: DIR_Project_simulation_output_testcasebuild_log;
				return _simulation_output
					+ QStringLiteral(DIR_seperator) + tbName
					+ QStringLiteral(DIR_seperator) + tcName
					+ QStringLiteral(DIR_seperator) + QString::fromLatin1(logFileName);
			}

			QString Default_awm::simulation_output_testcaseregression_log(
				const QString& tbName, const QString& tcName) const
			{
				const char* logFileName = _IsRemoteRole
					? DIR_Project_simulation_output_testcaseregression_remote_log
					: DIR_Project_simulation_output_testcaseregression_log;
				return _simulation_output
					+ QStringLiteral(DIR_seperator) + tbName
					+ QStringLiteral(DIR_seperator) + tcName
					+ QStringLiteral(DIR_seperator) + QString::fromLatin1(logFileName);
			}

			QString Default_awm::simulation_output_maketb_log(const QString& tbName) const
			{
				const QString logFileName = _IsRemoteRole
					? QStringLiteral(DIR_Project_simulation_output_maketb_remote_log).arg(tbName)
					: QStringLiteral(DIR_Project_simulation_output_maketb_log).arg(tbName);
				return _simulation_output + QStringLiteral(DIR_seperator) + logFileName;
			}

			const QString& Default_awm::sh_remote_simulation__maketestbench_config() const
			{
				return _sh_remote_simulation__maketestbench_config;
			}

			const QString& Default_awm::sh_remote_simulation__testcaseregression_config() const
			{
				return _sh_remote_simulation__testcaseregression_config;
			}

			const QString& Default_awm::sh_remote_simulation__testcasebuild_config() const
			{
				return _sh_remote_simulation__testcasebuild_config;
			}

			//-----
			// Function: Default_awm::config_awm_sim_cfg()
			// Date: 13.11.2026
			// Returns the awm-root path of config/awm.sim_cfg.json (see header).
			//-----
			const QString& Default_awm::config_awm_sim_cfg() const
			{
				return _config_awm_sim_cfg;
			}

			const QString& Default_awm::synthesis() const
			{
				return _synthesis;
			}

			//-----
			// Function: Default_awm::synthesis_sdc()
			// Date: 13.09.2026
			// Demo-only path; Run Synthesis / DC use REPO_IMPL/sdc instead.
			//-----
			const QString& Default_awm::synthesis_sdc() const
			{
				return _synthesis_sdc;
			}

			//-----
			// Function: Default_awm::synthesis_f_list()
			// Date: 13.09.2026
			// Demo-only folder; Run Synthesis uses synthesis/analyze/system_rtl.f.
			//-----
			const QString& Default_awm::synthesis_f_list() const
			{
				return _synthesis_f_list;
			}

			//-----
			// Function: Default_awm::synthesis_f_list__system_rtl_f()
			// Date: 13.09.2026
			// Demo flist path (same basename as analyze system_rtl.f, different folder).
			//-----
			QString Default_awm::synthesis_f_list__system_rtl_f() const
			{
				return _synthesis_f_list
					+ QStringLiteral(DIR_seperator DIR_Project_synthesis_analyze__system_rtl_f);
			}

			const QString& Default_awm::synthesis_analyze() const
			{
				return _synthesis_analyze;
			}

			const QString& Default_awm::synthesis_elaborate() const
			{
				return _synthesis_elaborate;
			}

			const QString& Default_awm::synthesis_compile() const
			{
				return _synthesis_compile;
			}

			const QString& Default_awm::synthesis_output() const
			{
				return _synthesis_output;
			}

			const QString& Default_awm::synthesis_output_dcshell() const
			{
				return _synthesis_output_dcshell;
			}

			const QString& Default_awm::synthesis_output_dcshell__analyze_log() const
			{
				return _synthesis_output_dcshell__analyze_log;
			}

			const QString& Default_awm::synthesis_output_dcshell__elaborate_log() const
			{
				return _synthesis_output_dcshell__elaborate_log;
			}

			QString Default_awm::synthesis_output_dcshell__compile_log() const
			{
				const char* logFileName = _IsRemoteRole
					? DIR_Project_synthesis_output_dcshell__compile_remote_log
					: DIR_Project_synthesis_output_dcshell__compile_log;
				return _synthesis_output_dcshell
					+ QStringLiteral(DIR_seperator) + QString::fromLatin1(logFileName);
			}

			const QString& Default_awm::synthesis_analyze__system_rtl_f() const
			{
				return _synthesis_analyze__system_rtl_f;
			}

			const QString& Default_awm::synthesis_analyze__system_rtl_soc_f() const
			{
				return _synthesis_analyze__system_rtl_soc_f;
			}

			const QString& Default_awm::synthesis_analyze__syn_list_f() const
			{
				return _synthesis_analyze__syn_list_f;
			}

			const QString& Default_awm::sh_remote_synthesis__synopsys_config() const
			{
				return _sh_remote_synthesis__synopsys_config;
			}

			const QString& Default_awm::sh_remote_synthesis__analyze_config() const
			{
				return _sh_remote_synthesis__analyze_config;
			}

			const QString& Default_awm::sh_remote_synthesis__analyze_tcl() const
			{
				return _sh_remote_synthesis__analyze_tcl;
			}

			const QString& Default_awm::sh_remote_synthesis__elaborate_config() const
			{
				return _sh_remote_synthesis__elaborate_config;
			}

			const QString& Default_awm::sh_remote_synthesis__elaborate_tcl() const
			{
				return _sh_remote_synthesis__elaborate_tcl;
			}

			const QString& Default_awm::sh_remote_synthesis__compile_config() const
			{
				return _sh_remote_synthesis__compile_config;
			}

			const QString& Default_awm::sh_remote_synthesis__compile_tcl() const
			{
				return _sh_remote_synthesis__compile_tcl;
			}

			const QString& Default_awm::filesync() const
			{
				return _filesync;
			}

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
