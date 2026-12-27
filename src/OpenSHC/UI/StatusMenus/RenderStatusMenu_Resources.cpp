#include "../StatusMenus.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_StockpileIconsPositionNudges.hpp"
#include "OpenSHC/Globals/DAT_StockpileMenuResourceIcons.hpp"
#include "OpenSHC/Globals/DAT_StockpileMenuResourceTypes.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043FF70
    // FUNCTION: STRONGHOLDCRUSADER 0x0043FD30
    void StatusMenus::RenderStatusMenu_Resources()
    {
        int const x = DAT_MenuHandlerState.x;
        int const y = DAT_MenuHandlerState.y;
        int const top = y + 507;
        int const left = x + 105;
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        // "Stores"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 6), x + 25,
            y + 467, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
        // an icon and the stock of each of the eight goods
        for (int good = 0; good < 8; ++good) {
            int const iconX = left + good * 52;
            int const amount = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                   .currentResources[DAT_StockpileMenuResourceTypes[good]];
            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                DAT_StockpileMenuResourceIcons[good], DAT_StockpileIconsPositionNudges[good].x + iconX,
                DAT_StockpileIconsPositionNudges[good].y + top);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                amount, iconX + 12, top + 50, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
        }
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
    }

}
}
