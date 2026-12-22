#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            namespace Library
            {
                class Platform : public AL_Interface::BehaviorIPXact_ProjectDesignComponentPlatform
                {
                private:
                    QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
                    QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;
                    QList<QSharedPointer<AL_IPXACTModels::Component const>> _DesignPlatformList;

                public:
                    explicit Platform(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
                        QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);

                public:
                    VLNV GetVlnv() const override final;
                    bool IsValid() const override final;
                    QList<QSharedPointer<AL_IPXACTModels::Design const>> GetAllDesignList() const override final;
                    QList<QSharedPointer<AL_IPXACTModels::File const>>  GetAllFileList() const override final;
                    // Changed: 12.10.2026 — Match the base signature. Defaults keep one-argument calls.
                    QStringList GetAllVerilogPathFileList(bool isRemote, VLNV const& componentVlnv = VLNV(), QString const& viewName = QString()) const override final;
                    // Changed: 13.10.2026 — Match the bool return. This override still does not write a list.
                    bool SimulationGenerateVerilogList(
                        const QString& rtllistPathFileName,
                        bool isRemote,
                        VLNV const& componentVlnv,
                        QString const& viewName) const override final;
                    // Changed: 14.12.2026 — Match the base signature. This override still resolves nothing because it does not write a list.
                    void SynthesisGenerateVerilogList(
                        const QString& rtllistPathFileName,
                        bool isRemote,
                        bool resolveRepoMacros = true) const override final;
                    bool GenerateVerilog() const override final;
                };
            }
        }
    }
};

