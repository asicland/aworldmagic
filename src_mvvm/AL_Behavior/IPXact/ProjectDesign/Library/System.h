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
                class System : public AL_Interface::BehaviorIPXact_ProjectDesignComponentSystem
                {
                private:
                    QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
                    QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;
                    QList<QSharedPointer<AL_IPXACTModels::Component const>> _DesignSystemList;

                public:
                    explicit System(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
                        QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);

                public:
                    VLNV GetVlnv() const override final;
                    bool IsValid() const override final;
                    QList<QSharedPointer<AL_IPXACTModels::Design const>> GetAllDesignList() const override final;
                    QList<QSharedPointer<AL_IPXACTModels::File const>>  GetAllFileList() const override final;
                    // Changed: 12.10.2026 — Match the base signature. Defaults keep one-argument calls.
                    QStringList GetAllVerilogPathFileList(bool isRemote, VLNV const& componentVlnv = VLNV(), QString const& viewName = QString()) const override final;
                    // Changed: 13.10.2026 — Returns false when WriteVerilogListFile cannot open the output.
                    bool SimulationGenerateVerilogList(
                        const QString& rtllistPathFileName,
                        bool isRemote,
                        VLNV const& componentVlnv,
                        QString const& viewName) const override final;
                    // Changed: 16.12.2026 — A stored ${REPO_*} path is written unchanged. $(REPO_*) is written as ${REPO_*}.
                    // Changed: 28.11.2026 — Paths follow the caller's ToolServer. isRemote is no longer an argument.
                    // Changed: 18.11.2026 — Caller supplies rtlListPathFileName. The output is no longer always system_rtl.f.
                    /*!
                     * Write the Verilog list from the selected view tree.
                     * Added: 13.10.2026
                     *
                     * Uses ViewFileList::AllVerilogPathFileList and WriteVerilogListFile.
                     * Does not replace SimulationGenerateVerilogList, which still walks
                     * every system-library file set.
                     *
                     * @param [in] componentVlnv Root component.
                     * @param [in] viewName Root view name.
                     * @param [in] rtlListPathFileName Output Verilog list path.
                     * @param [in] toolServer Loaded tool server. A null pointer keeps the local project directories.
                     * @param [out] error Set when the walk or the file write fails. May be null.
                     * @return True when the Verilog list file was written.
                     */
                    bool SimulationGenerateVerilogListFromView(
                        VLNV const& componentVlnv,
                        QString const& viewName,
                        const QString& rtlListPathFileName,
                        QSharedPointer<AL_Sim::Config::Item::ToolServer> const& toolServer,
                        QString* error) const override final;
                    // Changed: 14.12.2026 — Match the base signature. This override still does not write a list.
                    // Changed: 12.10.2026 — Same arguments as the base. VLNV and view name are not on this override.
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

