#pragma once

#include <AL_Comm/Props/Project/Default.h>

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			class AL_COMM_EXPORT Default_doc : public Base
			{
			private:
				QString _Root;
				QString _log;
				QString _log_soc_roa_make_tb_log;

			public:
				Default_doc(QSharedPointer<Default const> defaultObj);

				const QString& Dir() const override final;
				const QString& log() const;
				const QString& log_soc_roa_make_tb_log() const;
			};

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
