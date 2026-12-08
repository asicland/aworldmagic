#pragma once

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            namespace Library
            {
                enum class EVerilogListGenerationMode
                {
                    Simulation,
                    Synthesis
                };

                /** Write sorted Verilog file list (-v, +incdir+, paths) with AWM token rules. */
                bool WriteVerilogListFile(
                    const QStringList& fileList,
                    const QString& outPathFileName,
                    EVerilogListGenerationMode mode);
            }
        }
    }
}
