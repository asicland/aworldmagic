#pragma once

#include <AL_Comm/Props/Project/Default.h>

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			class AL_COMM_EXPORT Default_impl : public Base
			{
			private:
				QString _Root;

			public:
				Default_impl(QSharedPointer<Default const> defaultObj);

				const QString& Dir() const override final;
			};

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
