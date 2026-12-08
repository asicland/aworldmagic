#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Sim/Header.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			namespace Simulation
			{
				class Regression : public QAbstractItemModel
				{
					Q_OBJECT

				public:
					/*!
					 * Create an empty regression model that owns one config item.
					 * Added: 18.11.2026
					 *
					 * @param [in] parent QObject parent. The model does not load rows.
					 */
					explicit Regression(QObject* parent = nullptr);

					~Regression();

					QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
					QModelIndex parent(const QModelIndex& child) const override;
					int rowCount(const QModelIndex& parent = QModelIndex()) const override;
					int columnCount(const QModelIndex& parent = QModelIndex()) const override;
					QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
					QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

					/*!
					 * Store the regression config item from the shared simulation loader.
					 * Added: 18.11.2026
					 *
					 * Does not fill model rows. A null loader stores an empty item.
					 *
					 * @param [in] loader Shared awm.sim_cfg.json loader. May be null.
					 */
					void UpdateData(QSharedPointer<AL_Sim::Config::Loader::Base> loader);

					/*!
					 * Regression config item owned by this model.
					 * Added: 18.11.2026
					 *
					 * @return Shared item. Empty until UpdateData receives a loader.
					 */
					QSharedPointer<AL_Sim::Config::Item::Regression> GetSimConfigRegression() const;

				private:
					//! Config item from regression. Empty until UpdateData. Added: 18.11.2026
					QSharedPointer<AL_Sim::Config::Item::Regression> _SimConfigRegression;
				};

			} // end of 'namespace Simulation'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'
