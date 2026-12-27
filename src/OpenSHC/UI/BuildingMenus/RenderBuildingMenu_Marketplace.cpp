#include "../BuildingMenus.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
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

    // The argument temporaries mirror the original's evaluation order: written inline in the calls,
    // the positions are loaded after the text lookup and the match drops (measured).
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043CFF0
    // FUNCTION: STRONGHOLDCRUSADER 0x0043CDB0
    void BuildingMenus::RenderBuildingMenu_Marketplace()
    {
        int blendStrength = 0;
        BOOLEnum keepOffsetX = FALSE;
        int fontSize = 16;
        BGR24 color = 0;
        TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
        int y = DAT_MenuHandlerState.y + 468;
        int x = DAT_MenuHandlerState.x + 25;
        // "The Marketplace"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_TRADEPOST, 0), x, y,
            alignment, color, fontSize, keepOffsetX, blendStrength);
        blendStrength = 0;
        keepOffsetX = FALSE;
        fontSize = 18;
        color = 0;
        alignment = OpenSHC::Text::TTA_CENTER;
        y = DAT_MenuHandlerState.y + 572;
        x = DAT_MenuHandlerState.x + 267;
        // "Choose a goods type to trade"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_TRADEPOST, 19), x, y,
            alignment, color, fontSize, keepOffsetX, blendStrength);
    }

}
}
