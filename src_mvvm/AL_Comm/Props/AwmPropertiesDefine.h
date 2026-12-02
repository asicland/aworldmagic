#pragma once

#define SOC_BUILD3_ADDR "10.10.10.224"
#define SOC_BUILD3_PORT 29829

#define ETX_AWM_ADDR "192.168.0.81"
#ifdef _DEBUG
#define ETX_AWM_PORT 39830
#else
#define ETX_AWM_PORT 29830
#endif

#define INIPropName_Project_DefaultLocation  "Project/DefaultLocation"
#define INIPropName_Project_Locations  "Project/Locations"
#define INIPropName_Project_ActiveLocations  "Project/ActiveLocations"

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

#define DIR_Project_synthesis "synthesis"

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


#define ConfigFile_maketestbench  "/sh/remote/simulation/maketestbench.config"
#define ConfigFile_testcaseregression  "/sh/remote/simulation/testcaseregression.config"
#define ConfigFile_testcasebuild  "/sh/remote/simulation/testcasebuild.config"

#define ConfigFile_synthesis_synopsys  "/sh/remote/synthesis/synopsys.config"
#define ConfigFile_synthesis_analyze_config "/sh/remote/synthesis/analyze.config"
#define ConfigFile_synthesis_analyze_tcl "/sh/remote/synthesis/analyze.tcl"
#define ConfigFile_synthesis_elaborate_config "/sh/remote/synthesis/elaborate.config"
#define ConfigFile_synthesis_elaborate_tcl "/sh/remote/synthesis/elaborate.tcl"
#define ConfigFile_synthesis_compile_config "/sh/remote/synthesis/compile.config"
#define ConfigFile_synthesis_compile_tcl "/sh/remote/synthesis/compile.tcl"

#define PROJECT_V1_SUBDIR_AWM "awm"
#define PROJECT_V1_SUBDIR_DESIGN "design"
#define PROJECT_V1_SUBDIR_IMPL "impl"
#define PROJECT_V1_SUBDIR_SIM "sim"
#define PROJECT_V1_SUBDIR_SIM_sim "sim"
#define PROJECT_V1_SUBDIR_SIM_sim__testcase_xml "test_case.xml"
#define PROJECT_V1_SUBDIR_TOOL "tool"

#define PROJECT_V1_VENDOR_AWM(vendor) QStringLiteral("%1_" PROJECT_V1_SUBDIR_AWM).arg(vendor)