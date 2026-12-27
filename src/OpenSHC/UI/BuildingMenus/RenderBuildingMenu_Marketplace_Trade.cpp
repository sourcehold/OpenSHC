#include "../BuildingMenus.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Game/Resources/ResourceTypeInt.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00618070.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::Game::Resources::ResourceType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043D4C0
    // FUNCTION: STRONGHOLDCRUSADER 0x0043D280
    void BuildingMenus::RenderBuildingMenu_Marketplace_Trade()
    {
        // the selected good is read again for the position, as in the original, not shared with the icon
        ResourceType icon = (ResourceType)DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .marketSelectedResourceType;
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        if (icon == OpenSHC::Game::Resources::RT_PITCH) {
            icon = OpenSHC::Game::Resources::RT_PARTIALPITCH;
        }
        // the selected good
        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, icon + 98,
            DAT_ARRAY_00618070[DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                   .marketSelectedResourceType]
                    .x
                + 85 + DAT_MenuHandlerState.x,
            DAT_ARRAY_00618070[DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                   .marketSelectedResourceType]
                    .y
                + 522 + DAT_MenuHandlerState.y);
        // its stock
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].currentResources
                [DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].marketSelectedResourceType],
            DAT_MenuHandlerState.x + 152, DAT_MenuHandlerState.y + 510, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
        // the gold coin and the player's gold
        DAT_TextureRenderCoreObject.renderGM(
            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 113, DAT_MenuHandlerState.x + 420, DAT_MenuHandlerState.y + 537);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                .currentResources[OpenSHC::Game::Resources::RT_GOLD],
            DAT_MenuHandlerState.x + 440, DAT_MenuHandlerState.y + 510, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
        if (DAT_GameState.anyGoodsAreAllowedForSale()) {
            // the neighbouring goods on the two arrow buttons
            int const previousGood = DAT_GameState.getPreviousGoodsFilteringUnallowed(icon);
            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, previousGood * 2 + 42,
                DAT_MenuHandlerState.x + 20, DAT_MenuHandlerState.y + 468);
            int const nextGood = DAT_GameState.getNextGoodFilteringUnallowed(icon);
            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, nextGood * 2 + 42,
                DAT_MenuHandlerState.x + 144, DAT_MenuHandlerState.y + 468);
        }
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
    }

}
}
