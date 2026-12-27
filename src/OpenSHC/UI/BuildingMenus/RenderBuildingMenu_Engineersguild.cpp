#include "../BuildingMenus.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/MenuItems/BuildingAndStatusMenu.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EnoughGoldForRequestedUnit.hpp"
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
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043CCB0
    // FUNCTION: STRONGHOLDCRUSADER 0x0043CA70
    void BuildingMenus::RenderBuildingMenu_Engineersguild()
    {
        int blendStrengthOrFontSize = 0;
        BOOLEnum keepOffsetX = FALSE;
        int fontSizeOrWidth = 16;
        BGR24 color = 0;
        TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
        int y = DAT_MenuHandlerState.y + 467;
        int x = DAT_MenuHandlerState.x + 25;
        // "Engineer's Guild"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_ENGINEERS_GUILD, 0), x, y,
            alignment, color, fontSizeOrWidth, keepOffsetX, blendStrengthOrFontSize);
        OpenSHC::UI::MenuItems::BuildingAndStatusMenu::CheckIfEnoughGoldForLadderman();
        if (DAT_EnoughGoldForRequestedUnit == FALSE) {
            int blendStrength = 0;
            blendStrengthOrFontSize = 17;
            uint color2 = 0;
            fontSizeOrWidth = 400;
            y = DAT_MenuHandlerState.y + 508;
            x = DAT_MenuHandlerState.x + 90;
            // "You do not have enough gold for apprentices"
            DAT_TextManagerObject.renderMultilineText(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_ENGINEERS_GUILD, 1), x,
                y, fontSizeOrWidth, color2, blendStrengthOrFontSize, blendStrength);
        }
        DAT_BuildingsState.createEntityForAssemblyPointsForActiveTabType();
    }

}
}
