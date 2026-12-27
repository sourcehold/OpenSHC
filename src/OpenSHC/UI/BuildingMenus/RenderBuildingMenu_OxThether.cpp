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
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043C060
    // FUNCTION: STRONGHOLDCRUSADER 0x0043BE20
    void BuildingMenus::RenderBuildingMenu_OxThether()
    {
        int blendStrengthOrFontSize = 0;
        BOOLEnum keepOffsetX = FALSE;
        int fontSizeOrWidth = 16;
        BGR24 color = 0;
        TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
        int y = DAT_MenuHandlerState.y + 467;
        int x = DAT_MenuHandlerState.x + 25;
        // "Ox Tether"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_OXEN_BASE, 0), x, y,
            alignment, color, fontSizeOrWidth, keepOffsetX, blendStrengthOrFontSize);
        int blendStrength = 0;
        blendStrengthOrFontSize = 18;
        uint color2 = 0;
        fontSizeOrWidth = 310;
        y = DAT_MenuHandlerState.y + 507;
        x = DAT_MenuHandlerState.x + 175;
        // "An Ox will transport stone from here to the stockpile."
        DAT_TextManagerObject.renderMultilineText(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_OXEN_BASE, 3), x, y,
            fontSizeOrWidth, color2, blendStrengthOrFontSize, blendStrength);
    }

}
}
