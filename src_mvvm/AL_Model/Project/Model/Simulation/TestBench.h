#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Sim/Config/Item/TestBench.h>
#include <AL_Sim/Config/Loader/Base.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			namespace Simulation
			{
				class TestBench : public QAbstractItemModel
				{
					Q_OBJECT

				public:
					/*!
					 * Create an empty testbench model that owns one config item.
					 * Added: 16.11.2026
					 *
					 * @param [in] parent QObject parent. The model does not load rows.
					 */
					explicit TestBench(QObject* parent = nullptr);

					~TestBench();

					QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
					QModelIndex parent(const QModelIndex& child) const override;
					int rowCount(const QModelIndex& parent = QModelIndex()) const override;
					int columnCount(const QModelIndex& parent = QModelIndex()) const override;
					QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
					QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

					/*!
					 * Store the testbench config item from the shared simulation loader.
					 * Added: 16.11.2026
					 *
					 * Does not fill model rows. A null loader stores an empty item.
					 *
					 * @param [in] loader Shared awm.sim_cfg.json loader. May be null.
					 */
					void UpdateData(QSharedPointer<AL_Sim::Config::Loader::Base> loader);

					/*!
					 * Testbench config item owned by this model.
					 * Added: 16.11.2026
					 *
					 * @return Shared item. Empty until UpdateData receives a loader.
					 */
					QSharedPointer<AL_Sim::Config::Item::TestBench> GetSimConfigTestBench() const;

				private:
					//! Config item from test_bench. Empty until UpdateData. Added: 16.11.2026
					QSharedPointer<AL_Sim::Config::Item::TestBench> _SimConfigTestBench;
				};

			} // end of 'namespace Simulation'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'
