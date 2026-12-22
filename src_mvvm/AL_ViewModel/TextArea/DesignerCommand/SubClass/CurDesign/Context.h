#pragma once

#include <AL_Comm/VLNV.h>
#include <AL_Interface/Model.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace CurDesign
            {
                struct CurDesignVlnvPair
                {
                    VLNV ComponentVlnv;
                    VLNV DesignVlnv;
                };

                /*!
                 * Resolve the focused design tab into component and design VLNVs.
                 * Added: 17.12.2026
                 *
                 * Moved from the ipxact curdesign command. The focused tab must be a
                 * DesignWidget or a ComponentEditor that has a hierarchical design view.
                 *
                 * @param [in] modelMain Application model that owns the design tabs.
                 * @param [out] out Component and design VLNV of the focused tab.
                 * @param [out] errorText Message when the focused tab cannot be resolved.
                 * @return True when both VLNV fields were filled.
                 */
                bool ResolveCurDesignVlnvs(
                    const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                    CurDesignVlnvPair& out,
                    QString& errorText);
            }
        }
    }
}
