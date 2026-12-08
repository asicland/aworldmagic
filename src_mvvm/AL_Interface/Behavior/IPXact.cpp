#include <AL_Interface/BuildOptions.h>
#include <AL_Interface/Behavior.h>

#include <AL_Comm/Props/AwmProperties.h>

namespace AL_Interface
{
    BehaviorIPXact_Connection::BehaviorIPXact_Connection()
    {

    }

    BehaviorIPXact_DesignComponentTemp1::BehaviorIPXact_DesignComponentTemp1()
    {

    }

    BehaviorIPXact_ProjectDesignComponent::BehaviorIPXact_ProjectDesignComponent()
    {

    }

    //-----
    // Function: BehaviorIPXact_ProjectDesignComponent::SimulationGenerateVerilogList()
    // Changed: 13.10.2026 — Return whether the default simulation system_rtl.f was written.
    // Changed: 12.10.2026 — Accept component VLNV and view name. Still writes the
    // default simulation system_rtl.f; the new arguments are unused.
    //-----
    bool BehaviorIPXact_ProjectDesignComponent::SimulationGenerateVerilogList(
        bool isRemote, VLNV const& componentVlnv, QString const& viewName) const
    {
        return this->SimulationGenerateVerilogList(
            AwmProperties::Inst()->Project_Default_awm()->simulation_testbench__system_rtl_f(),
            isRemote,
            componentVlnv,
            viewName);
    }

    void BehaviorIPXact_ProjectDesignComponent::SynthesisGenerateVerilogList(bool isRemote) const
    {
        SynthesisGenerateVerilogList(
            AwmProperties::Inst()->Project_Default_awm()->synthesis_analyze__system_rtl_f(),
            isRemote);
    }
        
    BehaviorIPXact_ProjectDesignDesignR::BehaviorIPXact_ProjectDesignDesignR()
    {

    }

    BehaviorIPXact_ProjectLibraryComponentR::BehaviorIPXact_ProjectLibraryComponentR()
    {

    }

    BehaviorIPXact_ProjectLibraryBusR::BehaviorIPXact_ProjectLibraryBusR()
    {

    }

    BehaviorIPXact_VerilogGenerator::BehaviorIPXact_VerilogGenerator()
    {

    }

    BehaviorIPXact_GlobalLibrary::BehaviorIPXact_GlobalLibrary()
    {

    }

    //-----
    // Function: BehaviorIPXact_ProjectLibraryExcel::BehaviorIPXact_ProjectLibraryExcel()
    // Date: 22.10.2026
    // Base for Project Library Component Excel export/import Behavior API.
    //-----
    BehaviorIPXact_ProjectLibraryExcel::BehaviorIPXact_ProjectLibraryExcel()
    {
    }

    //-----
    // Function: BehaviorIPXact_ProjectDesignExcel::BehaviorIPXact_ProjectDesignExcel()
    // Date: 14.09.2026
    // Base for Project Design Component Excel export/import Behavior API.
    //-----
    BehaviorIPXact_ProjectDesignExcel::BehaviorIPXact_ProjectDesignExcel()
    {
    }

    //-----
    // Function: BehaviorIPXact_ProjectDesignCopy::BehaviorIPXact_ProjectDesignCopy()
    // Date: 15.09.2026
    // Base for Project Design Copy to Design Behavior API.
    //-----
    BehaviorIPXact_ProjectDesignCopy::BehaviorIPXact_ProjectDesignCopy()
    {
    }

    //-----
    // Function: BehaviorIPXact_ProjectDesignNew::BehaviorIPXact_ProjectDesignNew()
    // Date: 17.09.2026
    // Base for Project Design New Design Behavior API.
    //-----
    BehaviorIPXact_ProjectDesignNew::BehaviorIPXact_ProjectDesignNew()
    {
    }

    //-----
    // Function: BehaviorIPXact_ProjectDesignDelete::BehaviorIPXact_ProjectDesignDelete()
    // Date: 17.09.2026
    // Base for Project Design Delete this Design Behavior API.
    //-----
    BehaviorIPXact_ProjectDesignDelete::BehaviorIPXact_ProjectDesignDelete()
    {
    }

    //-----
    // Function: BehaviorIPXact_ProjectLibrary::BehaviorIPXact_ProjectLibrary()
    // Date: 11.09.2026
    // Base for G-Lib → Prj-Lib copy Behavior API.
    //-----
    BehaviorIPXact_ProjectLibrary::BehaviorIPXact_ProjectLibrary()
    {
    }

    //-----
    // Function: BehaviorIPXact_GlobalLibraryCopy::BehaviorIPXact_GlobalLibraryCopy()
    // Date: 13.09.2026
    // Base for G-Lib → G-Lib copy Behavior API.
    //-----
    BehaviorIPXact_GlobalLibraryCopy::BehaviorIPXact_GlobalLibraryCopy()
    {
    }

}; // end of 'namespace AL_ViewModels'

