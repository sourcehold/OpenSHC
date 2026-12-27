#include "../StatusMenus.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_0061818c.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043FD00
    // FUNCTION: STRONGHOLDCRUSADER 0x0043FAC0
    void StatusMenus::RenderStatusMenu_Food()
    {
        int const left = DAT_MenuHandlerState.x + 178;
        int const top = DAT_MenuHandlerState.y + 512;
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        // "Food"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 4),
            DAT_MenuHandlerState.x + 25, DAT_MenuHandlerState.y + 467, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
        if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
            // "Clicking on a food toggles consumption"; its x is a local to keep the original's register order
            int const hintX = DAT_MenuHandlerState.x + 316;
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 23), hintX,
                top + 70, OpenSHC::Text::TTA_CENTER, 0, 18, FALSE, 0);
        }
        // the stock of the four foods
        int x = left + 12;
        for (int food = 0; food < 4; ++food) {
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                    .currentResources[DAT_ARRAY_0061818c[food]],
                x, DAT_MenuHandlerState.y + 549, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
            x += 80;
        }
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
    }

}
}
