#include "../BuildingMenus.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::DE::SHCDE::eTextSections;
    using OpenSHC::Rendering::Colors::BGR24;
    using OpenSHC::Text::TextAlignment;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // The argument temporaries mirror the original's evaluation order: written inline in the calls,
    // the positions are loaded after the text lookup and the match drops (measured).
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043E180
    // FUNCTION: STRONGHOLDCRUSADER 0x0043DF40
    void BuildingMenus::RenderBuildingMenu_Siegetent_Fireballista()
    {
        int buildingIDOrY = DAT_BuildingsState.menuSelectedBuildingID;
        int blendStrength = 0;
        BOOLEnum keepOffsetX = FALSE;
        int fontSizeOrBlendStrength = 17;
        BGR24 color = 0;
        TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
        int yOrX = DAT_MenuHandlerState.y + 491;
        int xOrFontSize = DAT_MenuHandlerState.x + 180;
        // "Fire Ballista"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_SIEGE_TENT, 7), xOrFontSize,
            yOrX, alignment, color, fontSizeOrBlendStrength, keepOffsetX, blendStrength);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            (DAT_BuildingsState.buildings[buildingIDOrY].buildingProgress * 100) / 320, DAT_MenuHandlerState.x + 180,
            DAT_MenuHandlerState.y + 521, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
        fontSizeOrBlendStrength = 0;
        keepOffsetX = TRUE;
        xOrFontSize = 17;
        color = 0;
        alignment = OpenSHC::Text::TTA_LEFT;
        buildingIDOrY = DAT_MenuHandlerState.y + 521;
        yOrX = DAT_MenuHandlerState.x + 180;
        // "% Complete"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_SIEGE_TENT, 6), yOrX,
            buildingIDOrY, alignment, color, xOrFontSize, keepOffsetX, fontSizeOrBlendStrength);
    }

}
}
