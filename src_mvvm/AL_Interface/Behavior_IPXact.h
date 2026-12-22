#pragma once

#include <AL_Sim/Header.h>

namespace AL_Interface
{

    class AL_INTERFACE_EXPORT BehaviorIPXact_Connection 
    {
    public:
        explicit BehaviorIPXact_Connection();

    public:
        //Connecton
        virtual QList<QPair<QString, QString>> FindAlreadyConnectedItems(QString const& firstInstanceName, QString const& secondInstanceName, QSharedPointer<AL_IPXACTModels::Design> design) = 0;

    };

    class AL_INTERFACE_EXPORT BehaviorIPXact_DesignComponentTemp1
    {
    public:
        explicit BehaviorIPXact_DesignComponentTemp1();

    public:
        /// <summary>
        ///  Get all 'system' library vlnv  from input ProjectDesignHandler
        /// </summary>
        /// <param name="prjHdl"></param>
        /// <returns></returns>
        virtual QList<VLNV> GetDesingSystemComponentVlnvList(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjHdl) = 0;

        /// Resolve the first design VLNV referenced by a design component. Use when you have a design component VLNV and need the VLNV of its first design.
        virtual bool GetFirstDesingVlnv(const VLNV& designCompVlnv, QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjHdl, VLNV* retVlnv) = 0;

        /// Load the IP-XACT Component instance for a given design component VLNV. Use to obtain the component document from the project.
        virtual QSharedPointer<AL_IPXACTModels::Component> GetComponent(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl, const VLNV& designCompVlnv) = 0;

        /// Get the first design configuration for a design component. Use after GetComponent when you need the active design configuration for that component.
        virtual QSharedPointer<AL_IPXACTModels::DesignConfiguration> GetFirstDesignConfiguration(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl, QSharedPointer<AL_IPXACTModels::Component> designComp) = 0;

        /// Load the IP-XACT Design instance for a given design configuration. Use after GetFirstDesignConfiguration to obtain the actual design document.
        virtual QSharedPointer<AL_IPXACTModels::Design> GetDesign(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl, QSharedPointer<AL_IPXACTModels::DesignConfiguration> desingConfiguration) = 0;

        /// Resolve and load the Design directly from a component VLNV (convenience when you do not already have Component/DesignConfiguration). Use to get design in one step from comp VLNV.
        virtual QSharedPointer<AL_IPXACTModels::Design> GetDesignFromCompVlnv(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl, const VLNV& compVlnv) = 0;

        /// One-call resolution: given a design component VLNV, returns the Component, its first DesignConfiguration, and the Design via out parameters. Use when you need all three and want to avoid multiple lookups.
        virtual bool Get_Component_FirstDesignConfiguration_Design(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl,
            const VLNV& designCompVlnv,
            /* OUT */ QSharedPointer<AL_IPXACTModels::Component>* designComp,
            /* OUT */ QSharedPointer<AL_IPXACTModels::DesignConfiguration>* desingConfiguration,
            /* OUT */ QSharedPointer<AL_IPXACTModels::Design>* design
        ) = 0;

        /// Resolve the chip (component) VLNV from a system design VLNV. Use when navigating from a system design to the chip/component it references.
        virtual VLNV GetChipVlnvFromSystem(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl, const VLNV& systemVlnvName) = 0;

    };

    class AL_INTERFACE_EXPORT BehaviorIPXact_ProjectDesignComponent
    {
    public:
        explicit BehaviorIPXact_ProjectDesignComponent();

    public:
        virtual VLNV GetVlnv() const = 0;
        virtual bool IsValid() const = 0;
        virtual QList<QSharedPointer<AL_IPXACTModels::Design const>> GetAllDesignList() const = 0;
        virtual QList<QSharedPointer<AL_IPXACTModels::File const>>  GetAllFileList() const = 0;
        // Changed: 12.10.2026 — VLNV and view name default so existing one-argument calls still compile.
        virtual QStringList GetAllVerilogPathFileList(bool isRemote, VLNV const& componentVlnv = VLNV(), QString const& viewName = QString()) const = 0;
        // Changed: 13.10.2026 — Returns false when the Verilog list file cannot be written.
        virtual bool SimulationGenerateVerilogList(const QString& rtllistPathFileName, bool isRemote, VLNV const& componentVlnv, QString const& viewName) const = 0;
        // Changed: 14.12.2026 — resolveRepoMacros false writes stored file names and dependency text.
        // Default true still resolves $(REPO_*) and ${REPO_*}.
        virtual void SynthesisGenerateVerilogList(const QString& rtllistPathFileName, bool isRemote, bool resolveRepoMacros = true) const = 0;
        // Changed: 13.10.2026 — Returns the file-write result of the path overload.
        // Changed: 12.10.2026 — Accept the selected component VLNV and view name. Not used yet.
        virtual bool SimulationGenerateVerilogList(bool isRemote, VLNV const& componentVlnv, QString const& viewName) const;
        virtual void SynthesisGenerateVerilogList(bool isRemote) const;
        virtual bool GenerateVerilog() const = 0;
    };

    class AL_INTERFACE_EXPORT BehaviorIPXact_ProjectDesignComponentSystem : public BehaviorIPXact_ProjectDesignComponent
    {
    public:
        // Changed: 28.11.2026 — Paths follow the caller's ToolServer. isRemote is no longer an argument.
        // Changed: 18.11.2026 — Caller supplies rtlListPathFileName. The output is no longer always system_rtl.f.
        /*!
         * Write the Verilog list from one component view and its child views.
         * Added: 13.10.2026
         *
         * File sets are those named by each view's component instantiation.
         * The output path is rtlListPathFileName. Path roots come from toolServer.
         *
         * @param [in] componentVlnv Root component.
         * @param [in] viewName Root view name.
         * @param [in] rtlListPathFileName Output Verilog list path.
         * @param [in] toolServer Loaded tool server. A null pointer keeps the local project directories.
         * @param [out] error Set when the walk or the file write fails. May be null.
         * @return True when the Verilog list file was written.
         */
        virtual bool SimulationGenerateVerilogListFromView(
            VLNV const& componentVlnv,
            QString const& viewName,
            const QString& rtlListPathFileName,
            QSharedPointer<AL_Sim::Config::Item::ToolServer> const& toolServer,
            QString* error) const = 0;
    };

    class AL_INTERFACE_EXPORT BehaviorIPXact_ProjectDesignComponentChip : public BehaviorIPXact_ProjectDesignComponent
    {
    public:
        /*!
         * Write the synthesis Verilog list from one chip component view tree.
         * Added: 15.12.2026
         *
         * Uses the same ViewFileList walk as simulation. Path roots come from toolServer.
         * The file is written with EVerilogListGenerationMode::Synthesis.
         *
         * @param [in] chipVlnv Root chip component.
         * @param [in] viewName Root view name.
         * @param [in] rtlListPathFileName Output syn_list path.
         * @param [in] toolServer Loaded tool server. Null keeps local project directories.
         * @param [out] error Set when the walk or the file write fails. May be null.
         * @return True when the Verilog list file was written.
         */
        virtual bool SynthesisGenerateVerilogListFromView(
            VLNV const& chipVlnv,
            QString const& viewName,
            const QString& rtlListPathFileName,
            QSharedPointer<AL_Sim::Config::Item::ToolServer> const& toolServer,
            QString* error = nullptr) const = 0;
    };

    class AL_INTERFACE_EXPORT BehaviorIPXact_ProjectDesignComponentPlatform : public BehaviorIPXact_ProjectDesignComponent
    {

    };

    class AL_INTERFACE_EXPORT BehaviorIPXact_ProjectDesignDesignR
    {
    public:
        explicit BehaviorIPXact_ProjectDesignDesignR();

    public:
        virtual QList<QSharedPointer<AL_IPXACTModels::Component const>> GetAllProjectDesignComponentList() = 0;
        virtual QList<QSharedPointer<AL_IPXACTModels::Component const>> GetAllProjectLibraryComponentList() = 0;

        virtual QList<QSharedPointer<AL_IPXACTModels::Component>> GetAllComponentList() = 0;
        virtual QList<QSharedPointer<AL_IPXACTModels::File const>>  GetAllFileList() = 0;
        // Changed: 14.12.2026 — resolveRepoMacros false keeps stored file names and dependency text.
        virtual QStringList GetAllVerilogPathFileList(bool isRemote, bool resolveRepoMacros = true) = 0;
    };

    class AL_INTERFACE_EXPORT BehaviorIPXact_ProjectLibraryComponentR
    {
    public:
        explicit BehaviorIPXact_ProjectLibraryComponentR();

    public:
        virtual QList<QSharedPointer<AL_IPXACTModels::File const>>  GetAllFileList() = 0;
        // Changed: 14.12.2026 — resolveRepoMacros false keeps stored file names and dependency text.
        virtual QStringList GetAllVerilogPathFileList(bool isRemote, bool resolveRepoMacros = true) = 0;
    };

    class AL_INTERFACE_EXPORT BehaviorIPXact_ProjectLibraryBusR
    {
    public:
        explicit BehaviorIPXact_ProjectLibraryBusR();

    public:
        virtual QList<QSharedPointer<AL_IPXACTModels::File const>>  GetAllFileList() = 0;
    };

    class AL_INTERFACE_EXPORT BehaviorIPXact_VerilogGenerator
    {
    public:
        explicit BehaviorIPXact_VerilogGenerator();

    public:
        virtual bool Generate(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl,
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> prjLibHdl,
            const VLNV& designVlnv,
            const QString& outputDirectory
        ) = 0;

        /*!
         * Generate Verilog for one view into outputDirectory.
         * Added: 08.12.2026
         *
         * The design and design configuration are the ones named by viewName.
         * outputDirectory is the folder that contains the component XML.
         *
         * @param [in] prjDesignHdl Open project design handler.
         * @param [in] prjLibHdl Open project library handler.
         * @param [in] designVlnv Component to generate.
         * @param [in] viewName View whose design configuration is generated.
         * @param [in] outputDirectory Directory of the component XML.
         * @return False when the view, design, or output directory cannot be used.
         */
        virtual bool GenerateForView(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl,
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> prjLibHdl,
            const VLNV& designVlnv,
            const QString& viewName,
            const QString& outputDirectory
        ) = 0;
    };

    /*!
     * Result of Global Library component bulk Excel export (no UI).
     * Added: 09.09.2026
     */
    struct ComponentExcelExportResult
    {
        bool success = false;
        QString errorMessage;
        QString outputPath;
        QStringList sheetNamesWritten;
    };

    /*!
     * Result of Global Library component bulk Excel import (no UI).
     * Added: 09.09.2026
     */
    struct ComponentExcelImportResult
    {
        bool success = false;
        QString errorMessage;
        QString outputPath;
        QStringList sheetNamesWritten;
    };

    /*!
     * Result of copying a Global Library VLNV into the Project Library.
     * Added: 11.09.2026
     */
    struct CopyGLibToPrjLibResult
    {
        bool success = false;
        QString errorMessage;
    };

    /*!
     * Copy Global Library Component/Bus documents into the Project Library.
     * Added: 11.09.2026
     *
     * Runs without UI. Callers show MetroProgressDialog and marshal progress
     * callbacks onto the GUI thread.
     */
    class AL_INTERFACE_EXPORT BehaviorIPXact_ProjectLibrary
    {
    public:
        explicit BehaviorIPXact_ProjectLibrary();
        virtual ~BehaviorIPXact_ProjectLibrary() = default;

        /*!
         * Copy a Global Component to Project Library; optionally copy internal buses.
         * Added: 11.09.2026
         * Changed: 14.09.2026 — copyInternalBuses also copies Bus extends ancestors
         * (parents first, same VLNV, skip if already in Project Library) and their AbsDefs.
         *
         * When copyInternalBuses is true, unique BusDefinition VLNVs from the
         * component busInterfaces plus each bus getExtends() chain are copied
         * with the same VLNV (skip if already present), including child
         * AbstractionDefinitions. Component dest VLNV may differ from src;
         * bus interface references are not rewritten.
         *
         * @param [in] srcVlnv Global Component VLNV.
         * @param [in] destVlnv Project Library Component VLNV.
         * @param [in] copyInternalBuses Also copy referenced BusDefs + AbsDefs.
         * @param [in] progress Optional (done, total, status) callback.
         */
        virtual CopyGLibToPrjLibResult CopyComponentFromGlobalLibrary(
            VLNV const& srcVlnv,
            VLNV const& destVlnv,
            bool copyInternalBuses,
            std::function<void(int done, int total, QString const& status)> progress) = 0;

        /*!
         * Copy a Global BusDefinition and its AbsDefs into the Project Library.
         * Added: 11.09.2026
         * Changed: 14.09.2026 — Also copy Bus extends ancestors at their original
         * VLNV (not remapped) so dest Bus system groups still resolve.
         *
         * AbsDef dest VLNV uses dest Bus vendor/library/version and source AbsDef name.
         *
         * @param [in] srcVlnv Global Bus VLNV.
         * @param [in] destVlnv Project Library Bus VLNV.
         * @param [in] progress Optional (done, total, status) callback.
         */
        virtual CopyGLibToPrjLibResult CopyBusFromGlobalLibrary(
            VLNV const& srcVlnv,
            VLNV const& destVlnv,
            std::function<void(int done, int total, QString const& status)> progress) = 0;
    };

    /*!
     * Result of copying a Global Library VLNV into the Global Library.
     * Added: 13.09.2026
     * Changed: 13.09.2026 — importedFolders for GUI RegisterImportedVlnvFolder after disk write.
     */
    struct CopyGLibToGLibResult
    {
        bool success = false;
        QString errorMessage;
        //! Dest VLNV folders written on disk for GUI RegisterImportedVlnvFolder. Added: 13.09.2026
        QList<VLNV> importedFolders;
    };

    /*!
     * Copy Global Library Component/Bus documents into the Global Library.
     * Added: 13.09.2026
     *
     * Runs without UI. Callers show MetroProgressDialog and marshal progress
     * callbacks onto the GUI thread.
     */
    class AL_INTERFACE_EXPORT BehaviorIPXact_GlobalLibraryCopy
    {
    public:
        explicit BehaviorIPXact_GlobalLibraryCopy();
        virtual ~BehaviorIPXact_GlobalLibraryCopy() = default;

        /*!
         * Copy a Global Component to a dest Global VLNV (Component document only).
         * Added: 13.09.2026
         * Changed: 13.09.2026 — Do not copy related BusDefs/AbsDefs; dest Component only.
         *
         * Related buses stay in the Global Library under their existing VLNVs.
         * Unlike Copy to Project Library, this path does not copy bus documents.
         *
         * @param [in] srcVlnv Source Global Component VLNV.
         * @param [in] destVlnv Dest Global Component VLNV.
         * @param [in] progress Optional (done, total, status) callback.
         */
        virtual CopyGLibToGLibResult CopyComponentToGlobalLibrary(
            VLNV const& srcVlnv,
            VLNV const& destVlnv,
            std::function<void(int done, int total, QString const& status)> progress) = 0;

        /*!
         * Copy a Global BusDefinition and its AbsDefs into the Global Library.
         * Added: 13.09.2026
         *
         * AbsDef dest VLNV uses dest Bus vendor/library/version and source AbsDef name.
         *
         * @param [in] srcVlnv Source Global Bus VLNV.
         * @param [in] destVlnv Dest Global Bus VLNV.
         * @param [in] progress Optional (done, total, status) callback.
         */
        virtual CopyGLibToGLibResult CopyBusToGlobalLibrary(
            VLNV const& srcVlnv,
            VLNV const& destVlnv,
            std::function<void(int done, int total, QString const& status)> progress) = 0;
    };

    class AL_INTERFACE_EXPORT BehaviorIPXact_GlobalLibrary
    {
    public:
        explicit BehaviorIPXact_GlobalLibrary();

    public:
        virtual QSharedPointer<AL_IPXACTModels::Component> GetComponent(const VLNV& compVlnv) = 0;
        virtual QString GetAbsolutPath(const VLNV& compVlnv) = 0;

        /*!
         * Export Parameters, Physical Ports, Bus interfaces, and Port maps to Export.xlsx.
         * Added: 09.09.2026
         *
         * Empty outputPath uses {GetAbsolutPath(vlnv)}/Export.xlsx. Merges/replaces sheets
         * when the file already exists. progress may be empty; done/total are work units.
         *
         * @param [in] componentVlnv Component VLNV in the Global Library.
         * @param [in] outputPath Absolute .xlsx path, or empty for default Export.xlsx.
         * @param [in] progress Optional progress callback (done, total, status text).
         * @return Export outcome including written sheet names.
         */
        virtual ComponentExcelExportResult ExportComponentToExcel(
            VLNV const& componentVlnv,
            QString const& outputPath,
            std::function<void(int done, int total, QString const& status)> progress) = 0;

        /*!
         * Import Export.xlsx into the component (clear-and-replace) and save to library.
         * Added: 09.09.2026
         *
         * Empty outputPath uses {GetAbsolutPath(vlnv)}/Export.xlsx. Replaces Parameters,
         * Physical Ports, Bus interfaces, and Port maps from matching sheets.
         *
         * @param [in] componentVlnv Component VLNV in the Global Library.
         * @param [in] outputPath Absolute .xlsx path, or empty for default Export.xlsx.
         * @param [in] progress Optional progress callback (done, total, status text).
         * @return Import outcome including imported sheet names.
         */
        virtual ComponentExcelImportResult ImportComponentFromExcel(
            VLNV const& componentVlnv,
            QString const& outputPath,
            std::function<void(int done, int total, QString const& status)> progress) = 0;
    };

    /*!
     * Project Library Component bulk Excel export/import (same Component sheets as G-Lib).
     * Added: 22.10.2026
     *
     * Does not write Design or DesignConfiguration sheets.
     */
    class AL_INTERFACE_EXPORT BehaviorIPXact_ProjectLibraryExcel
    {
    public:
        explicit BehaviorIPXact_ProjectLibraryExcel();

    public:
        virtual QSharedPointer<AL_IPXACTModels::Component> GetComponent(const VLNV& compVlnv) = 0;
        virtual QString GetAbsolutPath(const VLNV& compVlnv) = 0;

        /*!
         * Export Parameters, Physical Ports, Bus interfaces, and Port maps to Export.xlsx.
         * Added: 22.10.2026
         *
         * Empty outputPath uses {GetAbsolutPath(vlnv)}/Export.xlsx. Merges/replaces sheets
         * when the file already exists. progress may be empty; done/total are work units.
         *
         * @param [in] componentVlnv Component VLNV in the Project Library.
         * @param [in] outputPath Absolute .xlsx path, or empty for default Export.xlsx.
         * @param [in] progress Optional progress callback (done, total, status text).
         * @return Export outcome including written sheet names.
         */
        virtual ComponentExcelExportResult ExportComponentToExcel(
            VLNV const& componentVlnv,
            QString const& outputPath,
            std::function<void(int done, int total, QString const& status)> progress) = 0;

        /*!
         * Import Export.xlsx into the component (clear-and-replace) and save to the Project Library.
         * Added: 22.10.2026
         *
         * Empty outputPath uses {GetAbsolutPath(vlnv)}/Export.xlsx. Replaces Parameters,
         * Physical Ports, Bus interfaces, and Port maps from matching sheets.
         *
         * @param [in] componentVlnv Component VLNV in the Project Library.
         * @param [in] outputPath Absolute .xlsx path, or empty for default Export.xlsx.
         * @param [in] progress Optional progress callback (done, total, status text).
         * @return Import outcome including imported sheet names.
         */
        virtual ComponentExcelImportResult ImportComponentFromExcel(
            VLNV const& componentVlnv,
            QString const& outputPath,
            std::function<void(int done, int total, QString const& status)> progress) = 0;
    };

    /*!
     * Project Design Component bulk Excel export/import (same Component sheets as G-Lib).
     * Added: 14.09.2026
     * Changed: 17.09.2026 — Export also appends Design/DesignCfg sheets to Export.xlsx.
     * Changed: 17.09.2026 — Import also applies Design_Columns / Design_InterfaceGraphics
     *   (Headers + TOP_IO order) to companion Design.
     */
    class AL_INTERFACE_EXPORT BehaviorIPXact_ProjectDesignExcel
    {
    public:
        explicit BehaviorIPXact_ProjectDesignExcel();

    public:
        virtual QSharedPointer<AL_IPXACTModels::Component> GetComponent(const VLNV& compVlnv) = 0;
        virtual QString GetAbsolutPath(const VLNV& compVlnv) = 0;

        /*!
         * Export Parameters, Ports, Bus interfaces, Port maps, and Design/DesignCfg sheets.
         * Added: 14.09.2026
         * Changed: 17.09.2026 — Also writes Design_* / DesignCfg_* when companions exist.
         *
         * Empty outputPath uses {GetAbsolutPath(vlnv)}/Export.xlsx.
         *
         * @param [in] componentVlnv Component VLNV in Project Design.
         * @param [in] outputPath Absolute .xlsx path, or empty for default Export.xlsx.
         * @param [in] progress Optional progress callback (done, total, status text).
         * @return Export outcome including written sheet names.
         */
        virtual ComponentExcelExportResult ExportComponentToExcel(
            VLNV const& componentVlnv,
            QString const& outputPath,
            std::function<void(int done, int total, QString const& status)> progress) = 0;

        /*!
         * Import Export.xlsx into the Project Design component and save.
         * Added: 14.09.2026
         * Changed: 17.09.2026 — Also imports Design_Columns (diagram Headers) when present.
         *
         * @param [in] componentVlnv Component VLNV in Project Design.
         * @param [in] outputPath Absolute .xlsx path, or empty for default Export.xlsx.
         * @param [in] progress Optional progress callback (done, total, status text).
         * @return Import outcome including imported sheet names.
         */
        virtual ComponentExcelImportResult ImportComponentFromExcel(
            VLNV const& componentVlnv,
            QString const& outputPath,
            std::function<void(int done, int total, QString const& status)> progress) = 0;
    };

    /*!
     * Result of Copy to Design (Project Design Component + Design + DesignCfg).
     * Added: 15.09.2026
     */
    struct CopyToDesignResult
    {
        bool success = false;
        QString errorMessage;
        //! Dest Component VLNV written on success. Added: 15.09.2026
        VLNV destComponentVlnv;
    };

    /*!
     * Result of Project Design New Design (Component + Design + DesignCfg).
     * Added: 17.09.2026
     */
    struct NewDesignResult
    {
        bool success = false;
        QString errorMessage;
        //! Created Component VLNV on success. Added: 17.09.2026
        VLNV componentVlnv;
    };

    /*!
     * Result of Project Design Delete this Design (Component + Design + DesignCfg + folder).
     * Added: 17.09.2026
     */
    struct DeleteDesignResult
    {
        bool success = false;
        QString errorMessage;
        //! Deleted Component VLNV on success. Added: 17.09.2026
        VLNV componentVlnv;
    };

    /*!
     * Copy a Project Design Component with its Design and DesignConfiguration.
     * Added: 15.09.2026
     *
     * Child Component instance VLNV refs inside the Design are kept as-is
     * (no Project Library IP re-copy). Dependent files under designs_vlnv are copied.
     */
    class AL_INTERFACE_EXPORT BehaviorIPXact_ProjectDesignCopy
    {
    public:
        explicit BehaviorIPXact_ProjectDesignCopy();
        virtual ~BehaviorIPXact_ProjectDesignCopy() = default;

        /*!
         * Clone src Component + linked Design / DesignCfg into dest Component VLNV.
         * Added: 15.09.2026
         *
         * Dest Design / DesignCfg names use dest Component base name + ".design" /
         * ".designcfg" and dest version.
         *
         * @param [in] srcComponentVlnv Source Project Design Component VLNV.
         * @param [in] destComponentVlnv Dest Project Design Component VLNV.
         * @param [in] progress Optional (done, total, status) callback.
         */
        virtual CopyToDesignResult Copy(
            VLNV const& srcComponentVlnv,
            VLNV const& destComponentVlnv,
            std::function<void(int done, int total, QString const& status)> progress) = 0;
    };

    /*!
     * Create a new Project Design Component + Design + DesignConfiguration set.
     * Added: 17.09.2026
     */
    class AL_INTERFACE_EXPORT BehaviorIPXact_ProjectDesignNew
    {
    public:
        explicit BehaviorIPXact_ProjectDesignNew();
        virtual ~BehaviorIPXact_ProjectDesignNew() = default;

        /*!
         * Changed: 22.10.2026 — Library may be system, chip, platform, subplat0, or subplat1.
         * Create Component / name.design / name.designcfg under Project Design.
         * Added: 17.09.2026
         *
         * @param [in] componentVlnv Component VLNV (library must be system|chip|platform|subplat0|subplat1).
         * @param [in] progress Optional (done, total, status) callback.
         */
        virtual NewDesignResult Create(
            VLNV const& componentVlnv,
            std::function<void(int done, int total, QString const& status)> progress) = 0;

        /*!
         * Create a Project Design that wraps one Project Library Component.
         * Changed: 05.11.2026 — The wrapper file set is a new set named fileSet. It does not copy the source file list. The Verilog file is library_componentName.v and the module name is library_componentName. No Verilog file is written.
         * Changed: 05.11.2026 — The new component also copies source file sets and one component instantiation. The hierarchical view references that instantiation. The instantiation references file sets that contain Verilog. Source file paths are kept as stored. No Verilog file is written.
         * Added: 27.10.2026
         *
         * Library must be subplat0 or subplat1. sourceComponent is a clone of the
         * Project Library Component; this method does not read the library handler.
         * The new design instantiates that component, copies its ports, bus
         * interfaces, ad-hoc ports, and parameters (parameter names prefixed with u_),
         * and connects hierarchical IO to the instance.
         *
         * @param [in] componentVlnv New Project Design Component VLNV.
         * @param [in] sourceComponent Cloned Project Library Component to wrap.
         * @param [in] progress Optional (done, total, status) callback.
         */
        virtual NewDesignResult CreateWrapper(
            VLNV const& componentVlnv,
            QSharedPointer<AL_IPXACTModels::Component> sourceComponent,
            std::function<void(int done, int total, QString const& status)> progress) = 0;
    };

    /*!
     * Delete a Project Design Component + Design + DesignConfiguration and folder.
     * Added: 17.09.2026
     *
     * removeObject touches the Project Design tree (QObject); call RemoveLibraryObjects
     * on the GUI thread only. RemoveDesignFolder is safe for QtConcurrent (file I/O).
     */
    class AL_INTERFACE_EXPORT BehaviorIPXact_ProjectDesignDelete
    {
    public:
        explicit BehaviorIPXact_ProjectDesignDelete();
        virtual ~BehaviorIPXact_ProjectDesignDelete() = default;

        /*!
         * Remove Component / name.design / name.designcfg from the handler (GUI thread).
         * Added: 17.09.2026
         * Changed: 17.09.2026 — Split from Delete(); must not run on Concurrent.
         *
         * @param [in] componentVlnv Component VLNV (leaf selection).
         * @param [in] progress Optional (done, total, status) callback.
         */
        virtual DeleteDesignResult RemoveLibraryObjects(
            VLNV const& componentVlnv,
            std::function<void(int done, int total, QString const& status)> progress) = 0;

        /*!
         * Remove designs_vlnv folder via removeRecursively (Concurrent-safe).
         * Added: 17.09.2026
         *
         * @param [in] componentVlnv Component VLNV (leaf selection).
         * @param [in] progress Optional (done, total, status) callback.
         */
        virtual DeleteDesignResult RemoveDesignFolder(
            VLNV const& componentVlnv,
            std::function<void(int done, int total, QString const& status)> progress) = 0;
    };

}