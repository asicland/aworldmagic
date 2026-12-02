#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Behavior/Base.hpp>
#include <AL_Comm/Behavior/ClsBehavior_Win.hpp>
#include <AL_Comm/Behavior/ClsBehavior_Linux.hpp>

namespace AL_Comm
{
	namespace Behavior
	{
		std::shared_ptr<Base> Base::CreateObject()
		{
			std::shared_ptr<Base> obj;

#if (AWM_OS==AWM_OS_WIN)
			obj = std::make_shared<ClsBehavior_Win>();
#elif (AWM_OS==AWM_OS_LINUX)
			obj = std::make_shared<ClsBehavior_Linux>();
#else
#error "ERROR, Select OS"
#endif
			return obj;
		}
		
		int Base::RunProcessAwsh(QObject* parent,
			QString exeName,
			QStringList arguments,
			ProcessCbFuncType0 procCbFunc)
		{
			Q_ASSERT(procCbFunc != NULL);

			int exitCode = AwmConst::Inst()->getExitCode_Unknown();
			QCoreApplication::processEvents();
			QProcess* process = new QProcess(parent);

			// Set environment variable AWM_DEBUG=1
			QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
#ifdef _DEBUG
			env.insert(AwmConst::Inst()->getAwmDebugName(), "1");
#else
			env.insert(AwmConst::Inst()->getAwmDebugName(), "0");
#endif
			process->setProcessEnvironment(env);
			process->setProcessChannelMode(QProcess::MergedChannels);
			process->start(exeName, arguments);

			QObject::connect(process, &QProcess::readyReadStandardOutput, [=]() {
				procCbFunc(parent, process);
				});

			if (process->waitForFinished(-1)) {
				exitCode = process->exitCode();
			}

			delete process;

			return exitCode;
		}
				
		bool Base::runPy_GlobalLibraryCopyToProject(QObject* parent, 
			QString vendor, QString library, QString name, QString version, 
			ProcessCbFuncType0 procCbFunc)
		{
			QStringList arguments;

			bool bRet;
			int exitCode;

			Q_ASSERT(procCbFunc != NULL);

			//py name
			arguments.append(AwmProperties::Inst()->getPyName__AMagic_core_global__script__global_library__copy_to_project());

			//vendor
			arguments.append(AwmConst::Inst()->getArgName_vlnv_vendor());
			arguments.append(vendor);

			//library
			arguments.append(AwmConst::Inst()->getArgName_vlnv_library());
			arguments.append(library);

			//name
			arguments.append(AwmConst::Inst()->getArgName_vlnv_name());
			arguments.append(name);

			//version
			arguments.append(AwmConst::Inst()->getArgName_vlnv_version());
			arguments.append(version);

			//project path
			arguments.append(AwmConst::Inst()->getArgName_prjpath());
			arguments.append(AwmProperties::Inst()->Project_Default()->Dir());

			exitCode = this->RunProcessAwsh(parent,
				/*exe*/AwmProperties::Inst()->getPy3Exe(),
				/*argu*/arguments,
				/*OUT*/procCbFunc
			);
			bRet = (exitCode == AwmConst::Inst()->getExitCode_Success()) ? true : false;

			return bRet;
		}

		bool Base::runPy_ProjectDesignCreate(QObject* parent, QString vendor, QString library, QString name, QString version, ProcessCbFuncType0 procCbFunc)
		{
			QStringList arguments;

			bool bRet;
			int exitCode;

			Q_ASSERT(procCbFunc != NULL);

			//py name
			arguments.append(AwmProperties::Inst()->getPyName__Project__script__design__gen_xmls());

			//vendor
			arguments.append(AwmConst::Inst()->getArgName_vlnv_vendor());
			arguments.append(vendor);

			//library
			arguments.append(AwmConst::Inst()->getArgName_vlnv_library());
			arguments.append(library);

			//name
			arguments.append(AwmConst::Inst()->getArgName_vlnv_name());
			arguments.append(name);

			//version
			arguments.append(AwmConst::Inst()->getArgName_vlnv_version());
			arguments.append(version);

			//project path
			arguments.append(AwmConst::Inst()->getArgName_prjpath());
			arguments.append(AwmProperties::Inst()->Project_Default()->Dir());

			exitCode = this->RunProcessAwsh(parent,
				/*exe*/AwmProperties::Inst()->getPy3Exe(),
				/*argu*/arguments,
				/*OUT*/procCbFunc
			);
			bRet = (exitCode == AwmConst::Inst()->getExitCode_Success()) ? true : false;
			
			return bRet;
		}

		bool Base::runPy_ProjectAddTop(QObject* parent,
			QString designVendor, QString designLibrary, QString designName, QString designVersion,
			QString ioVendor, QString ioLibrary, QString ioName, QString ioVersion,
			QString io_mode, // 'master' 'slave' 'system'
			QString io_display_name,
			ProcessCbFuncType0 procCbFunc)
		{
			QStringList arguments;

			bool bRet;
			int exitCode;

			Q_ASSERT(procCbFunc != NULL);

			//py name
			arguments.append(AwmProperties::Inst()->getPyName__Project__script__addtop__addtop());

			//design vendor
			arguments.append(AwmConst::Inst()->getArgName_vlnv_design_vendor());
			arguments.append(designVendor);

			//design library
			arguments.append(AwmConst::Inst()->getArgName_vlnv_design_library());
			arguments.append(designLibrary);

			//design name
			arguments.append(AwmConst::Inst()->getArgName_vlnv_design_name());
			arguments.append(designName);

			//design version
			arguments.append(AwmConst::Inst()->getArgName_vlnv_design_version());
			arguments.append(designVersion);

			
			//io vendor
			arguments.append(AwmConst::Inst()->getArgName_vlnv_vendor());
			arguments.append(ioVendor);

			//io library
			arguments.append(AwmConst::Inst()->getArgName_vlnv_library());
			arguments.append(ioLibrary);

			//io name
			arguments.append(AwmConst::Inst()->getArgName_vlnv_name());
			arguments.append(ioName);

			//io version
			arguments.append(AwmConst::Inst()->getArgName_vlnv_version());
			arguments.append(ioVersion);

			//io mode
			arguments.append(AwmConst::Inst()->getArgName_io_mode());
			arguments.append(io_mode);

			//io display name
			arguments.append(AwmConst::Inst()->getArgName_io_display_name());
			arguments.append(io_display_name);

			//project path
			arguments.append(AwmConst::Inst()->getArgName_prjpath());
			arguments.append(AwmProperties::Inst()->Project_Default()->Dir());

			exitCode = this->RunProcessAwsh(parent,
				/*exe*/AwmProperties::Inst()->getPy3Exe(),
				/*argu*/arguments,
				/*OUT*/procCbFunc
			);
			bRet = (exitCode == AwmConst::Inst()->getExitCode_Success()) ? true : false;

			return bRet;
		}

		bool Base::runPy_ProjectPutLibrary(QObject* parent,
			QString designVendor, QString designLibrary, QString designName, QString designVersion,
			QString ipVendor, QString ipLibrary, QString ipName, QString ipVersion,
			ProcessCbFuncType0 procCbFunc)
		{
			QStringList arguments;

			bool bRet;
			int exitCode;

			Q_ASSERT(procCbFunc != NULL);

			//py name
			arguments.append(AwmProperties::Inst()->getPyName__Project__script__putlibrary_putlibrary());

			//design vendor
			arguments.append(AwmConst::Inst()->getArgName_vlnv_design_vendor());
			arguments.append(designVendor);

			//design library
			arguments.append(AwmConst::Inst()->getArgName_vlnv_design_library());
			arguments.append(designLibrary);

			//design name
			arguments.append(AwmConst::Inst()->getArgName_vlnv_design_name());
			arguments.append(designName);

			//design version
			arguments.append(AwmConst::Inst()->getArgName_vlnv_design_version());
			arguments.append(designVersion);


			//io vendor
			arguments.append(AwmConst::Inst()->getArgName_vlnv_vendor());
			arguments.append(ipVendor);

			//io library
			arguments.append(AwmConst::Inst()->getArgName_vlnv_library());
			arguments.append(ipLibrary);

			//io name
			arguments.append(AwmConst::Inst()->getArgName_vlnv_name());
			arguments.append(ipName);

			//io version
			arguments.append(AwmConst::Inst()->getArgName_vlnv_version());
			arguments.append(ipVersion);
			
			//project path
			arguments.append(AwmConst::Inst()->getArgName_prjpath());
			arguments.append(AwmProperties::Inst()->Project_Default()->Dir());

			exitCode = this->RunProcessAwsh(parent,
				/*exe*/AwmProperties::Inst()->getPy3Exe(),
				/*argu*/arguments,
				/*OUT*/procCbFunc
			);
			bRet = (exitCode == AwmConst::Inst()->getExitCode_Success()) ? true : false;

			return bRet;
		}

		bool Base::runPy_ProjectSimulation(QObject* parent,
			QString designVendor, QString designLibrary, QString designName, QString designVersion,
			ProcessCbFuncType0 procCbFunc)
		{
			QStringList arguments;

			bool bRet;
			int exitCode;

			Q_ASSERT(procCbFunc != NULL);

			//py name
			arguments.append(AwmProperties::Inst()->getPyName__Project__script__simulation_run());

			//design vendor
			arguments.append(AwmConst::Inst()->getArgName_vlnv_vendor());
			arguments.append(designVendor);

			//design library
			arguments.append(AwmConst::Inst()->getArgName_vlnv_library());
			arguments.append(designLibrary);

			//design name
			arguments.append(AwmConst::Inst()->getArgName_vlnv_name());
			arguments.append(designName);

			//design version
			arguments.append(AwmConst::Inst()->getArgName_vlnv_version());
			arguments.append(designVersion);
			
			//project path
			arguments.append(AwmConst::Inst()->getArgName_prjpath());
			arguments.append(AwmProperties::Inst()->Project_Default()->Dir());

			exitCode = this->RunProcessAwsh(parent,
				/*exe*/AwmProperties::Inst()->getPy3Exe(),
				/*argu*/arguments,
				/*OUT*/procCbFunc
			);
			bRet = (exitCode == AwmConst::Inst()->getExitCode_Success()) ? true : false;

			return bRet;
		}

	}; // end of 'namespace Behavior'

}; // end of 'namespace Common'

