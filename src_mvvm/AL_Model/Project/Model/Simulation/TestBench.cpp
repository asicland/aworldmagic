#include <AL_Model/BuildOptions.h>

#include <AL_Model/Project/Model/Simulation/TestBench.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			namespace Simulation
			{
				//-----
				// Function: TestBench::TestBench()
				// Date: 16.11.2026
				// Creates an empty model and an empty owned config item.
				//-----
				TestBench::TestBench(QObject* parent)
					: QAbstractItemModel(parent)
					, _SimConfigTestBench(new AL_Sim::Config::Item::TestBench())
				{
				}

				//-----
				// Function: TestBench::~TestBench()
				// Date: 16.11.2026
				// Releases the model. The shared config item stays with its other owners.
				//-----
				TestBench::~TestBench()
				{
				}

				//-----
				// Function: TestBench::index()
				// Date: 16.11.2026
				// The model has no rows yet, so every index is invalid.
				//-----
				QModelIndex TestBench::index(int row, int column, const QModelIndex& parent) const
				{
					Q_UNUSED(row)
					Q_UNUSED(column)
					Q_UNUSED(parent)
					return QModelIndex();
				}

				//-----
				// Function: TestBench::parent()
				// Date: 16.11.2026
				// The model is flat and empty, so there is no parent.
				//-----
				QModelIndex TestBench::parent(const QModelIndex& child) const
				{
					Q_UNUSED(child)
					return QModelIndex();
				}

				//-----
				// Function: TestBench::rowCount()
				// Date: 16.11.2026
				// Row loading is not implemented yet.
				//-----
				int TestBench::rowCount(const QModelIndex& parent) const
				{
					Q_UNUSED(parent)
					return 0;
				}

				//-----
				// Function: TestBench::columnCount()
				// Date: 16.11.2026
				// Column loading is not implemented yet.
				//-----
				int TestBench::columnCount(const QModelIndex& parent) const
				{
					Q_UNUSED(parent)
					return 0;
				}

				//-----
				// Function: TestBench::data()
				// Date: 16.11.2026
				// There are no cells to display.
				//-----
				QVariant TestBench::data(const QModelIndex& index, int role) const
				{
					Q_UNUSED(index)
					Q_UNUSED(role)
					return QVariant();
				}

				//-----
				// Function: TestBench::headerData()
				// Date: 16.11.2026
				// There are no columns to label.
				//-----
				QVariant TestBench::headerData(int section, Qt::Orientation orientation, int role) const
				{
					Q_UNUSED(section)
					Q_UNUSED(orientation)
					Q_UNUSED(role)
					return QVariant();
				}

				//-----
				// Function: TestBench::UpdateData()
				// Date: 16.11.2026
				// Copies test_bench from the shared loader. Does not fill model rows.
				//-----
				void TestBench::UpdateData(QSharedPointer<AL_Sim::Config::Loader::Base> loader)
				{
					if (loader.isNull())
					{
						_SimConfigTestBench = QSharedPointer<AL_Sim::Config::Item::TestBench>(
							new AL_Sim::Config::Item::TestBench());
						return;
					}

					_SimConfigTestBench = QSharedPointer<AL_Sim::Config::Item::TestBench>(
						new AL_Sim::Config::Item::TestBench(loader->GetTestBench()));
				}

				//-----
				// Function: TestBench::GetSimConfigTestBench()
				// Date: 16.11.2026
				// Returns the config item owned by this model.
				//-----
				QSharedPointer<AL_Sim::Config::Item::TestBench> TestBench::GetSimConfigTestBench() const
				{
					return _SimConfigTestBench;
				}

			} // end of 'namespace Simulation'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'
