#pragma once

#include <AL_Sim/Header.h>
#include <QByteArray>

namespace AL_Behavior
{
    namespace Client
    {
        namespace AwmSocket
        {
            // Changed: 02.12.2026 — CMD is started by VirSocket. This function handles GET and PUT.
            // Changed: 30.11.2026 — Forward the VirSocket tool-server type into CMD.
            QByteArray ProcessRequest(
                const QByteArray& request,
                AL_Sim::Config::Item::ToolServer::EType toolType);

        }; // namespace AwmSocket
    }; // namespace Client
}; // namespace AL_Behavior
