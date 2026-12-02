#pragma once

#include <AL_Comm/Props/Project/Default.h>

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			class AL_COMM_EXPORT Default_design : public Base
			{
			private:
				QString _Root;

			public:
				Default_design(QSharedPointer<Default const> defaultObj);

				const QString& Dir() const override final;
			};

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
