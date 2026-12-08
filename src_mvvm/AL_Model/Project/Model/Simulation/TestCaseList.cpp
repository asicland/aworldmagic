#include <AL_Model/BuildOptions.h>
#include <AL_Sim/Header.h>
#include "TestCaseList.h"

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			namespace Simulation
			{

				//-----
				// Function: TestCaseList::TestCaseList()
				// Changed: 16.11.2026 — Also start with an empty owned TestCase::ItemList.
				// Changed: 16.11.2026 — Start with an empty owned Config::Item::TestCase.
				//-----
				TestCaseList::TestCaseList(QObject* parent)
					: QAbstractItemModel(parent)
					, _SimConfigTestCase(new AL_Sim::Config::Item::TestCase())
					, _SimTestCaseItemList(new AL_Sim::TestCase::ItemList(QList<AL_Sim::TestCase::Item>()))
				{
				}

				TestCaseList::~TestCaseList()
				{

				}

				QString TestCaseList::GetTcNameFromData(int idx)
				{
					return _Data.at(idx).TestCaseName;
				}

				QModelIndex TestCaseList::index(int row, int column, const QModelIndex& parent) const
				{
					Q_UNUSED(parent)

					if (row < 0 || row >= _Data.size() || column < 0 || column >= _ColumnCount)
						return QModelIndex();

					return createIndex(row, column);
				}

				QModelIndex TestCaseList::parent(const QModelIndex& child) const 
				{
					Q_UNUSED(child)

					// This is a flat list, so no parent
					return QModelIndex();
				}

				int TestCaseList::rowCount(const QModelIndex& parent) const
				{
					Q_UNUSED(parent)
					return _Data.size();
				}

				int TestCaseList::columnCount(const QModelIndex& parent) const
				{
					return _ColumnCount;
				}

				QVariant TestCaseList::data(const QModelIndex& index, int role) const
				{
					if (!index.isValid() || index.row() < 0 || index.row() >= _Data.size())
						return QVariant();

					if (role == Qt::DisplayRole || role == Qt::EditRole)
					{
						const TestCaseRow& row = _Data.at(index.row());
						switch (index.column())
						{
						case 0:
							return row.TestCaseName;
						case 1:
							return row.TestCaseArgument;
						case 2:
							return row.TestCaseAbsolutePath;
						default:
							return QVariant();
						}
					}

					return QVariant();
				}

				QVariant TestCaseList::headerData(int section, Qt::Orientation orientation, int role) const
				{
					if (orientation != Qt::Horizontal || role != Qt::DisplayRole)
						return QVariant();

					switch (section)
					{
					case 0:
						return QStringLiteral("TestCase");
					case 1:
						return QStringLiteral("Argument");
					case 2:
						return QStringLiteral("Absolute Path");
					default:
						return QVariant();
					}

					return QVariant();
				}

				//-----
				// Function: TestCaseList::UpdateData()
				// Changed: 16.11.2026 — Store the parsed rows in the owned TestCase::ItemList.
				// Changed: 16.11.2026 — Use the caller-supplied Config::Loader::Base. Do not create another one.
				// Changed: 16.11.2026 — Load rows from AL_Sim::TestCase::Loader::Base.
				// Absolute path is testcase_path plus the testcase name. The version 0
				// directory scan and the hand-written XML parse are gone.
				//-----
				void TestCaseList::UpdateData(QSharedPointer<AL_Sim::Config::Loader::Base> loader)
				{
					// Resolved testcase XML path from the shared loader. Added: 16.11.2026
					const QString xmlPath = loader ? QString(loader->GetTestCaseXmlFileName()) : QString();
					if (loader.isNull() || xmlPath.isEmpty())
					{
						ALOGD("test_case.xml_file was not resolved. Testcase list cleared.");
						_SimConfigTestCase = QSharedPointer<AL_Sim::Config::Item::TestCase>(
							new AL_Sim::Config::Item::TestCase());
						_SimTestCaseItemList = QSharedPointer<AL_Sim::TestCase::ItemList>(
							new AL_Sim::TestCase::ItemList(QList<AL_Sim::TestCase::Item>()));
						beginResetModel();
						_Data.clear();
						endResetModel();
						return;
					}

					// Copy the loader's testcase item into this model. Added: 16.11.2026
					_SimConfigTestCase = QSharedPointer<AL_Sim::Config::Item::TestCase>(
						new AL_Sim::Config::Item::TestCase(loader->GetTestCase()));

					// Changed: 16.11.2026 — Directory comes from test_case.path.
					// Resolved testcase directory from testcase_path. Added: 16.11.2026
					const QString testCaseDirectory = QString(loader->GetTestCasePath());
					QSharedPointer<AL_Sim::TestCase::Loader::Base> testCase =
						AL_Sim::Factory::CreateTestCase(xmlPath, testCaseDirectory);

					QList<TestCaseRow> rows;
					QList<AL_Sim::TestCase::Item> itemRows;
					if (testCase)
					{
						itemRows = testCase->GetItemList().GetItems();
						for (int index = 0; index < itemRows.size(); ++index)
						{
							const AL_Sim::TestCase::Item& item = itemRows.at(index);
							TestCaseRow row;
							row.TestCaseName = item.GetName();
							row.TestCaseArgument = item.GetPlusargList().join(QStringLiteral(" "));
							row.TestCaseAbsolutePath = item.GetAbsolutePath();
							rows.append(row);
						}
					}

					// Parsed test_case.xml rows owned by this model. Added: 16.11.2026
					_SimTestCaseItemList = QSharedPointer<AL_Sim::TestCase::ItemList>(
						new AL_Sim::TestCase::ItemList(itemRows));

					beginResetModel();
					_Data = rows;
					endResetModel();
				}

				//-----
				// Function: TestCaseList::GetSimConfigTestCase()
				// Date: 16.11.2026
				// Returns the config item owned by this model.
				//-----
				QSharedPointer<AL_Sim::Config::Item::TestCase> TestCaseList::GetSimConfigTestCase() const
				{
					return _SimConfigTestCase;
				}

				//-----
				// Function: TestCaseList::GetSimTestCaseItemList()
				// Date: 16.11.2026
				// Returns the testcase rows owned by this model.
				//-----
				QSharedPointer<AL_Sim::TestCase::ItemList> TestCaseList::GetSimTestCaseItemList() const
				{
					return _SimTestCaseItemList;
				}

				QStringList TestCaseList::GetAllTcNameList()
				{
					QStringList tcNameList;
					int rowCnt = this->rowCount();
					for (int idx = 0; idx < rowCnt; idx++) {
						QString tcName = this->GetTcNameFromData(idx);
						tcNameList.append(tcName);
					}
					return tcNameList;
				}

				QString TestCaseList::GetTcNameFromPathFileName(QString pathFileName)
				{
					QString tcName;
					QString inputPathName = QFileInfo(pathFileName).absolutePath();

					QStringList tcNameList;
					int rowCnt = this->rowCount();
					for (int idx = 0; idx < rowCnt; idx++) {

						const TestCaseRow& row = _Data.at(idx);
						if (inputPathName == row.TestCaseAbsolutePath) {
							tcName = this->GetTcNameFromData(idx);
							break;
						}

					}
					return tcName;
				}

			} // end of 'namespace Simualtion'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'


