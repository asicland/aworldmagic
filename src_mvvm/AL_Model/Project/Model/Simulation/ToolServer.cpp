#include <AL_Model/BuildOptions.h>

#include <AL_Model/Project/Model/Simulation/ToolServer.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			namespace Simulation
			{
				//-----
				// Function: ToolServer::ToolServer()
				// Changed: 27.11.2026 — The default item uses the soc_awm address and port until UpdateData.
				// Changed: 23.11.2026 — Renamed from RemoteServer. Owns a default Item::ToolServer.
				// Changed: 23.11.2026 — Owns a default Item::ToolServer. remote is true.
				// Date: 23.11.2026
				// Creates an empty model and a default tool-server config item.
				// remote is true until UpdateData reads awm.sim_cfg.json.
				//-----
				ToolServer::ToolServer(QObject* parent)
					: QAbstractItemModel(parent)
					, _SimConfigToolServer(new AL_Sim::Config::Item::ToolServer())
				{
				}

				//-----
				// Function: ToolServer::~ToolServer()
				// Changed: 23.11.2026 — Renamed from RemoteServer.
				// Date: 23.11.2026
				// Releases the model. The shared config item stays with its other owners.
				//-----
				ToolServer::~ToolServer()
				{
				}

				//-----
				// Function: ToolServer::index()
				// Changed: 23.11.2026 — Renamed from RemoteServer.
				// Date: 23.11.2026
				// The model has no rows yet, so every index is invalid.
				//-----
				QModelIndex ToolServer::index(int row, int column, const QModelIndex& parent) const
				{
					Q_UNUSED(row)
					Q_UNUSED(column)
					Q_UNUSED(parent)
					return QModelIndex();
				}

				//-----
				// Function: ToolServer::parent()
				// Changed: 23.11.2026 — Renamed from RemoteServer.
				// Date: 23.11.2026
				// The model is flat and empty, so there is no parent.
				//-----
				QModelIndex ToolServer::parent(const QModelIndex& child) const
				{
					Q_UNUSED(child)
					return QModelIndex();
				}

				//-----
				// Function: ToolServer::rowCount()
				// Changed: 23.11.2026 — Renamed from RemoteServer.
				// Date: 23.11.2026
				// Row loading is not implemented yet.
				//-----
				int ToolServer::rowCount(const QModelIndex& parent) const
				{
					Q_UNUSED(parent)
					return 0;
				}

				//-----
				// Function: ToolServer::columnCount()
				// Changed: 23.11.2026 — Renamed from RemoteServer.
				// Date: 23.11.2026
				// Column loading is not implemented yet.
				//-----
				int ToolServer::columnCount(const QModelIndex& parent) const
				{
					Q_UNUSED(parent)
					return 0;
				}

				//-----
				// Function: ToolServer::data()
				// Changed: 23.11.2026 — Renamed from RemoteServer.
				// Date: 23.11.2026
				// There are no cells to display.
				//-----
				QVariant ToolServer::data(const QModelIndex& index, int role) const
				{
					Q_UNUSED(index)
					Q_UNUSED(role)
					return QVariant();
				}

				//-----
				// Function: ToolServer::headerData()
				// Changed: 23.11.2026 — Renamed from RemoteServer.
				// Date: 23.11.2026
				// There are no columns to label.
				//-----
				QVariant ToolServer::headerData(int section, Qt::Orientation orientation, int role) const
				{
					Q_UNUSED(section)
					Q_UNUSED(orientation)
					Q_UNUSED(role)
					return QVariant();
				}

				//-----
				// Function: ToolServer::UpdateData()
				// Changed: 23.11.2026 — Renamed from RemoteServer. Copies Item::ToolServer.
				// Changed: 23.11.2026 — Copies Item::ToolServer. A null loader stores remote true.
				// Date: 23.11.2026
				// Copies tool-server from the shared loader. Does not fill model rows.
				// A null loader stores remote true.
				//-----
				void ToolServer::UpdateData(QSharedPointer<AL_Sim::Config::Loader::Base> loader)
				{
					if (loader.isNull())
					{
						_SimConfigToolServer = QSharedPointer<AL_Sim::Config::Item::ToolServer>(
							new AL_Sim::Config::Item::ToolServer());
						return;
					}

					_SimConfigToolServer = QSharedPointer<AL_Sim::Config::Item::ToolServer>(
						new AL_Sim::Config::Item::ToolServer(loader->GetToolServer()));
				}

				//-----
				// Function: ToolServer::GetSimConfigToolServer()
				// Changed: 23.11.2026 — Renamed from RemoteServer. Returns Item::ToolServer.
				// Changed: 23.11.2026 — Renamed from GetSimConfigRemoteServer(). Returns Item::ToolServer.
				// Date: 23.11.2026
				// Returns the tool-server config item owned by this model.
				//-----
				QSharedPointer<AL_Sim::Config::Item::ToolServer> ToolServer::GetSimConfigToolServer() const
				{
					return _SimConfigToolServer;
				}

			} // end of 'namespace Simulation'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'
