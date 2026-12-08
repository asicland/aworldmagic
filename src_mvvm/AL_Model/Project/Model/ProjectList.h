#pragma once

#include <AL_Model/BuildOptionsH.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			class ProjectList : public QAbstractItemModel
			{
				Q_OBJECT

			private:
				struct ProjectListItem
				{
					QString directoryName;
					QDateTime directoryCreateTime;
				};

			private:
				QList<ProjectListItem> _Data;
				static const int _ColumnCount = 2;

			public:
				ProjectList(QObject* parent = nullptr);
				~ProjectList();

			public:
				QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
				QModelIndex parent(const QModelIndex& child) const override;
				int rowCount(const QModelIndex& parent = QModelIndex()) const override;
				int columnCount(const QModelIndex& parent = QModelIndex()) const override;
				QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
				QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

			public:
				void UpdateData(const QString& prjRootPath);
				QStringList GetAllTcNameList();
				bool IsThisProjectExist(const QString& prjPath);

			private:
				QString GetTcNameFromData(int idx) const;
			};

		}//end of namespace 'Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'

