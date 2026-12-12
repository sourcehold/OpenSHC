#include "../BuildingMenus.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Game/Resources/ResourceTypeInt.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ArmoryIconsPositionNudges.hpp"
#include "OpenSHC/Globals/DAT_ArmoryMenuResourceIcons.hpp"
#include "OpenSHC/Globals/DAT_ArmoryMenuResourceTypes.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE;
    using OpenSHC::Game::Resources::ResourceType;
    using OpenSHC::Game::Resources::ResourceTypeInt;
    using OpenSHC::Rendering::Colors::BGR24;
    using OpenSHC::Text::TextAlignment;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x0043C840
    void BuildingMenus::RenderBuildingMenu_Armory()
    {
        int blendStrength = 0;
        BOOLEnum keepOffsetX = FALSE;
        int fontSize = 16;
        BGR24 color = 0;
        TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
        int iconX = DAT_MenuHandlerState::instance.x + 30;
        int titleX = DAT_MenuHandlerState::instance.x + 25;
        int const iconY = DAT_MenuHandlerState::instance.y + 507;
        int titleY = DAT_MenuHandlerState::instance.y + 467;
        // "Armory"
        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_IN_ARMOURY, 0),
            titleX, titleY, alignment, color, fontSize, keepOffsetX, blendStrength);
        DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        for (int iconIndex = 0; iconIndex < countof(DAT_ArmoryIconsPositionNudges::instance); ++iconIndex) {
            Position const* const nudge = &DAT_ArmoryIconsPositionNudges::instance[iconIndex];
            int const stock
                = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                      .currentResources[DAT_ArmoryMenuResourceTypes::instance[iconIndex]];
            // an empty stock is drawn faded
            if (stock < 1) {
                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithBlending,
                    DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                    DAT_ArmoryMenuResourceIcons::instance[iconIndex], nudge->x + iconX, nudge->y + iconY, 16);
            } else {
                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                    DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                    DAT_ArmoryMenuResourceIcons::instance[iconIndex], nudge->x + iconX, nudge->y + iconY);
            }
            // a click on the icon opens the marketplace's trade tab for this weapon
            if (DAT_MouseState::instance.leftClickStart) {
                int const imageIndex = DAT_ArmoryMenuResourceIcons::instance[iconIndex]
                    + GMFirstPictureIndex::instance[OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2] - 1;
                BOOLEnum const clicked
                    = MACRO_CALL_MEMBER(OpenSHC::Input::MouseState_Func::isMouseInsideBox, DAT_MouseState::ptr)(
                        nudge->x + iconX, nudge->y + iconY, DAT_GMImageHeaders::instance.imh[imageIndex].width,
                        DAT_GMImageHeaders::instance.imh[imageIndex].height);
                if (clicked
                    && DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[BEIE_MARKETPLACE]
                            .id
                        != 0) {
                    BOOLEnum const tradeable
                        = MACRO_CALL_MEMBER(OpenSHC::Game::GameStateStructures_Func::isResourceTypeTradeable,
                            DAT_GameState::ptr)((ResourceType)DAT_ArmoryMenuResourceTypes::instance[iconIndex]);
                    if (tradeable) {
                        DAT_BuildingsState::instance.newSelectedBuildingID
                            = DAT_GameState::instance
                                  .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                  .buildingEntryInfos[BEIE_MARKETPLACE]
                                  .id;
                        DAT_GameCore::instance.buildingandstatusmenuMenuTabToSwitchTo
                            = OpenSHC::UI::Enums::BASMTT_MARKETPLACE_TRADE;
                        MACRO_CALL_MEMBER(OpenSHC::Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                            OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU, 0);
                        DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .marketSelectedResourceType
                            = (ResourceTypeInt)DAT_ArmoryMenuResourceTypes::instance[iconIndex];
                    }
                }
            }
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                stock, iconX + 12, DAT_MenuHandlerState::instance.y + 559, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
            iconX += 60;
        }
        DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
    }

}
}
