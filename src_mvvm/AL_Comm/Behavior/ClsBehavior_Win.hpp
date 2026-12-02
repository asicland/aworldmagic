#pragma once

#include <AL_Comm/Behavior/Base.hpp>

namespace AL_Comm
{
	namespace Behavior
	{
		class ClsBehavior_Win : public Base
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
