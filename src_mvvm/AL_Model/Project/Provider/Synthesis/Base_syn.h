#pragma once

#include <AL_Model/Project/Provider/Base_provider.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Synthesis
			{
				class Base : public Provider::Base
				{
					Q_OBJECT

				public:
					explicit Base(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent);

				protected:
					// Changed: 23.11.2026 — Returns the number of implementation files queued for upload.
					int Sync_ImplFiles();
				};
			}
		}
	}
}
