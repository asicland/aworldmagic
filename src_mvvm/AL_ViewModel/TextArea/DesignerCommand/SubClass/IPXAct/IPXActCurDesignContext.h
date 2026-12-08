#pragma once

#include <AL_Comm/VLNV.h>
#include <AL_Interface/Model.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace IPXActCommand
            {
                struct CurDesignVlnvPair
                {
                    VLNV ComponentVlnv;
                    VLNV DesignVlnv;
                };

                bool ResolveCurDesignVlnvs(
                    const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                    CurDesignVlnvPair& out,
                    QString& errorText);
            }
        }
    }
}
