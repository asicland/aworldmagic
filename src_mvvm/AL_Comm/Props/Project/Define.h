#pragma once


#define INIPropName_Project_DefaultLocation  "Project/DefaultLocation"
#define INIPropName_Project_Locations  "Project/Locations"
#define INIPropName_Project_ActiveLocations  "Project/ActiveLocations"

// Project-root provenance file written on New Project create. Added: 11.09.2026
#define AWM_PROJECT_META_FILE_NAME "awm.project.json"
#define AWM_PROJECT_CONF_FILE_NAME "awm.conf"

#define DIR_seperator "/"
#define DIR_Project_designs "designs"
#define DIR_Project_library "library"
#define DIR_Project_simulation "simulation"
#define DIR_Project_simulation_testcase "testcase"
#define DIR_Project_simulation_testbench "testbench"
#define DIR_Project_simulation_testbench__system_rtl_f  "system_rtl.f"
#define DIR_Project_simulation_testbench__soc_rtl_f  "soc_rtl.f"
#define DIR_Project_simulation_testbench__ref_rtl_f  "ref_rtl.f"
#define DIR_Project_simulation_output "output"
#define DIR_Project_simulation_output_irun_regress_smoke "irun_regress_smoke"
#define DIR_Project_simulation_output_irun_regress_smoke_tcname__build_log  "build.log"
#define DIR_Project_simulation_output_testcasebuild_log "awm_tc.log"
#define DIR_Project_simulation_output_testcasebuild_remote_log "awm_tc_remote.log"
#define DIR_Project_simulation_output_testcaseregression_log "awm_run.log"
#define DIR_Project_simulation_output_testcaseregression_remote_log "awm_run_remote.log"
#define DIR_Project_simulation_output_maketb_log "maketb_%1.log"
#define DIR_Project_simulation_output_maketb_remote_log "maketb_%1_remote.log"

#define DIR_Project_synthesis "synthesis"
//! Demo Generate SDC output under synthesis/sdc (not Run Synthesis input). Added: 13.09.2026
#define DIR_Project_synthesis_sdc "sdc"
//! Demo Generate Verilog List under synthesis/f_list (not Run Synthesis input). Added: 13.09.2026
#define DIR_Project_synthesis_f_list "f_list"

#define DIR_Project_synthesis_analyze "analyze"
#define DIR_Project_synthesis_analyze__system_rtl_f  "system_rtl.f"
#define DIR_Project_synthesis_analyze__system_rtl_soc_f  "system_rtl_soc.f"
#define DIR_Project_synthesis_analyze__syn_list_f  "syn_list.f"

#define DIR_Project_synthesis_elaborate "elaborate"
#define DIR_Project_synthesis_compile "compile"
#define DIR_Project_synthesis_output "output"

#define DIR_Project_synthesis_output_dcshell "dcshell"
#define DIR_Project_synthesis_output_dcshell__analyze_log "analyze.log"
#define DIR_Project_synthesis_output_dcshell__elaborate_log "elaborate.log"
#define DIR_Project_synthesis_output_dcshell__compile_log "compile.log"
#define DIR_Project_synthesis_output_dcshell__compile_remote_log "compile_remote.log"

#define DIR_Project_doc "doc"
#define DIR_Project_doc_log "log"
#define DIR_Project_doc_log__soc_roa_make_tb_log "soc_roa_make_tb.log"


#define ConfigFile_maketestbench  "/sh/remote/simulation/maketestbench.config"
#define ConfigFile_testcaseregression  "/sh/remote/simulation/testcaseregression.config"
#define ConfigFile_testcasebuild  "/sh/remote/simulation/testcasebuild.config"
//! Relative suffix of Ver1 {vendor}_awm/config/awm.sim_cfg.json. Added: 13.11.2026
#define ConfigFile_awm_sim_cfg "/config/awm.sim_cfg.json"

#define ConfigFile_synthesis_synopsys  "/sh/remote/synthesis/synopsys.config"
#define ConfigFile_synthesis_analyze_config "/sh/remote/synthesis/analyze.config"
#define ConfigFile_synthesis_analyze_tcl "/sh/remote/synthesis/analyze.tcl"
#define ConfigFile_synthesis_elaborate_config "/sh/remote/synthesis/elaborate.config"
#define ConfigFile_synthesis_elaborate_tcl "/sh/remote/synthesis/elaborate.tcl"
#define ConfigFile_synthesis_compile_config "/sh/remote/synthesis/compile.config"
#define ConfigFile_synthesis_compile_tcl "/sh/remote/synthesis/compile.tcl"

#define PROJECT_V1_SUBDIR_AWM "awm"
#define PROJECT_V1_SUBDIR_DESIGN "design"
#define PROJECT_V1_SUBDIR_SIM "sim"
#define PROJECT_V1_SUBDIR_IMPL "impl"

#define PROJECT_V1_SUBDIR_TOOL "tool"
//! Ver1 flow folder under the project root. Added: 14.12.2026
#define PROJECT_V1_SUBDIR_FLOW "flow"
// V1 top-level testcase folder suffix ({socName}_testcase). Added: 25.08.2026
#define PROJECT_V1_SUBDIR_TESTCASE "testcase"

#define PROJECT_V1_VENDOR_AWM(vendor) QStringLiteral("%1_" PROJECT_V1_SUBDIR_AWM).arg(vendor)

#if (AWM_SERVER == AWM_SERVER_SOC_AWM)
#define REMOTE_PROJECT_ROOT_PATH "/home/awmroot/bin/AWorldMagic/Project"
#elif (AWM_SERVER == AWM_SERVER_SW02)
#define REMOTE_PROJECT_ROOT_PATH "/home/hthwang/bin/AWorldMagic/Project"
#else
#error "ERROR: Select AWM_SERVER"
#endif
