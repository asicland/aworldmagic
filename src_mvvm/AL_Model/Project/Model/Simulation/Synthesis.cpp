#include <AL_Model/BuildOptions.h>

#include <AL_Model/Project/Model/Simulation/Synthesis.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			namespace Simulation
			{
				//-----
				// Function: Synthesis::Synthesis()
				// Date: 24.11.2026
				// Creates an empty model and an empty owned config item.
				//-----
				Synthesis::Synthesis(QObject* parent)
					: QAbstractItemModel(parent)
					, _SimConfigSynthesis(new AL_Sim::Config::Item::Synthesis())
				{
				}

				//-----
				// Function: Synthesis::~Synthesis()
				// Date: 24.11.2026
				// Releases the model. The shared config item stays with its other owners.
				//-----
				Synthesis::~Synthesis()
				{
				}

				//-----
				// Function: Synthesis::index()
				// Date: 24.11.2026
				// The model has no rows yet, so every index is invalid.
				//-----
				QModelIndex Synthesis::index(int row, int column, const QModelIndex& parent) const
				{
					Q_UNUSED(row)
					Q_UNUSED(column)
					Q_UNUSED(parent)
					return QModelIndex();
				}

				//-----
				// Function: Synthesis::parent()
				// Date: 24.11.2026
				// The model is flat and empty, so there is no parent.
				//-----
				QModelIndex Synthesis::parent(const QModelIndex& child) const
				{
					Q_UNUSED(child)
					return QModelIndex();
				}

				//-----
				// Function: Synthesis::rowCount()
				// Date: 24.11.2026
				// Row loading is not implemented yet.
				//-----
				int Synthesis::rowCount(const QModelIndex& parent) const
				{
					Q_UNUSED(parent)
					return 0;
				}

				//-----
				// Function: Synthesis::columnCount()
				// Date: 24.11.2026
				// Column loading is not implemented yet.
				//-----
				int Synthesis::columnCount(const QModelIndex& parent) const
				{
					Q_UNUSED(parent)
					return 0;
				}

				//-----
				// Function: Synthesis::data()
				// Date: 24.11.2026
				// There are no cells to display.
				//-----
				QVariant Synthesis::data(const QModelIndex& index, int role) const
				{
					Q_UNUSED(index)
					Q_UNUSED(role)
					return QVariant();
				}

				//-----
				// Function: Synthesis::headerData()
				// Date: 24.11.2026
				// There are no columns to label.
				//-----
				QVariant Synthesis::headerData(int section, Qt::Orientation orientation, int role) const
				{
					Q_UNUSED(section)
					Q_UNUSED(orientation)
					Q_UNUSED(role)
					return QVariant();
				}

				//-----
				// Function: Synthesis::UpdateData()
				// Date: 24.11.2026
				// Copies synthesis from the shared loader. Does not fill model rows.
				//-----
				void Synthesis::UpdateData(QSharedPointer<AL_Sim::Config::Loader::Base> loader)
				{
					if (loader.isNull())
					{
						_SimConfigSynthesis = QSharedPointer<AL_Sim::Config::Item::Synthesis>(
							new AL_Sim::Config::Item::Synthesis());
						return;
					}

					_SimConfigSynthesis = QSharedPointer<AL_Sim::Config::Item::Synthesis>(
						new AL_Sim::Config::Item::Synthesis(loader->GetSynthesis()));
				}

				//-----
				// Function: Synthesis::GetSimConfigSynthesis()
				// Date: 24.11.2026
				// Returns the config item owned by this model.
				//-----
				QSharedPointer<AL_Sim::Config::Item::Synthesis> Synthesis::GetSimConfigSynthesis() const
				{
					return _SimConfigSynthesis;
				}

			} // end of 'namespace Simulation'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'
