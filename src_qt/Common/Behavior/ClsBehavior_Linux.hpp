#pragma once

#pragma once

namespace Common
{
	namespace Behavior
	{
		class ClsBehavior_Linux : public Base
		{
		public:
			virtual bool RunProcessAwsh(QObject* parent, QString workingDir,
				QString exeName, QStringList arguments,
				/*OUT*/QString* result = NULL);
			virtual bool RunProcessAwsh(QObject* parent,
				QString exeName, QStringList arguments,
				/*OUT*/QString* result = NULL);

		}; // end of class Base

	};
};
