#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/Props/Project/Default_design.h>
#include "Define.h"

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			Default_design::Default_design(QSharedPointer<Default const> defaultObj)
			{
				if (defaultObj->eProjectVersionType() == EProjectVersionType::Ver_1) {
					_Root = QStringLiteral("%1/%2_" PROJECT_V1_SUBDIR_DESIGN)
						.arg(defaultObj->Dir(), defaultObj->Vendor());
				}
				else {
					_Root = defaultObj->Dir();
				}
			}

			const QString& Default_design::Dir() const
			{
				return _Root;
			}

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
