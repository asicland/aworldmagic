#pragma once

#include <AL_Comm/Props/Project/Default.h>

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			/*!
			 * Project flow root. Ver_1 is {project}/flow.
			 * Added: 14.12.2026
			 */
			class AL_COMM_EXPORT Default_flow : public Base
			{
			private:
				//! Absolute flow directory. Added: 14.12.2026
				QString _Root;

			public:
				/*!
				 * Build the flow root from the project root.
				 * Added: 14.12.2026
				 *
				 * Ver_1 uses {Dir()}/flow without a vendor prefix.
				 * Other versions use the project directory.
				 *
				 * @param [in] defaultObj Project root that owns this flow directory.
				 */
				Default_flow(QSharedPointer<Default const> defaultObj);

				/*!
				 * Flow directory.
				 * Added: 14.12.2026
				 *
				 * @return Absolute flow path.
				 */
				const QString& Dir() const override final;
			};

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
