#pragma once

#include <AL_Comm/VLNV.h>
#include <AL_Comm/Props/Project/Default.h>

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			class AL_COMM_EXPORT Default_awm : public Base
			{
			private:
				bool _IsRemoteRole = false;
				QString _Root;
				QString _simulation;
				QString _simulation_Makefile;
				QString _simulation_testcase;
				QString _simulation_testbench;
				QString _simulation_testbench__system_rtl_f;
				QString _simulation_testbench__soc_rtl_f;
				QString _simulation_testbench__ref_rtl_f;
				QString _simulation_output;
				QString _simulation_output_irun_regress_smoke;
				QString _sh_remote_simulation__maketestbench_config;
				QString _sh_remote_simulation__testcaseregression_config;
				QString _sh_remote_simulation__testcasebuild_config;
				//! Absolute path of config/awm.sim_cfg.json under the awm root. Added: 13.11.2026
				QString _config_awm_sim_cfg;
				QString _synthesis;
				//! Demo-only generated SDC folder (not used by Run Synthesis). Added: 13.09.2026
				QString _synthesis_sdc;
				//! Demo-only Verilog list folder (not used by Run Synthesis). Added: 13.09.2026
				QString _synthesis_f_list;
				QString _synthesis_analyze;
				QString _synthesis_elaborate;
				QString _synthesis_compile;
				QString _synthesis_output;
				QString _synthesis_output_dcshell;
				QString _synthesis_output_dcshell__analyze_log;
				QString _synthesis_output_dcshell__elaborate_log;
				QString _synthesis_analyze__system_rtl_f;
				QString _synthesis_analyze__system_rtl_soc_f;
				QString _synthesis_analyze__syn_list_f;
				QString _sh_remote_synthesis__synopsys_config;
				QString _sh_remote_synthesis__analyze_config;
				QString _sh_remote_synthesis__analyze_tcl;
				QString _sh_remote_synthesis__elaborate_config;
				QString _sh_remote_synthesis__elaborate_tcl;
				QString _sh_remote_synthesis__compile_config;
				QString _sh_remote_synthesis__compile_tcl;
				QString _designs;
				QString _library;
				QString _filesync;

			public:
				Default_awm(QSharedPointer<Default const> defaultObj, bool isRemoteRole);

				const QString& Dir() const override final;
				const QString& designs() const;
				QString designs_vlnv(const VLNV& vlnv) const;
				const QString& library() const;
				QString library_vlnv(const VLNV& vlnv) const;

				const QString& simulation() const;
				const QString& simulation_testcase() const;
				QString simulation_testcase(const QString& tcName) const;
				const QString& simulation_testbench() const;
				const QString& simulation_testbench__system_rtl_f() const;
				const QString& simulation_testbench__soc_rtl_f() const;
				const QString& simulation_testbench__ref_rtl_f() const;
				const QString& simulation_Makefile() const;
				const QString& simulation_output() const;
				const QString& simulation_output_irun_regress_smoke() const;
				QString simulation_output_irun_regress_smoke(const QString& tcName) const;
				QString simulation_output_irun_regress_smoke_tcname__log(const QString& tcName) const;
				QString simulation_output_testcasebuild_log(const QString& tbName, const QString& tcName) const;
				QString simulation_output_testcaseregression_log(const QString& tbName, const QString& tcName) const;
				QString simulation_output_maketb_log(const QString& tbName) const;
				const QString& sh_remote_simulation__maketestbench_config() const;
				const QString& sh_remote_simulation__testcaseregression_config() const;
				const QString& sh_remote_simulation__testcasebuild_config() const;
				/*!
				 * Absolute path of config/awm.sim_cfg.json under the project awm root.
				 * Added: 13.11.2026
				 *
				 * Ver1 root is {projectDir}/{vendor}_awm. RemoteProject_Default_awm uses
				 * the same constructor, so the remote root gets the same relative path.
				 * The file is not required to exist.
				 *
				 * @return Absolute path of awm.sim_cfg.json.
				 */
				const QString& config_awm_sim_cfg() const;

				const QString& synthesis() const;
				/*!
				 * Demo-only SDC output under synthesis/sdc (not DC/make_syn input).
				 * Added: 13.09.2026
				 */
				const QString& synthesis_sdc() const;
				/*!
				 * Demo-only Verilog list folder under synthesis/f_list (not make_syn input).
				 * Added: 13.09.2026
				 */
				const QString& synthesis_f_list() const;
				/*!
				 * Demo flist file path: synthesis/f_list/system_rtl.f.
				 * Added: 13.09.2026
				 */
				QString synthesis_f_list__system_rtl_f() const;
				const QString& synthesis_analyze() const;
				const QString& synthesis_elaborate() const;
				const QString& synthesis_compile() const;
				const QString& synthesis_output() const;
				const QString& synthesis_output_dcshell() const;
				const QString& synthesis_output_dcshell__analyze_log() const;
				const QString& synthesis_output_dcshell__elaborate_log() const;
				QString synthesis_output_dcshell__compile_log() const;
				const QString& synthesis_analyze__system_rtl_f() const;
				const QString& synthesis_analyze__system_rtl_soc_f() const;
				const QString& synthesis_analyze__syn_list_f() const;
				const QString& sh_remote_synthesis__synopsys_config() const;
				const QString& sh_remote_synthesis__analyze_config() const;
				const QString& sh_remote_synthesis__analyze_tcl() const;
				const QString& sh_remote_synthesis__elaborate_config() const;
				const QString& sh_remote_synthesis__elaborate_tcl() const;
				const QString& sh_remote_synthesis__compile_config() const;
				const QString& sh_remote_synthesis__compile_tcl() const;

				const QString& filesync() const;
			};

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
