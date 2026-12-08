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
				// Changed: 23.11.2026 — Renamed from RemoteServer. Owns the one Item::ToolServer.
				class ToolServer : public QAbstractItemModel
				{
					Q_OBJECT

				public:
					/*!
					 * Create an empty tool-server model that owns one config item.
					 * Added: 23.11.2026
					 * Changed: 23.11.2026 — Renamed from RemoteServer.
					 *
					 * @param [in] parent QObject parent. The model does not load rows.
					 */
					explicit ToolServer(QObject* parent = nullptr);

					~ToolServer();

					QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
					QModelIndex parent(const QModelIndex& child) const override;
					int rowCount(const QModelIndex& parent = QModelIndex()) const override;
					int columnCount(const QModelIndex& parent = QModelIndex()) const override;
					QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
					QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

					// Changed: 23.11.2026 — Stores Item::ToolServer. A null loader keeps remote true.
					/*!
					 * Store the tool-server config item from the shared simulation loader.
					 * Added: 23.11.2026
					 *
					 * Does not fill model rows. A null loader stores a default item.
					 * remote is true when tool-server.remote is absent.
					 *
					 * @param [in] loader Shared awm.sim_cfg.json loader. May be null.
					 */
					void UpdateData(QSharedPointer<AL_Sim::Config::Loader::Base> loader);

					// Changed: 23.11.2026 — Returns Item::ToolServer. Renamed from GetSimConfigRemoteServer().
					/*!
					 * Tool-server config item owned by this model.
					 * Added: 23.11.2026
					 *
					 * @return Shared item. remote stays true until UpdateData receives a loader.
					 */
					QSharedPointer<AL_Sim::Config::Item::ToolServer> GetSimConfigToolServer() const;

				private:
					// Changed: 23.11.2026 — Renamed from _SimConfigRemoteServer. Holds Item::ToolServer.
					//! Config item from tool-server. remote is true until UpdateData. Added: 23.11.2026
					QSharedPointer<AL_Sim::Config::Item::ToolServer> _SimConfigToolServer;
				};

			} // end of 'namespace Simulation'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'
