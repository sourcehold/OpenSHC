#include "../BuildingMenus.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/BuildingMenus.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::DE::SHCDE::eTextSections;
    using OpenSHC::Rendering::Colors::BGR24;
    using OpenSHC::Text::TextAlignment;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00447F20
    // FUNCTION: STRONGHOLDCRUSADER 0x00447CF0
    void BuildingMenus::RenderBuildingMenu_Gatehouse()
    {
        // "Gatehouse"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_GATEHOUSE, 0),
            DAT_MenuHandlerState.x + 25, DAT_MenuHandlerState.y + 467, OpenSHC::Text::TTA_LEFT, 0, 16, FALSE, 0);
        OpenSHC::UI::BuildingMenus::RenderBuildingMenu_RenderTowerAndGateHealth();
    }

}
}
