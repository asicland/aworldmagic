#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Client/AwmSocket/VirDispatch.h>
#include <AL_Behavior/Client/AwmSocket/VirHandlers.h>
#include <AL_Behavior/Client/AwmSocket/VirProtocol.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace AwmSocket
        {
            //-----
            // Function: ProcessRequest()
            // Changed: 02.12.2026 — CMD is started by VirSocket so the PID frame is
            // returned before the shell exits. GET and PUT stay in this function.
            // Changed: 30.11.2026 — Pass the VirSocket tool-server type into CMD.
            //-----
            QByteArray ProcessRequest(
                const QByteArray& request,
                AL_Sim::Config::Item::ToolServer::EType toolType)
            {
                QByteArray response;
                VirProtocol::RequestReader reader(request);
                QByteArray typeLine;

                if (!reader.ReadLine(typeLine)) {
                    VirProtocol::AppendErr(response, "read type failed");
                    return response;
                }

                const QByteArray type = typeLine.trimmed();
                // Changed: 02.12.2026 — Do not run CMD here. A blocking run hid the PID
                // until the shell exited, so local Break All never killed it.
                Q_UNUSED(toolType);
                if (type == "CMD")
                {
                    VirProtocol::AppendErr(response, "cmd is started by the socket");
                    return response;
                }

                if (type == "GET")
                    return ProcessGetRequest(reader);

                if (type == "PUT")
                    return ProcessPutRequest(reader);

                VirProtocol::AppendErr(response, "unknown request");
                return response;
            }

        }; // namespace AwmSocket
    }; // namespace Client
}; // namespace AL_Behavior
