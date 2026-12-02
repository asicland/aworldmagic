#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Behavior/Base.hpp>
#include <AL_Comm/Behavior/ClsBehavior_Linux.hpp>

namespace AL_Comm
{
	namespace Behavior
	{
		bool ClsBehavior_Linux::RunProcessAwsh(QObject* parent, QString workingDir,
			QString exeName, QStringList arguments,
			/*OUT*/QString* result
		)
		{
			bool bRet;
			QProcess* process = new QProcess(parent);

			if (!workingDir.isEmpty()) {
				process->setWorkingDirectory(workingDir);
			}

			// Set environment variable AWM_DEBUG=1
			QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
#ifdef _DEBUG
			env.insert(AwmConst::Inst()->getAwmDebugName(), "1");
#else
			env.insert(AwmConst::Inst()->getAwmDebugName(), "0");
#endif
			process->setProcessEnvironment(env);

			process->start(exeName, arguments);
			if (process->waitForFinished(-1)) {
				bRet = true;
			}
			else {
				bRet = false;
			}
			QByteArray ba = process->readAllStandardError();
			if (ba.length() > 0) {
				bRet = false;
				if (result != NULL) *result = ba;
			}
			delete process;

			return bRet;
		}

		bool ClsBehavior_Linux::RunProcessAwsh(QObject* parent,
			QString exeName, QStringList arguments,
			/*OUT*/QString* result
		)
		{
			return this->RunProcessAwsh(parent, "",
				exeName, arguments,
				/*OUT*/result);
		}



	}; // end of 'namespace Behavior'

}; //end of 'namespace Common'

