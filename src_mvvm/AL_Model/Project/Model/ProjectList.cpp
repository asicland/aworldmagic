#include <AL_Model/BuildOptions.h>
#include "ProjectList.h"

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			ProjectList::ProjectList(QObject* parent)
				: QAbstractItemModel(parent)
			{
			}

			ProjectList::~ProjectList()
			{

			}

			QString ProjectList::GetTcNameFromData(int idx) const
			{
				if (idx < 0 || idx >= _Data.size())
					return QString();
				return _Data.at(idx).directoryName;
			}

			QModelIndex ProjectList::index(int row, int column, const QModelIndex& parent) const
			{
				Q_UNUSED(parent)

					if (row < 0 || row >= _Data.size() || column < 0 || column >= _ColumnCount)
						return QModelIndex();

				return createIndex(row, column);
			}

			QModelIndex ProjectList::parent(const QModelIndex& child) const
			{
				Q_UNUSED(child)

					// This is a flat list, so no parent
					return QModelIndex();
			}

			int ProjectList::rowCount(const QModelIndex& parent) const
			{
				Q_UNUSED(parent)
					return _Data.size();
			}

			int ProjectList::columnCount(const QModelIndex& parent) const
			{
				return _ColumnCount;
			}

			QVariant ProjectList::data(const QModelIndex& index, int role) const
			{
				if (!index.isValid() || index.row() < 0 || index.row() >= _Data.size())
					return QVariant();

				const ProjectListItem& item = _Data.at(index.row());

				if (role == Qt::DisplayRole || role == Qt::EditRole)
				{
					if (index.column() == 0)
						return QVariant(item.directoryName);
					if (index.column() == 1)
						return QVariant(item.directoryCreateTime.toString(Qt::ISODate));
				}

				return QVariant();
			}

			QVariant ProjectList::headerData(int section, Qt::Orientation orientation, int role) const
			{
				if (orientation != Qt::Horizontal || role != Qt::DisplayRole)
					return QVariant();
				if (section == 0)
					return QVariant(tr("Directory name"));
				if (section == 1)
					return QVariant(tr("Create time"));
				return QVariant();
			}

			// Returns true if candidatePath is a valid IPXact design project:
			// has 'designs' and 'library'; designs has at least one vendor; designs/[vendor] has system, chip, platform.
			static bool isIpxactDesignProject(const QString& candidatePath)
			{
				QDir candidateDir(candidatePath);
				if (!candidateDir.exists())
					return false;

				// Must have 'designs' and 'library' subdirs
				QDir designsDir(candidateDir.absoluteFilePath(QStringLiteral("designs")));
				QDir libraryDir(candidateDir.absoluteFilePath(QStringLiteral("library")));
				if (!designsDir.exists() || !libraryDir.exists())
					return false;

				// designs must have at least one vendor subdir (name is arbitrary)
				QStringList vendors = designsDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
				if (vendors.isEmpty())
					return false;

				// At least one vendor must have system, chip, platform
				for (const QString& vendor : vendors)
				{
					QDir vendorDir(designsDir.absoluteFilePath(vendor));
					if (!vendorDir.exists())
						continue;
					bool hasSystem = vendorDir.exists(QStringLiteral("system"));
					bool hasChip = vendorDir.exists(QStringLiteral("chip"));
					bool hasPlatform = vendorDir.exists(QStringLiteral("platform"));
					if (hasSystem && hasChip && hasPlatform)
						return true;
				}
				return false;
			}

			void ProjectList::UpdateData(const QString& prjRootPath)
			{
				QDir rootDir(prjRootPath);
				if (!rootDir.exists())
				{
					beginResetModel();
					_Data.clear();
					endResetModel();
					return;
				}

				QStringList dirNames = rootDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
				QList<ProjectListItem> newData;
				for (const QString& name : dirNames)
				{
					QString fullPath = rootDir.absoluteFilePath(name);
					if (!isIpxactDesignProject(fullPath))
						continue;

					QFileInfo fi(fullPath);
					ProjectListItem item;
					item.directoryName = name;
					item.directoryCreateTime = fi.birthTime().isValid() ? fi.birthTime() : fi.lastModified();
					newData.append(item);
				}

				beginResetModel();
				_Data = newData;
				endResetModel();
			}

			QStringList ProjectList::GetAllTcNameList()
			{
				QStringList tcNameList;
				int rowCnt = this->rowCount();
				for (int idx = 0; idx < rowCnt; idx++) {
					QString tcName = this->GetTcNameFromData(idx);
					tcNameList.append(tcName);
				}
				return tcNameList;
			}

			bool ProjectList::IsThisProjectExist(const QString& prjPath)
			{
				if (prjPath.isEmpty())
					return false;
				QString name = QDir(prjPath).dirName();
				if (name.isEmpty() || name == QLatin1String("."))
					return false;
				for (const ProjectListItem& item : _Data)
				{
					if (item.directoryName == name)
						return true;
				}
				return false;
			}

		}// end of namespace Model
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'

