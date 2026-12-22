#pragma once

#include <AL_Comm/Props/Project/Default_awm.h>
#include <AL_Comm/Props/Project/Default_design.h>
#include <AL_Comm/Props/Project/Default_doc.h>
#include <AL_Comm/Props/Project/Default_impl.h>
#include <AL_Comm/Props/Project/Default_sim.h>
#include <AL_Comm/Props/Project/Default_tool.h>
#include <AL_Comm/Props/Project/Default_flow.h>

namespace AL_Sim
{
	namespace Config
	{
		namespace Item
		{
			// Changed: 30.11.2026 — Address, port, and project root come from
			// tool_server.remote.<userid> when that object exists, otherwise from
			// tool_server.remote.default. The userid is AwmConst::GetUserID().
			// Changed: 28.11.2026 — WSL Project_Default* uses the local directory as /mnt/<drive>/...
			// Changed: 27.11.2026 — tool_server.type is Remote, WSL, Local_Win, or Local_Linux.
			// A missing or unknown type stays Remote. local becomes Local_Win or Local_Linux
			// from the OS that loaded the JSON. Address, port, and project root come from
			// tool_server.remote. IsRemote() is true only for Remote.
			// Changed: 27.11.2026 — Also stores tool_server.remote_server_prject_root_path.
			// A missing or non-string value stays empty.
			// Changed: 27.11.2026 — Also stores tool_server.remote_server_addr and
			// remote_server_port_number. A missing value uses the soc_awm host.
			// Changed: 23.11.2026 — Renamed from RemoteServer. Stores tool-server.remote.
			// DefaultRemote is true on Windows and on Linux. A missing or non-bool stays true.
			// GetOS() is Linux when remote is true, and the running app OS when remote is false.
			// Changed: 23.11.2026 — Linux is always disabled. Windows reads only
			// remote-server.disabled-win. A missing or non-bool value stays false.
			// Changed: 23.11.2026 — Read disabled, then disabled-win or disabled-linux
			// when disabled is absent. Note keys are not stored.
			/*!
			 * tool_server.type and the remote TCP endpoint of that tool server.
			 * Added: 23.11.2026
			 *
			 * type defaults to Remote. A missing object, a missing key, or an unknown
			 * string stays Remote. JSON local is stored as Local_Win or Local_Linux
			 * by the loader. GetType() returns that stored type. ShellOs() is Windows
			 * only for Local_Win. IsRemote() is true only for Remote.
			 * WSL project trees use the local directory rewritten as /mnt/<drive>/...
			 * The stored address, port, and project root come from
			 * tool_server.remote.<userid>, or from tool_server.remote.default when
			 * that userid is absent. A missing value stays empty for the project root.
			 */
			class AL_SIM_EXPORT ToolServer
			{
			public:
				/*!
				 * Kind of tool server loaded from tool_server.type.
				 * Added: 27.11.2026
				 *
				 * JSON remote, wsl, and local map to these values. local is resolved
				 * to Local_Win or Local_Linux before it is stored.
				 */
				enum class EType
				{
					Remote,
					WSL,
					Local_Win,
					Local_Linux
				};

				//! Omitted tool_server.type. Added: 27.11.2026
				static constexpr EType DefaultType = EType::Remote;

				// Changed: 27.11.2026 — Kept for bool callers such as AwmSocket. The stored default is DefaultType.
				// Changed: 23.11.2026 — Replaces DefaultDisabled. Omitted tool-server.remote is true on every OS.
				// Changed: 23.11.2026 — Used when remote-server.disabled-win is absent or not a bool.
				// Changed: 23.11.2026 — Used when disabled and disabled-win are both absent or not bools.
				//! Omitted tool-server.remote. Added: 23.11.2026
				static constexpr bool DefaultRemote = true;

				// Changed: 27.11.2026 — First argument is EType. Linux no longer forces a local type.
				// Changed: 27.11.2026 — Also stores remote_server_prject_root_path. Empty when the key is absent.
				// Changed: 27.11.2026 — Also stores remote_server_addr and remote_server_port_number.
				// Changed: 23.11.2026 — Stores tool-server.remote. The default is true on every OS.
				// Changed: 23.11.2026 — Linux callers pass true. Windows passes disabled-win, or false when that key is absent or not a bool.
				/*!
				 * Store tool_server.type, the remote TCP endpoint, and the remote project root.
				 * Added: 23.11.2026
				 *
				 * @param [in] type tool_server.type. The default is Remote when the key is absent or unknown.
				 * @param [in] remoteServerAddr tool_server.remote.server_addr.
				 * @param [in] remoteServerPortNumber tool_server.remote.server_port_number.
				 * @param [in] remoteServerProjectRootPath tool_server.remote.server_prject_root_path. Empty when absent.
				 */
				ToolServer(
					EType type,
					const QString& remoteServerAddr,
					int remoteServerPortNumber,
					const QString& remoteServerProjectRootPath);

				// Changed: 27.11.2026 — Default type is Remote. Address and port stay the soc_awm host.
				// Changed: 27.11.2026 — Project root stays empty. This constructor does not reset project properties.
				// Changed: 27.11.2026 — Address and port come from the soc_awm AwmConst getters.
				/*!
				 * Store tool_server.type. Address and port are the soc_awm host. Project root stays empty.
				 * Added: 23.11.2026
				 *
				 * @param [in] type tool_server.type. The default is Remote when the key is absent or unknown.
				 */
				explicit ToolServer(EType type = DefaultType);

				// Changed: 27.11.2026 — True only when the stored type is Remote.
				// Changed: 23.11.2026 — Renamed from IsDisabled(). True means the tool server is remote.
				/*!
				 * Whether tool_server.type is Remote.
				 * Added: 23.11.2026
				 *
				 * True selects a real socket. False selects a virtual socket.
				 * WSL, Local_Win, and Local_Linux are not remote.
				 *
				 * @return True only for EType::Remote.
				 */
				bool IsRemote() const;

				// Changed: 27.11.2026 — Renamed from ServerAddr(). Reads tool_server.remote.server_addr.
				/*!
				 * TCP address used to connect to the remote tool server.
				 * Added: 27.11.2026
				 *
				 * Loaded from tool_server.remote.server_addr. A missing value is the soc_awm address.
				 *
				 * @return Stored remote server address.
				 */
				const QString& RemoteServerAddr() const;

				// Changed: 27.11.2026 — Renamed from ServerPortNum(). Reads tool_server.remote.server_port_number.
				/*!
				 * TCP port used to connect to the remote tool server.
				 * Added: 27.11.2026
				 *
				 * Loaded from tool_server.remote.server_port_number. A missing value is the soc_awm port.
				 *
				 * @return Stored remote server port.
				 */
				int RemoteServerPortNum() const;

				// Changed: 27.11.2026 — Loaded from tool_server.remote.server_prject_root_path.
				/*!
				 * Remote project root loaded from tool_server.remote.server_prject_root_path.
				 * Added: 27.11.2026
				 *
				 * A missing or non-string value is empty. The caller then keeps REMOTE_PROJECT_ROOT_PATH.
				 *
				 * @return Stored remote project root. Empty when the key was absent.
				 */
				const QString& RemoteProjectRootPath() const;

				// Changed: 27.11.2026 — Replaces GetOS(). Returns the stored tool_server.type.
				/*!
				 * Type of this tool server.
				 * Added: 27.11.2026
				 *
				 * The loader stores Remote, WSL, Local_Win, or Local_Linux.
				 * JSON local is already resolved to Local_Win or Local_Linux.
				 *
				 * @return Stored tool_server.type. Remote when the key was absent or unknown.
				 */
				EType GetType() const;

				/*!
				 * Shell OS used to build export and script text.
				 * Added: 27.11.2026
				 *
				 * Local_Win is Windows. Remote, WSL, and Local_Linux are Linux.
				 *
				 * @return EOS::Windows for Local_Win. EOS::Linux for every other type.
				 */
				EOS ShellOs() const;

				// Changed: 28.11.2026 — WSL returns the local root rewritten as /mnt/<drive>/...
				// Changed: 27.11.2026 — Remote type returns the remote project root. Every other type returns the local root.
				/*!
				 * Project root selected by tool_server.type.
				 * Added: 23.11.2026
				 *
				 * Remote returns AwmProperties::RemoteProject_Default().
				 * WSL returns that local root with a drive path rewritten as /mnt/<drive>/...
				 * An empty local directory stays the local object.
				 * Local_Win and Local_Linux return AwmProperties::Project_Default().
				 *
				 * @return Selected project root. Empty when AwmProperties is not created.
				 */
				QSharedPointer<AL_Comm::Props::Project::Default const> Project_Default() const;

				// Changed: 28.11.2026 — WSL returns the local awm root rewritten as /mnt/<drive>/...
				// Changed: 27.11.2026 — Remote type returns the remote awm root. Every other type returns the local root.
				/*!
				 * Awm root selected by tool_server.type.
				 * Added: 23.11.2026
				 *
				 * Remote returns AwmProperties::RemoteProject_Default_awm().
				 * WSL returns that local root with a drive path rewritten as /mnt/<drive>/...
				 * An empty local directory stays the local object.
				 * Local_Win and Local_Linux return AwmProperties::Project_Default_awm().
				 *
				 * @return Selected awm root. Empty when AwmProperties is not created.
				 */
				QSharedPointer<AL_Comm::Props::Project::Default_awm const> Project_Default_awm() const;

				// Changed: 28.11.2026 — WSL returns the local design root rewritten as /mnt/<drive>/...
				// Changed: 27.11.2026 — Remote type returns the remote design root. Every other type returns the local root.
				/*!
				 * Design root selected by tool_server.type.
				 * Added: 23.11.2026
				 *
				 * Remote returns AwmProperties::RemoteProject_Default_design().
				 * WSL returns that local root with a drive path rewritten as /mnt/<drive>/...
				 * An empty local directory stays the local object.
				 * Local_Win and Local_Linux return AwmProperties::Project_Default_design().
				 *
				 * @return Selected design root. Empty when AwmProperties is not created.
				 */
				QSharedPointer<AL_Comm::Props::Project::Default_design const> Project_Default_design() const;

				// Changed: 28.11.2026 — WSL returns the local sim root rewritten as /mnt/<drive>/...
				// Changed: 27.11.2026 — Remote type returns the remote sim root. Every other type returns the local root.
				/*!
				 * Sim root selected by tool_server.type.
				 * Added: 23.11.2026
				 *
				 * Remote returns AwmProperties::RemoteProject_Default_sim().
				 * WSL returns that local root with a drive path rewritten as /mnt/<drive>/...
				 * An empty local directory stays the local object.
				 * Local_Win and Local_Linux return AwmProperties::Project_Default_sim().
				 *
				 * @return Selected sim root. Empty when AwmProperties is not created.
				 */
				QSharedPointer<AL_Comm::Props::Project::Default_sim const> Project_Default_sim() const;

				// Changed: 28.11.2026 — WSL returns the local impl root rewritten as /mnt/<drive>/...
				// Changed: 27.11.2026 — Remote type returns the remote impl root. Every other type returns the local root.
				/*!
				 * Impl root selected by tool_server.type.
				 * Added: 23.11.2026
				 *
				 * Remote returns AwmProperties::RemoteProject_Default_impl().
				 * WSL returns that local root with a drive path rewritten as /mnt/<drive>/...
				 * An empty local directory stays the local object.
				 * Local_Win and Local_Linux return AwmProperties::Project_Default_impl().
				 *
				 * @return Selected impl root. Empty when AwmProperties is not created.
				 */
				QSharedPointer<AL_Comm::Props::Project::Default_impl const> Project_Default_impl() const;

				// Changed: 28.11.2026 — WSL returns the local tool root rewritten as /mnt/<drive>/...
				// Changed: 27.11.2026 — Remote type returns the remote tool root. Every other type returns the local root.
				/*!
				 * Tool root selected by tool_server.type.
				 * Added: 23.11.2026
				 *
				 * Remote returns AwmProperties::RemoteProject_Default_tool().
				 * WSL returns that local root with a drive path rewritten as /mnt/<drive>/...
				 * An empty local directory stays the local object.
				 * Local_Win and Local_Linux return AwmProperties::Project_Default_tool().
				 *
				 * @return Selected tool root. Empty when AwmProperties is not created.
				 */
				QSharedPointer<AL_Comm::Props::Project::Default_tool const> Project_Default_tool() const;

				/*!
				 * Flow root selected by tool_server.type.
				 * Added: 14.12.2026
				 *
				 * Remote returns AwmProperties::RemoteProject_Default_flow().
				 * WSL returns that local root with a drive path rewritten as /mnt/<drive>/...
				 * An empty local directory stays the local object.
				 * Local_Win and Local_Linux return AwmProperties::Project_Default_flow().
				 *
				 * @return Selected flow root. Empty when AwmProperties is not created.
				 */
				QSharedPointer<AL_Comm::Props::Project::Default_flow const> Project_Default_flow() const;

				// Changed: 28.11.2026 — WSL returns the local doc root rewritten as /mnt/<drive>/...
				// Changed: 27.11.2026 — Remote type returns the remote doc root. Every other type returns the local root.
				/*!
				 * Doc root selected by tool_server.type.
				 * Added: 23.11.2026
				 *
				 * Remote returns AwmProperties::RemoteProject_Default_doc().
				 * WSL returns that local root with a drive path rewritten as /mnt/<drive>/...
				 * An empty local directory stays the local object.
				 * Local_Win and Local_Linux return AwmProperties::Project_Default_doc().
				 *
				 * @return Selected doc root. Empty when AwmProperties is not created.
				 */
				QSharedPointer<AL_Comm::Props::Project::Default_doc const> Project_Default_doc() const;

			private:
				/*!
				 * Rebuild the WSL project tree when the local project directory changed.
				 * Added: 28.11.2026
				 *
				 * localProject->Dir() is converted to /mnt/<drive>/... and stored as the
				 * root of a local-role subtree. An empty directory does not rebuild.
				 *
				 * @param [in] localProject Local project root. Must be non-null with a non-empty Dir().
				 */
				void EnsureWslProjects(const QSharedPointer<AL_Comm::Props::Project::Default const>& localProject) const;

				// Changed: 27.11.2026 — Replaces _Remote. Holds tool_server.type. Default is Remote.
				//! tool_server.type. Added: 27.11.2026
				EType _Type = DefaultType;

				// Changed: 30.11.2026 — Filled from tool_server.remote.<userid>, or from
				// tool_server.remote.default when that userid object is absent.
				// Changed: 27.11.2026 — Loaded from tool_server.remote.server_addr.
				//! tool_server.remote.server_addr. Added: 27.11.2026
				QString _RemoteServerAddr;

				// Changed: 30.11.2026 — Filled from tool_server.remote.<userid>, or from
				// tool_server.remote.default when that userid object is absent.
				// Changed: 27.11.2026 — Loaded from tool_server.remote.server_port_number.
				//! tool_server.remote.server_port_number. Added: 27.11.2026
				int _RemoteServerPortNumber = 0;

				// Changed: 30.11.2026 — Filled from tool_server.remote.<userid>, or from
				// tool_server.remote.default when that userid object is absent.
				// Changed: 27.11.2026 — Loaded from tool_server.remote.server_prject_root_path.
				//! tool_server.remote.server_prject_root_path. Added: 27.11.2026
				QString _RemoteServerProjectRootPath;

				//! Local Dir() that built the cached WSL tree. Added: 28.11.2026
				mutable QString _WslSourceDir;

				//! WSL project root. Dir() is the local path as /mnt/<drive>/... Added: 28.11.2026
				mutable QSharedPointer<AL_Comm::Props::Project::Default const> _WslProject_Default;

				//! WSL awm root built from _WslProject_Default. Added: 28.11.2026
				mutable QSharedPointer<AL_Comm::Props::Project::Default_awm const> _WslProject_Default_awm;

				//! WSL design root built from _WslProject_Default. Added: 28.11.2026
				mutable QSharedPointer<AL_Comm::Props::Project::Default_design const> _WslProject_Default_design;

				//! WSL sim root built from _WslProject_Default. Added: 28.11.2026
				mutable QSharedPointer<AL_Comm::Props::Project::Default_sim const> _WslProject_Default_sim;

				//! WSL impl root built from _WslProject_Default. Added: 28.11.2026
				mutable QSharedPointer<AL_Comm::Props::Project::Default_impl const> _WslProject_Default_impl;

				//! WSL tool root built from _WslProject_Default. Added: 28.11.2026
				mutable QSharedPointer<AL_Comm::Props::Project::Default_tool const> _WslProject_Default_tool;

				//! WSL flow root built from _WslProject_Default. Added: 14.12.2026
				mutable QSharedPointer<AL_Comm::Props::Project::Default_flow const> _WslProject_Default_flow;

				//! WSL doc root built from _WslProject_Default. Added: 28.11.2026
				mutable QSharedPointer<AL_Comm::Props::Project::Default_doc const> _WslProject_Default_doc;
			};

		}; // end of 'namespace Item'
	}; // end of 'namespace Config'
}; // end of 'namespace AL_Sim'
