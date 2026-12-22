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
                class Chip : public AL_Interface::BehaviorIPXact_ProjectDesignComponentChip
                {
                private:
                    QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
                    QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;
                    QList<QSharedPointer<AL_IPXACTModels::Component const>> _DesignChipComponentList;

                public:
                    explicit Chip(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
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
                    // Changed: 14.12.2026 — resolveRepoMacros false writes stored file names.
                    void SynthesisGenerateVerilogList(
                        const QString& rtllistPathFileName,
                        bool isRemote,
                        bool resolveRepoMacros = true) const override final;
                    // Changed: 16.12.2026 — A resolved path under REPO_AWM is written as ${REPO_AWM}/remainder.
                    // Changed: 16.12.2026 — Synthesis list keeps stored $(REPO_*)/${REPO_*} paths
                    // and writes a leading $(REPO_*) prefix as ${REPO_*}.
                    // Changed: 15.12.2026 — ViewFileList walk with caller VLNV and view (same as simulation).
                    bool SynthesisGenerateVerilogListFromView(
                        VLNV const& chipVlnv,
                        QString const& viewName,
                        const QString& rtlListPathFileName,
                        QSharedPointer<AL_Sim::Config::Item::ToolServer> const& toolServer,
                        QString* error = nullptr) const override final;
                    bool GenerateVerilog() const override final;
                };
            }
        }
    }
};

