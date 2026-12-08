#include <AL_Model/BuildOptions.h>

#include <AL_Model/Project/Model/Simulation/Regression.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			namespace Simulation
			{
				//-----
				// Function: Regression::Regression()
				// Date: 18.11.2026
				// Creates an empty model and an empty owned config item.
				//-----
				Regression::Regression(QObject* parent)
					: QAbstractItemModel(parent)
					, _SimConfigRegression(new AL_Sim::Config::Item::Regression())
				{
				}

				//-----
				// Function: Regression::~Regression()
				// Date: 18.11.2026
				// Releases the model. The shared config item stays with its other owners.
				//-----
				Regression::~Regression()
				{
				}

				//-----
				// Function: Regression::index()
				// Date: 18.11.2026
				// The model has no rows yet, so every index is invalid.
				//-----
				QModelIndex Regression::index(int row, int column, const QModelIndex& parent) const
				{
					Q_UNUSED(row)
					Q_UNUSED(column)
					Q_UNUSED(parent)
					return QModelIndex();
				}

				//-----
				// Function: Regression::parent()
				// Date: 18.11.2026
				// The model is flat and empty, so there is no parent.
				//-----
				QModelIndex Regression::parent(const QModelIndex& child) const
				{
					Q_UNUSED(child)
					return QModelIndex();
				}

				//-----
				// Function: Regression::rowCount()
				// Date: 18.11.2026
				// Row loading is not implemented yet.
				//-----
				int Regression::rowCount(const QModelIndex& parent) const
				{
					Q_UNUSED(parent)
					return 0;
				}

				//-----
				// Function: Regression::columnCount()
				// Date: 18.11.2026
				// Column loading is not implemented yet.
				//-----
				int Regression::columnCount(const QModelIndex& parent) const
				{
					Q_UNUSED(parent)
					return 0;
				}

				//-----
				// Function: Regression::data()
				// Date: 18.11.2026
				// There are no cells to display.
				//-----
				QVariant Regression::data(const QModelIndex& index, int role) const
				{
					Q_UNUSED(index)
					Q_UNUSED(role)
					return QVariant();
				}

				//-----
				// Function: Regression::headerData()
				// Date: 18.11.2026
				// There are no columns to label.
				//-----
				QVariant Regression::headerData(int section, Qt::Orientation orientation, int role) const
				{
					Q_UNUSED(section)
					Q_UNUSED(orientation)
					Q_UNUSED(role)
					return QVariant();
				}

				//-----
				// Function: Regression::UpdateData()
				// Date: 18.11.2026
				// Copies regression from the shared loader. Does not fill model rows.
				//-----
				void Regression::UpdateData(QSharedPointer<AL_Sim::Config::Loader::Base> loader)
				{
					if (loader.isNull())
					{
						_SimConfigRegression = QSharedPointer<AL_Sim::Config::Item::Regression>(
							new AL_Sim::Config::Item::Regression());
						return;
					}

					_SimConfigRegression = QSharedPointer<AL_Sim::Config::Item::Regression>(
						new AL_Sim::Config::Item::Regression(loader->GetRegression()));
				}

				//-----
				// Function: Regression::GetSimConfigRegression()
				// Date: 18.11.2026
				// Returns the config item owned by this model.
				//-----
				QSharedPointer<AL_Sim::Config::Item::Regression> Regression::GetSimConfigRegression() const
				{
					return _SimConfigRegression;
				}

			} // end of 'namespace Simulation'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'
