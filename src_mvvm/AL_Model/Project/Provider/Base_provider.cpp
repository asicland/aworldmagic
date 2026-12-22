#include <AL_Model/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/Factory.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Model/Project/ModelSet.h>
#include <AL_Model/Project/Provider/Base_provider.h>
#include <UI/Editor/TextEditor/TextEditorSyntaxHighlighter.h>

namespace
{
	namespace Local
	{
		//-----
		// Function: Local::NameFiltersFromExtFilter()
		// Date: 19.11.2026
		// Splits a semicolon-separated QDir name filter. Blank tokens are dropped.
		//-----
		QStringList NameFiltersFromExtFilter(const QString& extFilter)
		{
			QStringList nameFilters;
			const QStringList tokens = extFilter.split(QLatin1Char(';'), Qt::SkipEmptyParts);
			for (const QString& token : tokens)
			{
				const QString trimmed = token.trimmed();
				if (trimmed.isEmpty())
				{
					continue;
				}
				nameFilters.append(trimmed);
			}
			return nameFilters;
		}

		//-----
		// Function: Local::FileNameMatchesFilters()
		// Date: 19.11.2026
		// True when the path's file name matches a QDir name filter. An empty filter matches nothing.
		//-----
		bool FileNameMatchesFilters(const QString& pathFileName, const QStringList& nameFilters)
		{
			if (nameFilters.isEmpty())
			{
				return false;
			}
			return QDir::match(nameFilters, QFileInfo(pathFileName).fileName());
		}
	}
}

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			
			Base::Base(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent)
				: QObject(parent)
				, _ModelSet(modelSet)

			{

			}

			//-----
			// Function: Base::Sync_AwmFiles()
			// Changed: 22.12.2026 — GitHub Release saves dirty awm editors and does not queue an upload.
			// Changed: 20.11.2026 — Return the number of AWM files queued for upload.
			//-----
			int Base::Sync_AwmFiles()
			{
				QString simPath = AwmProperties::Inst()->Project_Default_awm()->Dir();
				for (AL_UI::DrawingBoard* designTab : this->GetModelSet()->AllDesignTabs())
				{
					for (int i = 0; i < designTab->count(); i++)
					{
						AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(designTab->widget(i));
						if (document != nullptr)
						{
							QString vFilePathName = document->getDocumentName();

							QString filePath = QFileInfo(vFilePathName).canonicalFilePath();
							QString basePath = QFileInfo(simPath).canonicalFilePath();

							if (!filePath.isEmpty())
							{
								Q_ASSERT(!basePath.isEmpty());
								// if canonical fail(not exist/failt to access), fallback
								//if (filePath.isEmpty()) filePath = QDir::cleanPath(QFileInfo(vFilePathName).absoluteFilePath());
								//if (basePath.isEmpty()) basePath = QDir::cleanPath(QFileInfo(simPath).absoluteFilePath());

								//ALOGD("filePath=" << filePath);
								//ALOGD("basePath=" << basePath);

								bool bIsSimulation =
									(filePath == basePath) ||
									filePath.startsWith(basePath);
								if (bIsSimulation)
								{
									if (document->isModified())
									{
										document->save();
									}
								}
							}
						}
					}
				}
				return 0;
			}

			//-----
			// Function: Base::Sync_AwmFiles(const QString&)
			// Changed: 22.12.2026 — GitHub Release saves matching dirty awm editors and does not queue an upload.
			// Date: 19.11.2026
			// Saves dirty awm editors whose file names match extFilter, then queues only
			// those awm files. An empty filter queues nothing.
			//-----
			void Base::Sync_AwmFiles(const QString& extFilter)
			{
				const QStringList nameFilters = Local::NameFiltersFromExtFilter(extFilter);

				QString awmPath = AwmProperties::Inst()->Project_Default_awm()->Dir();
				for (AL_UI::DrawingBoard* designTab : this->GetModelSet()->AllDesignTabs())
				{
					for (int i = 0; i < designTab->count(); i++)
					{
						AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(designTab->widget(i));
						if (document == nullptr)
						{
							continue;
						}

						QString filePathName = document->getDocumentName();
						if (!Local::FileNameMatchesFilters(filePathName, nameFilters))
						{
							continue;
						}

						QString filePath = QFileInfo(filePathName).canonicalFilePath();
						QString basePath = QFileInfo(awmPath).canonicalFilePath();

						Q_ASSERT(!filePath.isEmpty());
						Q_ASSERT(!basePath.isEmpty());

						bool isAwm =
							(filePath == basePath) ||
							filePath.startsWith(basePath);
						if (!isAwm)
						{
							continue;
						}
						if (!document->isModified())
						{
							continue;
						}

						document->save();
					}
				}
			}
			
			//-----
			// Function: Base::Sync_ToolFiles()
			// Changed: 22.12.2026 — GitHub Release saves dirty tool editors and does not queue an upload.
			// Changed: 20.11.2026 — Return the number of tool files queued for upload.
			//-----
			int Base::Sync_ToolFiles()
			{
				QString toolPath = AwmProperties::Inst()->Project_Default_tool()->Dir();
				for (AL_UI::DrawingBoard* designTab : _ModelSet->AllDesignTabs())
				{
				for (int i = 0; i < designTab->count(); i++)
				{
					AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(designTab->widget(i));
					if (document != nullptr)
					{
						QString vFilePathName = document->getDocumentName();

						QString filePath = QFileInfo(vFilePathName).canonicalFilePath();
						QString basePath = QFileInfo(toolPath).canonicalFilePath();

						if (filePath.isEmpty())
						{
							continue;
						}

						Q_ASSERT(!basePath.isEmpty());
						// if canonical fail(not exist/failt to access), fallback
						//if (filePath.isEmpty()) filePath = QDir::cleanPath(QFileInfo(vFilePathName).absoluteFilePath());
						//if (basePath.isEmpty()) basePath = QDir::cleanPath(QFileInfo(implPath).absoluteFilePath());
						bool bIsImpl =
							(filePath == basePath) ||
							filePath.startsWith(basePath + QDir::separator());
						if (bIsImpl)
						{
							QString ext = QFileInfo(vFilePathName).suffix();
							if (ext == QStringLiteral("py")
								|| ext == QStringLiteral("tcl")
								)
							{
								if (document->isModified())
								{
									document->save();
								}
							}
						}
					}
				}
				}
				return 0;
			}

			//-----
			// Function: Base::Sync_DesignFiles()
			// Changed: 22.12.2026 — GitHub Release saves dirty design editors and does not queue an upload.
			// Changed: 20.11.2026 — Return the number of design files queued for upload.
			//-----
			int Base::Sync_DesignFiles()
			{
				QString designPath = AwmProperties::Inst()->Project_Default_design()->Dir();
				for (AL_UI::DrawingBoard* designTab : _ModelSet->AllDesignTabs())
				{
				for (int i = 0; i < designTab->count(); i++)
				{
					AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(designTab->widget(i));
					if (document != nullptr)
					{
						QString vFilePathName = document->getDocumentName();

						QString filePath = QFileInfo(vFilePathName).canonicalFilePath();
						QString basePath = QFileInfo(designPath).canonicalFilePath();

						if (filePath.isEmpty())
						{
							continue;
						}

						Q_ASSERT(!basePath.isEmpty());
						// if canonical fail(not exist/failt to access), fallback
						//if (filePath.isEmpty()) filePath = QDir::cleanPath(QFileInfo(vFilePathName).absoluteFilePath());
						//if (basePath.isEmpty()) basePath = QDir::cleanPath(QFileInfo(implPath).absoluteFilePath());
						bool bIsImpl =
							(filePath == basePath) ||
							filePath.startsWith(basePath + QDir::separator());
						if (bIsImpl)
						{
							QString ext = QFileInfo(vFilePathName).suffix();
							// Changed: 05.11.2026 — Save dirty *.pat editors before design file
							// sync so Make Test Bench uploads the editor contents.
							// Changed: 05.11.2026 — Save dirty *.sv and *.svh editors before design
							// file sync so Make Test Bench uploads the editor contents.
							// Changed: 04.11.2026 — Save dirty *.inc editors before design file sync
							// so Make Test Bench uploads the editor contents, not the stale disk file.
							if (ext == QStringLiteral("v")
								|| ext == QStringLiteral("vh")
								|| ext == QStringLiteral("sv")
								|| ext == QStringLiteral("svh")
								|| ext == QStringLiteral("h")
								|| ext == QStringLiteral("inc")
								|| ext == QStringLiteral("pat")
								|| ext == QStringLiteral("f")
								|| ext == QStringLiteral("cmd")
								)
							{
								if (document->isModified())
								{
									document->save();
								}
							}
						}
					}
				}
				}
				return 0;
			}

			//-----
			// Function: Base::Sync_ImplFiles()
			// Changed: 22.12.2026 — GitHub Release saves dirty impl editors and does not queue an upload.
			// Changed: 14.12.2026 — Moved from Synthesis::Base so Simulation FileSync can queue impl files.
			// Changed: 23.11.2026 — Return the number of implementation files queued for upload.
			//-----
			int Base::Sync_ImplFiles()
			{
				AL_UI::DrawingBoard* designTab = this->GetModelSet()->DesignTab();
				QString implPath = AwmProperties::Inst()->Project_Default_impl()->Dir();
				for (int i = 0; i < designTab->count(); i++)
				{
					AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(designTab->widget(i));
					if (document != nullptr)
					{
						QString vFilePathName = document->getDocumentName();

						QString filePath = QFileInfo(vFilePathName).canonicalFilePath();
						QString basePath = QFileInfo(implPath).canonicalFilePath();

						if (filePath.isEmpty())
						{
							continue;
						}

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
							// Changed: 14.12.2026 — Also save a modified *.mk editor under REPO_IMPL.
							if (ext == QStringLiteral("sdc")
								|| ext == QStringLiteral("sgdc")
								|| ext == QStringLiteral("tcl")
								|| ext == QStringLiteral("mk")
								|| bIsMakefile
								)
							{
								if (document->isModified())
								{
									document->save();
								}
							}
						}
					}
				}
				return 0;
			}

			//-----
			// Function: Base::Sync_FlowFiles()
			// Changed: 22.12.2026 — GitHub Release saves dirty flow editors and does not queue an upload.
			// Changed: 14.12.2026 — Moved from Synthesis::Base so Simulation FileSync can queue flow files.
			// Date: 14.12.2026
			// Saves modified editors under the flow directory, then queues flow files that need sync.
			//-----
			int Base::Sync_FlowFiles()
			{
				QString flowPath = AwmProperties::Inst()->Project_Default_flow()->Dir();
				QString basePath = QFileInfo(flowPath).canonicalFilePath();

				for (AL_UI::DrawingBoard* designTab : this->GetModelSet()->AllDesignTabs())
				{
					if (designTab == nullptr)
					{
						continue;
					}

					for (int i = 0; i < designTab->count(); i++)
					{
						AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(designTab->widget(i));
						if (document == nullptr)
						{
							continue;
						}

						QString vFilePathName = document->getDocumentName();
						QString filePath = QFileInfo(vFilePathName).canonicalFilePath();
						if (filePath.isEmpty() || basePath.isEmpty())
						{
							continue;
						}

						// Changed: 14.12.2026 — Any modified document under the flow root is saved.
						const bool bIsFlow =
							(filePath == basePath) ||
							filePath.startsWith(basePath + QDir::separator());
						if (bIsFlow && document->isModified())
						{
							document->save();
						}
					}
				}
				return 0;
			}

			QSharedPointer<ModelSet> Base::GetModelSet()
			{
				return _ModelSet;
			}


			
		}// end of 'namespace Provider'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'

