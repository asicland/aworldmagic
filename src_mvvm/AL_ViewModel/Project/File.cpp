#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Props/Project/Default_sim.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Comm/Utils/OpenContainingFolder.h>
#include <AL_Comm/Utils/CopyPathToClipboard.h>
#include <AL_ViewModel/Project/File.h>

#include <UI/HWDesign/HWComponentItem.h>

namespace AL_ViewModel
{
	namespace Project
	{

		File::File(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent)
			: Base(modelMain, parent)
		{
			auto model = this->GetModelMain()->ModelProject()->GetFileModel();
			_Filter = qSharedPointerCast<QSortFilterProxyModel>(model);
			Q_ASSERT(_Filter);
		}

		const QAbstractItemModel* File::GetModelData()
		{
			return this->GetModelMain()->ModelProject()->GetFileModel().get();
		}
		
		void File::SetupSignal(QObject* qmlObject)
		{
			_QmlObject = qmlObject;

			connect(qmlObject, SIGNAL(signalLeafItemClicked(int, int, QVariant)), this, SLOT(slotLeafItemClicked(int, int, QVariant)));
			// Changed: 23.11.2026 — Prj-File leaf drag carries a local file URL for FileSet Files.
			connect(qmlObject, SIGNAL(signalDragStarted(int, int, QVariant)), this, SLOT(slotDragStarted(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalOpenContainingFolderRequested(int, int, QVariant)), this, SLOT(slotOpenFolderRequested(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalOpenFolderRequested(int, int, QVariant)), this, SLOT(slotOpenFolderRequested(int, int, QVariant)));
			// Changed: 16.10.2026 — Leaf Copy to Clipboard uses AL_Comm::Utils::CopyPathToClipboard.
			connect(qmlObject, SIGNAL(signalCopyPathToClipboardRequested(int, int, QVariant, QString)), this, SLOT(slotCopyPathToClipboardRequested(int, int, QVariant, QString)));

			connect(AwmProperties::Inst(), &AwmProperties::signalAwmPropProjectDefaultChanged, this, &File::slotAwmPropProjectDefaultChanged);

			connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectFileRequestRevealTestCase,
				this, &File::slotRevealTestCase, Qt::QueuedConnection);
			// Changed: 13.09.2026 — Reveal arbitrary project-relative paths (e.g. synthesis/sdc).
			connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectFileRequestRevealPath,
				this, &File::slotRevealPath, Qt::QueuedConnection);
		}

		QString File::ConvertToPathFileName(QVariant modelData)
		{
			QModelIndex currentIndex = modelData.value<QModelIndex>();
			Q_ASSERT(currentIndex.isValid());
			if (!currentIndex.isValid())
				return QString();

			QModelIndex sourceIndex = _Filter->mapToSource(currentIndex);
			Q_ASSERT(sourceIndex.isValid());
			if (!sourceIndex.isValid())
				return QString();


			// FileFilter's source is FileModel (QFileSystemModel)
			QAbstractItemModel* src = _Filter->sourceModel();
			Q_ASSERT(src);
			if (!src)
				return QString();

			// Full path: QFileSystemModel::FilePathRole
			QString pathFileName = src->data(sourceIndex, QFileSystemModel::FilePathRole).toString();

			Q_ASSERT(QFileInfo(pathFileName).exists());

			return pathFileName;
		}

		void File::slotLeafItemClicked(int row, int column, QVariant modelData)
		{
			QString pathFileName = this->ConvertToPathFileName(modelData);
		    emit AwmSignal::GetInst()->signalOpenTextEditor(pathFileName, 0, 0);
		}

		//-----
		// Function: File::slotDragStarted()
		// Date: 23.11.2026
		// Starts a text/uri-list drag for one project file (see header).
		//-----
		void File::slotDragStarted(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row);
			Q_UNUSED(column);

			if (_QmlObject == nullptr)
			{
				return;
			}

			const QString pathFileName = ConvertToPathFileName(modelData);
			if (pathFileName.isEmpty() || !QFileInfo(pathFileName).isFile())
			{
				return;
			}

			QMimeData* mimeData = new QMimeData();
			mimeData->setUrls({ QUrl::fromLocalFile(pathFileName) });

			QDrag* drag = new QDrag(_QmlObject);
			drag->setMimeData(mimeData);
			drag->exec(Qt::CopyAction);
		}

		void File::slotAwmPropProjectDefaultChanged(const QString& newPath)
		{
			_QmlObject->setProperty("projectPath", newPath);
		}

		// Changed: 05.10.2026 — Call OpenContainingFolder directly; drop signalProjectFileRequestOpenFolder.
		//-----
		// Function: File::slotOpenFolderRequested()
		// Changed: 05.10.2026 — Pass the item path so OpenContainingFolder resolves the parent once.
		//-----
		void File::slotOpenFolderRequested(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row);
			Q_UNUSED(column);

			QString const pathFileName = ConvertToPathFileName(modelData);
			if (pathFileName.isEmpty())
			{
				return;
			}

			AL_Comm::Utils::OpenContainingFolder(pathFileName);
		}

		void File::slotRevealTestCase(const QString& tcName)
		{
			if (!_QmlObject || tcName.isEmpty()) {
				return;
			}

			AwmProperties* props = AwmProperties::Inst();
			if (props == nullptr) {
				return;
			}

			const QString tcAbsPath = QDir::cleanPath(
				props->Project_Default_sim()->source_testcase(tcName));
			const QString prjRoot = QDir::cleanPath(props->Project_Default()->Dir());
			const QString relPath = QDir(prjRoot).relativeFilePath(tcAbsPath);

			if (relPath.isEmpty() || relPath.startsWith(QLatin1String(".."))) {
				return;
			}

			const QStringList segments = relPath.split(QLatin1Char('/'), Qt::SkipEmptyParts);
			if (segments.isEmpty()) {
				return;
			}

			QMetaObject::invokeMethod(_QmlObject, "revealTestCasePath",
				Q_ARG(QVariant, QVariant::fromValue(segments)));
		}

		//-----
		// Function: File::slotRevealPath()
		// Date: 13.09.2026
		// Map absolute path under project root to FileTree path segments.
		//-----
		void File::slotRevealPath(const QString& absolutePathUnderProject)
		{
			if (!_QmlObject || absolutePathUnderProject.isEmpty())
			{
				return;
			}

			AwmProperties* props = AwmProperties::Inst();
			if (props == nullptr)
			{
				return;
			}

			const QString absPath = QDir::cleanPath(absolutePathUnderProject);
			const QString prjRoot = QDir::cleanPath(props->Project_Default()->Dir());
			const QString relPath = QDir(prjRoot).relativeFilePath(absPath);

			if (relPath.isEmpty() || relPath.startsWith(QLatin1String("..")))
			{
				return;
			}

			const QStringList segments = relPath.split(QLatin1Char('/'), Qt::SkipEmptyParts);
			if (segments.isEmpty())
			{
				return;
			}

			QMetaObject::invokeMethod(_QmlObject, "revealTestCasePath",
				Q_ARG(QVariant, QVariant::fromValue(segments)));
		}

		//-----
		// Function: File::slotCopyPathToClipboardRequested()
		// Date: 16.10.2026
		// Maps the QML kind token to ClipboardPathKind and copies that text.
		//-----
		void File::slotCopyPathToClipboardRequested(int row, int column, QVariant modelData, QString const& kind)
		{
			Q_UNUSED(row);
			Q_UNUSED(column);

			QString const pathFileName = ConvertToPathFileName(modelData);
			if (pathFileName.isEmpty())
			{
				return;
			}

			// QML kind token -> clipboard form. Added: 16.10.2026
			AL_Comm::Utils::ClipboardPathKind pathKind = AL_Comm::Utils::ClipboardPathKind::FullPath;
			if (kind == QLatin1String("fullPath"))
			{
				pathKind = AL_Comm::Utils::ClipboardPathKind::FullPath;
			}
			else if (kind == QLatin1String("fileName"))
			{
				pathKind = AL_Comm::Utils::ClipboardPathKind::FileName;
			}
			else if (kind == QLatin1String("relativePath"))
			{
				pathKind = AL_Comm::Utils::ClipboardPathKind::RelativePath;
			}
			else if (kind == QLatin1String("folderPath"))
			{
				pathKind = AL_Comm::Utils::ClipboardPathKind::FolderPath;
			}
			else
			{
				return;
			}

			// Project root for Relative Path only. Added: 16.10.2026
			QString baseDir;
			if (pathKind == AL_Comm::Utils::ClipboardPathKind::RelativePath)
			{
				AwmProperties* props = AwmProperties::Inst();
				if (props == nullptr)
				{
					return;
				}

				baseDir = props->Project_Default()->Dir();
			}

			AL_Comm::Utils::CopyPathToClipboard(pathFileName, pathKind, baseDir);
		}

		
	} // end of 'namespace Project'

}; // end of 'namespace AL_ViewModels'
