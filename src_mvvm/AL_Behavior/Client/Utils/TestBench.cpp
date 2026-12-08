#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Behavior/Factory.h>

#include "TestBench.h"

namespace
{
    namespace Local
    {
        //-----
        // Function: Local::ShellSingleQuote()
        // Date: 19.11.2026
        // Wraps a remote path in single quotes for the server shell.
        //-----
        QString ShellSingleQuote(const QString& path)
        {
            QString quoted = path;
            quoted.replace(QLatin1Char('\''), QStringLiteral("'\\''"));
            return QStringLiteral("'") + quoted + QStringLiteral("'");
        }

        //-----
        // Function: Local::ServerAddr()
        // Changed: 27.11.2026 — Calls ToolServer::RemoteServerAddr().
        // Date: 27.11.2026
        // Uses the loaded tool server. A null item uses the soc_awm address.
        //-----
        QString ServerAddr(const QSharedPointer<AL_Sim::Config::Item::ToolServer>& toolServer)
        {
            if (toolServer.isNull())
            {
                return AwmConst::Inst()->GetRemoveServerAddr_soc_awm();
            }
            else
            {
                return toolServer->RemoteServerAddr();
            }
        }

        //-----
        // Function: Local::ServerPortNum()
        // Changed: 27.11.2026 — Calls ToolServer::RemoteServerPortNum().
        // Date: 27.11.2026
        // Uses the loaded tool server. A null item uses the soc_awm port.
        //-----
        int ServerPortNum(const QSharedPointer<AL_Sim::Config::Item::ToolServer>& toolServer)
        {
            if (toolServer.isNull())
            {
                return AwmConst::Inst()->GetRemoveServerPort_soc_awm();
            }
            else
            {
                return toolServer->RemoteServerPortNum();
            }
        }

        //-----
        // Function: Local::TbNamePattern()
        // Changed: 19.11.2026 — ${AWM_TIME_HHmmss} matches six digits. ss is the two-digit second.
        // Date: 19.11.2026
        // Turns the raw test_bench.tb_name template into a full-string match.
        // Date and time tokens are four digits. Other ${...} tokens match any text.
        //-----
        QRegularExpression TbNamePattern(const QString& nameContext)
        {
            QString pattern = QStringLiteral("^");
            int index = 0;
            while (index < nameContext.size())
            {
                if (nameContext.mid(index).startsWith(QStringLiteral("${")))
                {
                    const int end = nameContext.indexOf(QLatin1Char('}'), index);
                    if (end < 0)
                    {
                        pattern += QRegularExpression::escape(nameContext.mid(index));
                        break;
                    }

                    const QString token = nameContext.mid(index, end - index + 1);
                    // Changed: 19.11.2026 — Six digits for ${AWM_TIME_HHmmss}. Four-digit tokens stay below.
                    if (token == QStringLiteral("${AWM_TIME_HHmmss}"))
                    {
                        pattern += QStringLiteral("[0-9]{6}");
                    }
                    else if (token == QStringLiteral("${AWM_DATE_MMDD}")
                        || token == QStringLiteral("${AWM_TIME_HHmm}"))
                    {
                        pattern += QStringLiteral("[0-9]{4}");
                    }
                    else
                    {
                        pattern += QStringLiteral(".+");
                    }
                    index = end + 1;
                }
                else
                {
                    const int next = nameContext.indexOf(QStringLiteral("${"), index);
                    const QString literal = (next < 0)
                        ? nameContext.mid(index)
                        : nameContext.mid(index, next - index);
                    pattern += QRegularExpression::escape(literal);
                    if (next < 0)
                    {
                        break;
                    }
                    index = next;
                }
            }

            pattern += QStringLiteral("$");
            return QRegularExpression(pattern);
        }

        //-----
        // Function: Local::LogDeleteResult()
        // Date: 20.11.2026
        // Writes a Make TestBench log line for remote test-bench delete.
        //-----
        void LogDeleteResult(ELogType logType, const QString& message)
        {
            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::Simulation_MakeTestBench,
                logType,
                message);
        }
    }
}

namespace AL_Behavior
{
    namespace Client
    {
        namespace Utils
        {
            //-----
            // Function: TestBench::List()
            // Changed: 27.11.2026 — Connect with the loaded tool-server address and port.
            // Date: 19.11.2026
            // Lists remote child directories whose names match the raw tb_name template.
            // A null item, an unresolved path, or a failed remote command returns an empty list.
            //-----
            QStringList TestBench::List(
                QSharedPointer<AL_Sim::Config::Item::TestBench> configItemTestBench,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
            {
                if (configItemTestBench.isNull())
                {
                    return {};
                }

                const QString remotePath = configItemTestBench->GetTBRemotePath();
                const QString nameContext = configItemTestBench->GetTBNameContext();
                if (remotePath.isEmpty() || nameContext.isEmpty() || remotePath.contains(QStringLiteral("${")))
                {
                    return {};
                }

                const QString cmd = QStringLiteral("find %1 -mindepth 1 -maxdepth 1 -type d -printf '%f\\n'")
                    .arg(Local::ShellSingleQuote(remotePath));
                // Changed: 30.11.2026 — Pass the loaded tool-server item into SendCommand.
                QSharedPointer<AL_Interface::BehaviorClient> behavior = AL_Behavior::Client::Factory::SendCommand(
                    Local::ServerAddr(toolServer),
                    Local::ServerPortNum(toolServer),
                    EWorkType::App,
                    cmd,
                    toolServer);
                if (behavior.isNull() || !behavior->RunSync())
                {
                    return {};
                }

                QStringList remoteNames;
                behavior->ResulutStringList(remoteNames);

                const QRegularExpression namePattern = Local::TbNamePattern(nameContext);
                QStringList matchedNames;
                for (const QString& remoteName : remoteNames)
                {
                    const QString trimmedName = remoteName.trimmed();
                    if (trimmedName.isEmpty())
                    {
                        continue;
                    }
                    if (namePattern.match(trimmedName).hasMatch())
                    {
                        matchedNames.append(trimmedName);
                    }
                }

                return matchedNames;
            }

            //-----
            // Function: TestBench::ListEx1()
            // Changed: 27.11.2026 — Connect with the loaded tool-server address and port.
            // Changed: 21.11.2026 — Discard find stderr. A missing directory returns an empty list.
            // Date: 20.11.2026
            // Lists every immediate child directory under GetTBRemotePath().
            // A null item, an unresolved path, or a failed remote command returns an empty list.
            //-----
            QStringList TestBench::ListEx1(
                QSharedPointer<AL_Sim::Config::Item::TestBench> configItemTestBench,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
            {
                if (configItemTestBench.isNull())
                {
                    return {};
                }

                const QString remotePath = configItemTestBench->GetTBRemotePath();
                if (remotePath.isEmpty() || remotePath.contains(QStringLiteral("${")))
                {
                    return {};
                }

                // Changed: 21.11.2026 — Drop stderr so a missing tb_path is not a directory name.
                // stdout alone is the child names. No children, or no directory, leaves the list empty.
                const QString cmd = QStringLiteral("find %1 -mindepth 1 -maxdepth 1 -type d -printf '%f\\n' 2>/dev/null")
                    .arg(Local::ShellSingleQuote(remotePath));
                // Changed: 30.11.2026 — Pass the loaded tool-server item into SendCommand.
                QSharedPointer<AL_Interface::BehaviorClient> behavior = AL_Behavior::Client::Factory::SendCommand(
                    Local::ServerAddr(toolServer),
                    Local::ServerPortNum(toolServer),
                    EWorkType::App,
                    cmd,
                    toolServer);
                if (behavior.isNull() || !behavior->RunSync())
                {
                    return {};
                }

                QStringList remoteNames;
                behavior->ResulutStringList(remoteNames);

                QStringList directoryNames;
                for (const QString& remoteName : remoteNames)
                {
                    const QString trimmedName = remoteName.trimmed();
                    if (trimmedName.isEmpty())
                    {
                        continue;
                    }
                    directoryNames.append(trimmedName);
                }

                return directoryNames;
            }

            //-----
            // Function: TestBench::Delete()
            // Changed: 27.11.2026 — Connect with the loaded tool-server address and port.
            // Date: 20.11.2026
            // Removes one immediate child directory whose name matches testBenchName.
            // Success and failure are written to the Make TestBench log.
            //-----
            bool TestBench::Delete(
                QSharedPointer<AL_Sim::Config::Item::TestBench> configItemTestBench,
                const QString& testBenchName,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
            {
                if (configItemTestBench.isNull())
                {
                    Local::LogDeleteResult(
                        ELogType::Error,
                        QStringLiteral("Failed to delete remote test bench: test bench config is missing."));
                    return false;
                }

                // Child directory name after trim. Added: 20.11.2026
                const QString name = testBenchName.trimmed();
                if (name.isEmpty())
                {
                    Local::LogDeleteResult(
                        ELogType::Error,
                        QStringLiteral("Failed to delete remote test bench: name is empty."));
                    return false;
                }
                if (name.contains(QLatin1Char('/'))
                    || name.contains(QLatin1Char('\\'))
                    || name.contains(QStringLiteral("..")))
                {
                    Local::LogDeleteResult(
                        ELogType::Error,
                        QStringLiteral("Failed to delete remote test bench: name is not a single directory."));
                    return false;
                }

                const QString remotePath = configItemTestBench->GetTBRemotePath();
                if (remotePath.isEmpty() || remotePath.contains(QStringLiteral("${")))
                {
                    Local::LogDeleteResult(
                        ELogType::Error,
                        QStringLiteral("Failed to delete remote test bench: remote path is not resolved."));
                    return false;
                }

                // Immediate child names. A missing name is a failed delete. Added: 20.11.2026
                const QStringList names = ListEx1(configItemTestBench, toolServer);
                if (!names.contains(name))
                {
                    Local::LogDeleteResult(
                        ELogType::Error,
                        QStringLiteral("Failed to delete remote test bench: %1 was not found.").arg(name));
                    return false;
                }

                // Remote child directory joined under the test-bench parent. Added: 20.11.2026
                QString target = remotePath;
                if (!target.endsWith(QLatin1Char('/')))
                {
                    target += QLatin1Char('/');
                }
                target += name;

                const QString cmd = QStringLiteral("rm -rf %1").arg(Local::ShellSingleQuote(target));
                // Changed: 30.11.2026 — Pass the loaded tool-server item into SendCommand.
                QSharedPointer<AL_Interface::BehaviorClient> behavior = AL_Behavior::Client::Factory::SendCommand(
                    Local::ServerAddr(toolServer),
                    Local::ServerPortNum(toolServer),
                    EWorkType::App,
                    cmd,
                    toolServer);
                if (behavior.isNull() || !behavior->RunSync())
                {
                    Local::LogDeleteResult(
                        ELogType::Error,
                        QStringLiteral("Failed to delete remote test bench: %1").arg(target));
                    return false;
                }

                Local::LogDeleteResult(
                    ELogType::Info,
                    QStringLiteral("Deleted remote test bench: %1").arg(target));
                return true;
            }

        } // end of 'namespace Utils'
    } // end of 'namespace Client'
} // end of 'namespace AL_Behavior'
