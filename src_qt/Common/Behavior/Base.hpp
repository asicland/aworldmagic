#pragma once

namespace Common
{
	namespace Behavior
	{
		class Base
		{
		public:
			static std::shared_ptr<Base> CreateObject();

		public:
			virtual bool RunProcessAwsh(QObject* parent, QString workingDir,
				QString exeName, 
				QStringList arguments, 
				/*OUT*/QString* result = NULL) = 0;
			virtual bool RunProcessAwsh(QObject* parent, 
				QString exeName, 
				QStringList arguments,
				/*OUT*/QString* result = NULL) = 0;

			// return value : process exit code
			virtual int RunProcessAwsh(QObject* parent,
				QString exeName,
				QStringList arguments,
				ProcessCbFuncType0 procCbFunc);

			
			virtual bool runPy_GlobalLibraryIOCreate(QObject* parent, QString vendor, QString library, QString name, QString version, ProcessCbFuncType0 procCbFunc);
			virtual bool runPy_GlobalLibraryIPCreate(QObject* parent, QString vendor, QString library, QString name, QString version, ProcessCbFuncType0 procCbFunc);
			virtual bool runPy_GlobalLibraryCopyToProject(QObject* parent, QString vendor, QString library, QString name, QString version, ProcessCbFuncType0 procCbFunc);

			virtual bool runPy_ProjectCreate(QObject* parent, QString projectLocation, QString vendorName, QString version, ProcessCbFuncType0 procCbFunc);
			virtual bool runPy_ProjectDesignCreate(QObject* parent, QString vendor, QString library, QString name, QString version, ProcessCbFuncType0 procCbFunc);
			virtual bool runPy_ProjectAddTop(QObject* parent, 
				QString designVendor, QString designLibrary, QString designName, QString designVersion,
				QString ioVendor, QString ioLibrary, QString ioName, QString ioVersion,
				QString io_mode, // 'master' 'slave' 'system'
				QString io_display_name, 
				ProcessCbFuncType0 procCbFunc);
			virtual bool runPy_ProjectPutLibrary(QObject* parent,
				QString designVendor, QString designLibrary, QString designName, QString designVersion,
				QString ipVendor, QString ipLibrary, QString ipName, QString ipVersion,
				ProcessCbFuncType0 procCbFunc);


			virtual bool runPy_ProjectSimulation(QObject* parent,
				QString designVendor, QString designLibrary, QString designName, QString designVersion,
				ProcessCbFuncType0 procCbFunc);
			

	 	}; // end of class Base

	};
};  