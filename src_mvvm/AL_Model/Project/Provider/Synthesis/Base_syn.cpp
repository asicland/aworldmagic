#include <AL_Model/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/Factory.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Model/Project/ModelSet.h>
#include <AL_Model/Project/Provider/Synthesis/Base_syn.h>
#include <UI/Editor/TextEditor/TextEditorSyntaxHighlighter.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Synthesis
			{
				// Changed: 14.12.2026 — Sync_ImplFiles and Sync_FlowFiles moved to Provider::Base.
				Base::Base(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent)
					: Provider::Base(modelSet, parent)

				{

				}

			}// end of 'namespace Synthesis'
		}// end of 'namespace Provider'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'

