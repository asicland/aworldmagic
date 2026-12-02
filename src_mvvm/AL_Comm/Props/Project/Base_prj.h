#pragma once

#include <AL_Comm/BuildOptionsH.h>

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			class Base
			{
			protected:
				Base();

			public:
				virtual ~Base() = default;

				virtual const QString& Dir() const = 0;
			};

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'