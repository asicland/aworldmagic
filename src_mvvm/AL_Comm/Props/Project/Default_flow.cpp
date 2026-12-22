#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/Props/Project/Default_flow.h>
#include "Define.h"

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			//-----
			// Function: Default_flow::Default_flow()
			// Date: 14.12.2026
			// Ver_1 flow is {project}/flow. Other versions use the project directory.
			//-----
			Default_flow::Default_flow(QSharedPointer<Default const> defaultObj)
			{
				if (defaultObj->eProjectVersionType() == EProjectVersionType::Ver_1) {
					_Root = QStringLiteral("%1/" PROJECT_V1_SUBDIR_FLOW)
						.arg(defaultObj->Dir());
				}
				else {
					_Root = defaultObj->Dir();
				}
			}

			//-----
			// Function: Default_flow::Dir()
			// Date: 14.12.2026
			// Returns the stored flow directory.
			//-----
			const QString& Default_flow::Dir() const
			{
				return _Root;
			}

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
