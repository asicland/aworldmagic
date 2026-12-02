#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/Props/Project/Default_doc.h>
#include "Define.h"

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			Default_doc::Default_doc(QSharedPointer<Default const> defaultObj)
			{
				_Root = defaultObj->Dir() + QStringLiteral(DIR_seperator DIR_Project_doc);
				_log = _Root + QStringLiteral(DIR_seperator DIR_Project_doc_log);
				_log_soc_roa_make_tb_log =
					_log + QStringLiteral(DIR_seperator DIR_Project_doc_log__soc_roa_make_tb_log);
			}

			const QString& Default_doc::Dir() const
			{
				return _Root;
			}

			const QString& Default_doc::log() const
			{
				return _log;
			}

			const QString& Default_doc::log_soc_roa_make_tb_log() const
			{
				return _log_soc_roa_make_tb_log;
			}

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
