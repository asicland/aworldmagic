#include <AL_Sim/BuildOptions.h>

#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Sim/Config/Item/ToolServer.h>

namespace
{
	//-----
	// Function: ToWslMountPath()
	// Date: 28.11.2026
	// Rewrites a Windows drive path as /mnt/<drive>/...
	// c:\a\b and C:/a/b become /mnt/c/a/b. A trailing slash is removed.
	// An empty path stays empty. A path that is not a drive path only
	// changes separators to '/'.
	//-----
	QString ToWslMountPath(const QString& localPath)
	{
		if (localPath.isEmpty())
		{
			return QString();
		}

		QString path = QDir::fromNativeSeparators(localPath);
		while (path.endsWith(QLatin1Char('/')) && path.size() > 1)
		{
			path.chop(1);
		}

		const bool isDrivePath = path.size() >= 2
			&& path.at(0).isLetter()
			&& path.at(1) == QLatin1Char(':');
		if (!isDrivePath)
		{
			return path;
		}

		const QChar drive = path.at(0).toLower();
		QString rest = path.mid(2);
		if (rest == QLatin1String("/"))
		{
			rest.clear();
		}
		if (!rest.isEmpty() && !rest.startsWith(QLatin1Char('/')))
		{
			rest.prepend(QLatin1Char('/'));
		}

		return QStringLiteral("/mnt/") + drive + rest;
	}
}

namespace AL_Sim
{
	namespace Config
	{
		namespace Item
		{
			//-----
			// Function: ToolServer::ToolServer(EType, const QString&, int, const QString&)
			// Changed: 27.11.2026 — Store tool_server.type on Windows and Linux. Linux no longer forces a local type.
			// Changed: 27.11.2026 — Store tool_server.remote_server_prject_root_path. Empty when absent.
			// Changed: 27.11.2026 — Store tool_server.remote_server_addr and remote_server_port_number.
			// Changed: 23.11.2026 — Stores tool-server.remote. The default is true on every OS.
			// Changed: 23.11.2026 — Linux stores true. Windows stores disabled-win, or false
			// when that key is absent or not a bool.
			// Date: 23.11.2026
			// Stores tool_server.type. Address, port, and project root are stored on both OS.
			//-----
			ToolServer::ToolServer(
				EType type,
				const QString& remoteServerAddr,
				int remoteServerPortNumber,
				const QString& remoteServerProjectRootPath)
				: _Type(type)
				, _RemoteServerAddr(remoteServerAddr)
				, _RemoteServerPortNumber(remoteServerPortNumber)
				, _RemoteServerProjectRootPath(remoteServerProjectRootPath)
			{
			}

			//-----
			// Function: ToolServer::ToolServer(EType)
			// Changed: 27.11.2026 — Default type is Remote. Address and port stay the soc_awm host.
			// Changed: 27.11.2026 — Project root stays empty. This constructor does not reset project properties.
			// Date: 27.11.2026
			// Address and port are the soc_awm host when the JSON endpoint is not supplied.
			//-----
			ToolServer::ToolServer(EType type)
				: ToolServer(
					type,
					AwmConst::Inst()->GetRemoveServerAddr_soc_awm(),
					AwmConst::Inst()->GetRemoveServerPort_soc_awm(),
					QString())
			{
			}

			//-----
			// Function: ToolServer::IsRemote()
			// Changed: 27.11.2026 — True only when the stored type is Remote.
			// Changed: 23.11.2026 — Renamed from IsDisabled(). Returns tool-server.remote.
			// Date: 23.11.2026
			// Returns true only for EType::Remote.
			//-----
			bool ToolServer::IsRemote() const
			{
				return _Type == EType::Remote;
			}

			//-----
			// Function: ToolServer::RemoteServerAddr()
			// Changed: 27.11.2026 — Renamed from ServerAddr(). Returns tool_server.remote.server_addr.
			// Date: 27.11.2026
			// Returns tool_server.remote.server_addr, or the soc_awm address when that key was absent.
			//-----
			const QString& ToolServer::RemoteServerAddr() const
			{
				return _RemoteServerAddr;
			}

			//-----
			// Function: ToolServer::RemoteServerPortNum()
			// Changed: 27.11.2026 — Renamed from ServerPortNum(). Returns tool_server.remote.server_port_number.
			// Date: 27.11.2026
			// Returns tool_server.remote.server_port_number, or the soc_awm port when that key was absent.
			//-----
			int ToolServer::RemoteServerPortNum() const
			{
				return _RemoteServerPortNumber;
			}

			//-----
			// Function: ToolServer::RemoteProjectRootPath()
			// Changed: 27.11.2026 — Returns tool_server.remote.server_prject_root_path.
			// Date: 27.11.2026
			// Returns tool_server.remote.server_prject_root_path. Empty when that key was absent.
			//-----
			const QString& ToolServer::RemoteProjectRootPath() const
			{
				return _RemoteServerProjectRootPath;
			}

			//-----
			// Function: ToolServer::GetType()
			// Date: 27.11.2026
			// Returns the stored tool_server.type. Remote when the JSON key was absent or unknown.
			//-----
			ToolServer::EType ToolServer::GetType() const
			{
				return _Type;
			}

			//-----
			// Function: ToolServer::ShellOs()
			// Date: 27.11.2026
			// Local_Win uses the Windows shell. Remote, WSL, and Local_Linux use the Linux shell.
			//-----
			EOS ToolServer::ShellOs() const
			{
				if (_Type == EType::Local_Win)
				{
					return EOS::Windows;
				}
				else
				{
					return EOS::Linux;
				}
			}

			//-----
			// Function: ToolServer::EnsureWslProjects()
			// Date: 28.11.2026
			// Rebuilds the WSL subtree when the local directory changed.
			// The root Dir() is /mnt/<drive>/... Child objects use the local role.
			//-----
			void ToolServer::EnsureWslProjects(const QSharedPointer<AL_Comm::Props::Project::Default const>& localProject) const
			{
				if (localProject.isNull() || localProject->Dir().isEmpty())
				{
					return;
				}

				if (_WslSourceDir == localProject->Dir() && !_WslProject_Default.isNull())
				{
					return;
				}

				const QString wslDir = ToWslMountPath(localProject->Dir());
				_WslProject_Default = QSharedPointer<AL_Comm::Props::Project::Default const>(
					new AL_Comm::Props::Project::Default(*localProject, wslDir));
				_WslProject_Default_awm = QSharedPointer<AL_Comm::Props::Project::Default_awm const>(
					new AL_Comm::Props::Project::Default_awm(_WslProject_Default, false));
				_WslProject_Default_design = QSharedPointer<AL_Comm::Props::Project::Default_design const>(
					new AL_Comm::Props::Project::Default_design(_WslProject_Default));
				_WslProject_Default_sim = QSharedPointer<AL_Comm::Props::Project::Default_sim const>(
					new AL_Comm::Props::Project::Default_sim(_WslProject_Default));
				_WslProject_Default_impl = QSharedPointer<AL_Comm::Props::Project::Default_impl const>(
					new AL_Comm::Props::Project::Default_impl(_WslProject_Default));
				_WslProject_Default_tool = QSharedPointer<AL_Comm::Props::Project::Default_tool const>(
					new AL_Comm::Props::Project::Default_tool(_WslProject_Default));
				// Added: 14.12.2026 — WSL flow root follows the rewritten project directory.
				_WslProject_Default_flow = QSharedPointer<AL_Comm::Props::Project::Default_flow const>(
					new AL_Comm::Props::Project::Default_flow(_WslProject_Default));
				_WslProject_Default_doc = QSharedPointer<AL_Comm::Props::Project::Default_doc const>(
					new AL_Comm::Props::Project::Default_doc(_WslProject_Default));
				_WslSourceDir = localProject->Dir();
			}

			//-----
			// Function: ToolServer::Project_Default()
			// Changed: 28.11.2026 — WSL returns the local root rewritten as /mnt/<drive>/...
			// Changed: 27.11.2026 — Remote type selects the remote project root. Every other type selects the local root.
			// Date: 23.11.2026
			// Remote true is the remote project root. Remote false is the local project root.
			//-----
			QSharedPointer<AL_Comm::Props::Project::Default const> ToolServer::Project_Default() const
			{
				AwmProperties* props = AwmProperties::Inst();
				if (props == nullptr)
				{
					return {};
				}

				const QSharedPointer<AL_Comm::Props::Project::Default const> localProject = props->Project_Default();
				// Changed: 28.11.2026 — WSL uses /mnt/<drive>/... An empty local directory stays local.
				if (_Type == EType::Remote)
				{
					return props->RemoteProject_Default();
				}
				else if (_Type == EType::WSL)
				{
					if (localProject.isNull() || localProject->Dir().isEmpty())
					{
						return localProject;
					}

					EnsureWslProjects(localProject);
					return _WslProject_Default;
				}
				else
				{
					return localProject;
				}
			}

			//-----
			// Function: ToolServer::Project_Default_awm()
			// Changed: 28.11.2026 — WSL returns the local awm root rewritten as /mnt/<drive>/...
			// Changed: 27.11.2026 — Remote type selects the remote awm root. Every other type selects the local root.
			// Date: 23.11.2026
			// Remote true is the remote awm root. Remote false is the local awm root.
			//-----
			QSharedPointer<AL_Comm::Props::Project::Default_awm const> ToolServer::Project_Default_awm() const
			{
				AwmProperties* props = AwmProperties::Inst();
				if (props == nullptr)
				{
					return {};
				}

				const QSharedPointer<AL_Comm::Props::Project::Default const> localProject = props->Project_Default();
				// Changed: 28.11.2026 — WSL uses /mnt/<drive>/... An empty local directory stays local.
				if (_Type == EType::Remote)
				{
					return props->RemoteProject_Default_awm();
				}
				else if (_Type == EType::WSL)
				{
					if (localProject.isNull() || localProject->Dir().isEmpty())
					{
						return props->Project_Default_awm();
					}

					EnsureWslProjects(localProject);
					return _WslProject_Default_awm;
				}
				else
				{
					return props->Project_Default_awm();
				}
			}

			//-----
			// Function: ToolServer::Project_Default_design()
			// Changed: 28.11.2026 — WSL returns the local design root rewritten as /mnt/<drive>/...
			// Changed: 27.11.2026 — Remote type selects the remote design root. Every other type selects the local root.
			// Date: 23.11.2026
			// Remote true is the remote design root. Remote false is the local design root.
			//-----
			QSharedPointer<AL_Comm::Props::Project::Default_design const> ToolServer::Project_Default_design() const
			{
				AwmProperties* props = AwmProperties::Inst();
				if (props == nullptr)
				{
					return {};
				}

				const QSharedPointer<AL_Comm::Props::Project::Default const> localProject = props->Project_Default();
				// Changed: 28.11.2026 — WSL uses /mnt/<drive>/... An empty local directory stays local.
				if (_Type == EType::Remote)
				{
					return props->RemoteProject_Default_design();
				}
				else if (_Type == EType::WSL)
				{
					if (localProject.isNull() || localProject->Dir().isEmpty())
					{
						return props->Project_Default_design();
					}

					EnsureWslProjects(localProject);
					return _WslProject_Default_design;
				}
				else
				{
					return props->Project_Default_design();
				}
			}

			//-----
			// Function: ToolServer::Project_Default_sim()
			// Changed: 28.11.2026 — WSL returns the local sim root rewritten as /mnt/<drive>/...
			// Changed: 27.11.2026 — Remote type selects the remote sim root. Every other type selects the local root.
			// Date: 23.11.2026
			// Remote true is the remote sim root. Remote false is the local sim root.
			//-----
			QSharedPointer<AL_Comm::Props::Project::Default_sim const> ToolServer::Project_Default_sim() const
			{
				AwmProperties* props = AwmProperties::Inst();
				if (props == nullptr)
				{
					return {};
				}

				const QSharedPointer<AL_Comm::Props::Project::Default const> localProject = props->Project_Default();
				// Changed: 28.11.2026 — WSL uses /mnt/<drive>/... An empty local directory stays local.
				if (_Type == EType::Remote)
				{
					return props->RemoteProject_Default_sim();
				}
				else if (_Type == EType::WSL)
				{
					if (localProject.isNull() || localProject->Dir().isEmpty())
					{
						return props->Project_Default_sim();
					}

					EnsureWslProjects(localProject);
					return _WslProject_Default_sim;
				}
				else
				{
					return props->Project_Default_sim();
				}
			}

			//-----
			// Function: ToolServer::Project_Default_impl()
			// Changed: 28.11.2026 — WSL returns the local impl root rewritten as /mnt/<drive>/...
			// Changed: 27.11.2026 — Remote type selects the remote impl root. Every other type selects the local root.
			// Date: 23.11.2026
			// Remote true is the remote impl root. Remote false is the local impl root.
			//-----
			QSharedPointer<AL_Comm::Props::Project::Default_impl const> ToolServer::Project_Default_impl() const
			{
				AwmProperties* props = AwmProperties::Inst();
				if (props == nullptr)
				{
					return {};
				}

				const QSharedPointer<AL_Comm::Props::Project::Default const> localProject = props->Project_Default();
				// Changed: 28.11.2026 — WSL uses /mnt/<drive>/... An empty local directory stays local.
				if (_Type == EType::Remote)
				{
					return props->RemoteProject_Default_impl();
				}
				else if (_Type == EType::WSL)
				{
					if (localProject.isNull() || localProject->Dir().isEmpty())
					{
						return props->Project_Default_impl();
					}

					EnsureWslProjects(localProject);
					return _WslProject_Default_impl;
				}
				else
				{
					return props->Project_Default_impl();
				}
			}

			//-----
			// Function: ToolServer::Project_Default_tool()
			// Changed: 28.11.2026 — WSL returns the local tool root rewritten as /mnt/<drive>/...
			// Changed: 27.11.2026 — Remote type selects the remote tool root. Every other type selects the local root.
			// Date: 23.11.2026
			// Remote true is the remote tool root. Remote false is the local tool root.
			//-----
			QSharedPointer<AL_Comm::Props::Project::Default_tool const> ToolServer::Project_Default_tool() const
			{
				AwmProperties* props = AwmProperties::Inst();
				if (props == nullptr)
				{
					return {};
				}

				const QSharedPointer<AL_Comm::Props::Project::Default const> localProject = props->Project_Default();
				// Changed: 28.11.2026 — WSL uses /mnt/<drive>/... An empty local directory stays local.
				if (_Type == EType::Remote)
				{
					return props->RemoteProject_Default_tool();
				}
				else if (_Type == EType::WSL)
				{
					if (localProject.isNull() || localProject->Dir().isEmpty())
					{
						return props->Project_Default_tool();
					}

					EnsureWslProjects(localProject);
					return _WslProject_Default_tool;
				}
				else
				{
					return props->Project_Default_tool();
				}
			}

			//-----
			// Function: ToolServer::Project_Default_flow()
			// Date: 14.12.2026
			// Remote true is the remote flow root. Remote false is the local flow root.
			//-----
			QSharedPointer<AL_Comm::Props::Project::Default_flow const> ToolServer::Project_Default_flow() const
			{
				AwmProperties* props = AwmProperties::Inst();
				if (props == nullptr)
				{
					return {};
				}

				const QSharedPointer<AL_Comm::Props::Project::Default const> localProject = props->Project_Default();
				if (_Type == EType::Remote)
				{
					return props->RemoteProject_Default_flow();
				}
				else if (_Type == EType::WSL)
				{
					if (localProject.isNull() || localProject->Dir().isEmpty())
					{
						return props->Project_Default_flow();
					}

					EnsureWslProjects(localProject);
					return _WslProject_Default_flow;
				}
				else
				{
					return props->Project_Default_flow();
				}
			}

			//-----
			// Function: ToolServer::Project_Default_doc()
			// Changed: 28.11.2026 — WSL returns the local doc root rewritten as /mnt/<drive>/...
			// Changed: 27.11.2026 — Remote type selects the remote doc root. Every other type selects the local root.
			// Date: 23.11.2026
			// Remote true is the remote doc root. Remote false is the local doc root.
			//-----
			QSharedPointer<AL_Comm::Props::Project::Default_doc const> ToolServer::Project_Default_doc() const
			{
				AwmProperties* props = AwmProperties::Inst();
				if (props == nullptr)
				{
					return {};
				}

				const QSharedPointer<AL_Comm::Props::Project::Default const> localProject = props->Project_Default();
				// Changed: 28.11.2026 — WSL uses /mnt/<drive>/... An empty local directory stays local.
				if (_Type == EType::Remote)
				{
					return props->RemoteProject_Default_doc();
				}
				else if (_Type == EType::WSL)
				{
					if (localProject.isNull() || localProject->Dir().isEmpty())
					{
						return props->Project_Default_doc();
					}

					EnsureWslProjects(localProject);
					return _WslProject_Default_doc;
				}
				else
				{
					return props->Project_Default_doc();
				}
			}

		}; // end of 'namespace Item'
	}; // end of 'namespace Config'
}; // end of 'namespace AL_Sim'
