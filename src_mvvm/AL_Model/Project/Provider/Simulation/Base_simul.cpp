#include <AL_Model/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Sim/Header.h>

#include <AL_Model/Project/Provider/Simulation/Base_simul.h>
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

		//-----
		// Function: Local::DecodeWslStatusOutput()
		// Date: 08.12.2026
		// wsl.exe --status is UTF-16 LE. A BOM or embedded NUL selects that decoding.
		//-----
		QString DecodeWslStatusOutput(const QByteArray& raw)
		{
			const bool hasBom = raw.size() >= 2
				&& static_cast<unsigned char>(raw.at(0)) == 0xFF
				&& static_cast<unsigned char>(raw.at(1)) == 0xFE;
			if (!hasBom && !raw.contains('\0'))
			{
				return QString::fromUtf8(raw);
			}

			const int offset = hasBom ? 2 : 0;
			const qsizetype unitCount = (raw.size() - offset) / 2;
			if (unitCount <= 0)
			{
				return QString();
			}
			return QString::fromUtf16(
				reinterpret_cast<const char16_t*>(raw.constData() + offset),
				unitCount);
		}

		//-----
		// Function: Local::DefaultDistributionIsUbuntu()
		// Date: 08.12.2026
		// The value after ':' must start with Ubuntu. A digits-only value is the version line.
		//-----
		bool DefaultDistributionIsUbuntu(const QString& statusText)
		{
			const QStringList lines = statusText.split(QLatin1Char('\n'), Qt::SkipEmptyParts);
			for (const QString& rawLine : lines)
			{
				const QString line = rawLine.trimmed();
				const int colon = line.indexOf(QLatin1Char(':'));
				if (colon < 0)
				{
					continue;
				}

				const QString value = line.mid(colon + 1).trimmed();
				if (value.isEmpty())
				{
					continue;
				}

				bool digitsOnly = false;
				value.toInt(&digitsOnly);
				if (digitsOnly)
				{
					continue;
				}
				if (value.startsWith(QStringLiteral("Ubuntu"), Qt::CaseInsensitive))
				{
					return true;
				}
			}
			return false;
		}

		//-----
		// Function: Local::ShowWslUbuntuRequired()
		// Date: 08.12.2026
		// One English error for a missing WSL install or a non-Ubuntu default distribution.
		//-----
		void ShowWslUbuntuRequired()
		{
			emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
				QStringLiteral("WSL"),
				QStringLiteral("Ubuntu is not installed as the default WSL distribution.\nInstall WSL and set Ubuntu as the default distribution, then try again."));
		}
	}
}

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Simulation
			{

				Base::Base(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent) 
					: Provider::Base(modelSet, parent)
				{

				}

				//-----
				// Function: Base::Sync_SimFiles()
				// Changed: 20.11.2026 — Return the number of simulation files queued for upload.
				//-----
				int Base::Sync_SimFiles()
				{
					AL_UI::DrawingBoard* designTab = this->GetModelSet()->DesignTab();
					QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel = this->GetModelSet()->RemoteFileSyncModel();

					//Sync ImplFiles
					QSharedPointer<Model::ProjectV1::SimFiles> simFiles = this->GetModelSet()->SimFilesModel();
					QString simPath = AwmProperties::Inst()->Project_Default_sim()->Dir();
					for (int i = 0; i < designTab->count(); i++)
					{
						AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(designTab->widget(i));
						if (document != nullptr)
						{
							QString vFilePathName = document->getDocumentName();

							QString filePath = QFileInfo(vFilePathName).canonicalFilePath();
							QString basePath = QFileInfo(simPath).canonicalFilePath();

							if (filePath.isEmpty())
							{
								continue;
							}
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
									simFiles->SavedThisFile(vFilePathName);
								}
							}
						}
					}
					return simFiles->Sync();
				}

				//-----
				// Function: Base::Sync_SimFiles(const QString&)
				// Date: 19.11.2026
				// Saves dirty sim editors whose file names match extFilter, then queues only
				// those sim files. An empty filter queues nothing.
				//-----
				void Base::Sync_SimFiles(const QString& extFilter)
				{
					const QStringList nameFilters = Local::NameFiltersFromExtFilter(extFilter);

					AL_UI::DrawingBoard* designTab = this->GetModelSet()->DesignTab();
					QSharedPointer<Model::ProjectV1::SimFiles> simFiles = this->GetModelSet()->SimFilesModel();
					QString simPath = AwmProperties::Inst()->Project_Default_sim()->Dir();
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
						QString basePath = QFileInfo(simPath).canonicalFilePath();

						Q_ASSERT(!filePath.isEmpty());
						Q_ASSERT(!basePath.isEmpty());

						bool isSimulation =
							(filePath == basePath) ||
							filePath.startsWith(basePath);
						if (!isSimulation)
						{
							continue;
						}
						if (!document->isModified())
						{
							continue;
						}

						document->save();
						simFiles->SavedThisFile(filePathName);
					}
					simFiles->Sync(nameFilters);
				}

				//-----
				// Function: Base::RequireWslUbuntuDefault()
				// Date: 08.12.2026
				// WSL runs may start only when wsl.exe --status names Ubuntu as the default
				// distribution. Other tool-server types and non-Windows builds skip the command.
				//-----
				bool Base::RequireWslUbuntuDefault()
				{
					const QSharedPointer<Model::Simulation::ToolServer> toolServerModel =
						this->GetModelSet()->SimulationToolServerModel();
					if (toolServerModel.isNull())
					{
						return true;
					}

					const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
						toolServerModel->GetSimConfigToolServer();
					if (toolServer.isNull()
						|| toolServer->GetType() != AL_Sim::Config::Item::ToolServer::EType::WSL)
					{
						return true;
					}

#if (AWM_OS != AWM_OS_WIN)
					return true;
#else
					QProcess process;
					process.start(QStringLiteral("wsl.exe"), { QStringLiteral("--status") });
					if (!process.waitForFinished(15000))
					{
						process.kill();
						process.waitForFinished(1000);
						Local::ShowWslUbuntuRequired();
						return false;
					}

					QByteArray raw = process.readAllStandardOutput();
					raw.append(process.readAllStandardError());
					if (!Local::DefaultDistributionIsUbuntu(Local::DecodeWslStatusOutput(raw)))
					{
						Local::ShowWslUbuntuRequired();
						return false;
					}
					return true;
#endif
				}
				
			}; // end of 'namespace Simulation'
		};// end of 'namespace Provider'
	};// end of 'namespace Project'
};// end of 'namespace AL_Model' 

