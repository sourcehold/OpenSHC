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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043BBD0
    // FUNCTION: STRONGHOLDCRUSADER 0x0043B990
    void BuildingMenus::RenderBuildingMenu_Poleturner()
    {
        // "Poleturner's Workshop"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_POLETURNERS_WORKSHOP, 0),
            DAT_MenuHandlerState.x + 25, DAT_MenuHandlerState.y + 467, OpenSHC::Text::TTA_LEFT, 0, 16, FALSE, 0);
        OpenSHC::UI::BuildingMenus::RenderBuildingMenu_WorkshopWeaponProduction();
    }

}
}
