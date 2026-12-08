#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Sim/Config/Item/TestCase.h>
#include <AL_Sim/Config/Loader/Base.h>
#include <AL_Sim/TestCase/Item/ItemList.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			namespace Simulation
			{
				class TestCaseList : public QAbstractItemModel
				{
					Q_OBJECT
		
				private:
					struct TestCaseRow
					{
						QString TestCaseName;
						QString TestCaseArgument;
						QString TestCaseAbsolutePath;
					};

					QList<TestCaseRow> _Data;
					const int _ColumnCount = 3;

					//! Config item from test_case. Empty until UpdateData. Added: 16.11.2026
					QSharedPointer<AL_Sim::Config::Item::TestCase> _SimConfigTestCase;

					//! Rows loaded from test_case.xml. Empty until UpdateData. Added: 16.11.2026
					QSharedPointer<AL_Sim::TestCase::ItemList> _SimTestCaseItemList;

				public:
					TestCaseList(QObject* parent = nullptr);
					~TestCaseList();
			
				public:
					QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
					QModelIndex parent(const QModelIndex& child) const override;
					int rowCount(const QModelIndex& parent = QModelIndex()) const override;
					int columnCount(const QModelIndex& parent = QModelIndex()) const override;
					QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
					QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

				public:
					// Changed: 16.11.2026 — The caller passes the one shared simulation config loader.
					/*!
					 * Reload rows from the shared simulation config loader.
					 * Added: 16.11.2026
					 *
					 * Copies loader->GetTestCase() into the owned item, then loads XML rows
					 * from that loader. A null loader or an empty XML path clears the rows
					 * and stores an empty item.
					 *
					 * @param [in] loader Shared awm.sim_cfg.json loader. May be null.
					 */
					void UpdateData(QSharedPointer<AL_Sim::Config::Loader::Base> loader);

					/*!
					 * Testcase config item owned by this model.
					 * Added: 16.11.2026
					 *
					 * @return Shared item. Empty until UpdateData receives a loader.
					 */
					QSharedPointer<AL_Sim::Config::Item::TestCase> GetSimConfigTestCase() const;

					/*!
					 * Testcase rows owned by this model.
					 * Added: 16.11.2026
					 *
					 * @return Shared item list. Empty until UpdateData loads test_case.xml.
					 */
					QSharedPointer<AL_Sim::TestCase::ItemList> GetSimTestCaseItemList() const;

					QStringList GetAllTcNameList();
					QString GetTcNameFromPathFileName(QString pathFileName);

				private:
					QString GetTcNameFromData(int idx);
				};

			} // end of 'namespace Simualtion'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'

