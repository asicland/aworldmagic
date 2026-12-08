#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicToolResolver.h>



namespace AL_UI
{
    SchematicToolResolver::SchematicToolResolver()
    {

    }

    SchematicToolResolutionResult SchematicToolResolver::resolve(SchematicToolType activeTool) const
    {
        //qInfo() << "[PHASE5][TOOL_RESOLVE]"
        //    << "activeTool=" << static_cast<int>(activeTool);

        SchematicToolResolutionResult result;
        result.tool = activeTool;
        result.ambiguous = false;
        result.reason = QStringLiteral("active-tool");

        if (activeTool == SchematicToolType::None)
        {
            result.reason = QStringLiteral("no-active-tool");
        }

        //qInfo() << "[PHASE5][TOOL_RESOLVE_RESULT]"
        //    << "tool=" << static_cast<int>(result.tool)
        //    << "ambiguous=" << result.ambiguous
        //    << "reason=" << result.reason;

        return result;
    }
}