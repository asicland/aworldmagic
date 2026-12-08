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
				Base::Base(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent)
					: Provider::Base(modelSet, parent)

				{

				}
				
				//-----
				// Function: Base::Sync_ImplFiles()
				// Changed: 23.11.2026 — Return the number of implementation files queued for upload.
				//-----
				int Base::Sync_ImplFiles()
				{
					AL_UI::DrawingBoard* designTab = this->GetModelSet()->DesignTab();
					QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel = this->GetModelSet()->RemoteFileSyncModel();


					//Sync ImplFiles
					QSharedPointer<Model::ProjectV1::ImplFiles> implFiles = this->GetModelSet()->ImplFilesModel();
					QString implPath = AwmProperties::Inst()->Project_Default_impl()->Dir();
					for (int i = 0; i < designTab->count(); i++)
					{
						AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(designTab->widget(i));
						if (document != nullptr)
						{
							QString vFilePathName = document->getDocumentName();

							QString filePath = QFileInfo(vFilePathName).canonicalFilePath();
							QString basePath = QFileInfo(implPath).canonicalFilePath();

							Q_ASSERT(!filePath.isEmpty());
							Q_ASSERT(!basePath.isEmpty());
							// if canonical fail(not exist/failt to access), fallback
							//if (filePath.isEmpty()) filePath = QDir::cleanPath(QFileInfo(vFilePathName).absoluteFilePath());
							//if (basePath.isEmpty()) basePath = QDir::cleanPath(QFileInfo(implPath).absoluteFilePath());
							bool bIsImpl =
								(filePath == basePath) ||
								filePath.startsWith(basePath + QDir::separator());
							if (bIsImpl)
							{
								bool bIsMakefile = QFileInfo(vFilePathName).fileName().compare(QStringLiteral("Makefile"), Qt::CaseInsensitive) == 0;

								QString ext = QFileInfo(vFilePathName).suffix();
								if (ext == QStringLiteral("sdc")
									|| ext == QStringLiteral("sgdc")
									|| ext == QStringLiteral("tcl")
									|| bIsMakefile
									)
								{
									if (document->isModified())
									{
										document->save();
										implFiles->SavedThisFile(vFilePathName);
									}
								}
							}
						}
					}
					return implFiles->Sync();
				}

			}// end of 'namespace Synthesis'
		}// end of 'namespace Provider'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'

