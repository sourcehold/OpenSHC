#include "../BuildingMenus.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Rendering/TextureRenderCore.func.hpp"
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

    // FUNCTION: STRONGHOLDCRUSADER 0x0043D280
    void BuildingMenus::RenderBuildingMenu_Marketplace_Trade()
    {
        // the selected good is read into the icon and read again for the position: with one local for both the
        // compiler tests the pitch case on the first copy instead of on the icon
        ResourceType icon = (ResourceType)DAT_GameState::instance
                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                .marketSelectedResourceType;
        DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        if (icon == OpenSHC::Game::Resources::RT_PITCH) {
            icon = OpenSHC::Game::Resources::RT_PARTIALPITCH;
        }
        // the selected good
        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, icon + 98,
            DAT_ARRAY_00618070::instance[DAT_GameState::instance
                                             .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                             .marketSelectedResourceType]
                    .x
                + 85 + DAT_MenuHandlerState::instance.x,
            DAT_ARRAY_00618070::instance[DAT_GameState::instance
                                             .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                             .marketSelectedResourceType]
                    .y
                + 522 + DAT_MenuHandlerState::instance.y);
        // its stock
        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
            DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                .currentResources[DAT_GameState::instance
                        .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .marketSelectedResourceType],
            DAT_MenuHandlerState::instance.x + 152, DAT_MenuHandlerState::instance.y + 510, OpenSHC::Text::TTA_LEFT, 0,
            17, FALSE, 0);
        // the gold coin and the player's gold
        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 113, DAT_MenuHandlerState::instance.x + 420,
            DAT_MenuHandlerState::instance.y + 537);
        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
            DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                .currentResources[OpenSHC::Game::Resources::RT_GOLD],
            DAT_MenuHandlerState::instance.x + 440, DAT_MenuHandlerState::instance.y + 510, OpenSHC::Text::TTA_LEFT, 0,
            17, FALSE, 0);
        if (MACRO_CALL_MEMBER(
                OpenSHC::Game::GameStateStructures_Func::anyGoodsAreAllowedForSale, DAT_GameState::ptr)()) {
            // the neighbouring goods on the two arrow buttons
            int const previousGood = MACRO_CALL_MEMBER(
                OpenSHC::Game::GameStateStructures_Func::getPreviousGoodsFilteringUnallowed, DAT_GameState::ptr)(icon);
            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, previousGood * 2 + 42,
                DAT_MenuHandlerState::instance.x + 20, DAT_MenuHandlerState::instance.y + 468);
            int const nextGood = MACRO_CALL_MEMBER(
                OpenSHC::Game::GameStateStructures_Func::getNextGoodFilteringUnallowed, DAT_GameState::ptr)(icon);
            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, nextGood * 2 + 42,
                DAT_MenuHandlerState::instance.x + 144, DAT_MenuHandlerState::instance.y + 468);
        }
        DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
    }

}
}
