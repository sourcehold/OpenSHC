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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043CA80
    // FUNCTION: STRONGHOLDCRUSADER 0x0043C840
    void BuildingMenus::RenderBuildingMenu_Armory()
    {
        int blendStrength = 0;
        BOOLEnum keepOffsetX = FALSE;
        int fontSize = 16;
        BGR24 color = 0;
        TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
        int iconX = DAT_MenuHandlerState.x + 30;
        int titleX = DAT_MenuHandlerState.x + 25;
        int const iconY = DAT_MenuHandlerState.y + 507;
        int titleY = DAT_MenuHandlerState.y + 467;
        // "Armory"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_ARMOURY, 0), titleX, titleY,
            alignment, color, fontSize, keepOffsetX, blendStrength);
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        for (int iconIndex = 0; iconIndex < countof(DAT_ArmoryIconsPositionNudges); ++iconIndex) {
            Position const* const nudge = &DAT_ArmoryIconsPositionNudges[iconIndex];
            int const stock = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                  .currentResources[DAT_ArmoryMenuResourceTypes[iconIndex]];
            // an empty stock is drawn faded
            if (stock < 1) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                    DAT_ArmoryMenuResourceIcons[iconIndex], nudge->x + iconX, nudge->y + iconY, 16);
            } else {
                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                    DAT_ArmoryMenuResourceIcons[iconIndex], nudge->x + iconX, nudge->y + iconY);
            }
            // a click on the icon opens the marketplace's trade tab for this weapon
            if (DAT_MouseState.leftClickStart) {
                int const imageIndex = DAT_ArmoryMenuResourceIcons[iconIndex]
                    + GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2] - 1;
                BOOLEnum const clicked = DAT_MouseState.isMouseInsideBox(nudge->x + iconX, nudge->y + iconY,
                    DAT_GMImageHeaders.imh[imageIndex].width, DAT_GMImageHeaders.imh[imageIndex].height);
                if (clicked
                    && DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[BEIE_MARKETPLACE]
                            .id
                        != 0) {
                    BOOLEnum const tradeable
                        = DAT_GameState.isResourceTypeTradeable((ResourceType)DAT_ArmoryMenuResourceTypes[iconIndex]);
                    if (tradeable) {
                        DAT_BuildingsState.newSelectedBuildingID
                            = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                  .buildingEntryInfos[BEIE_MARKETPLACE]
                                  .id;
                        DAT_GameCore.buildingandstatusmenuMenuTabToSwitchTo
                            = OpenSHC::UI::Enums::BASMTT_MARKETPLACE_TRADE;
                        DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU, 0);
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .marketSelectedResourceType = (ResourceTypeInt)DAT_ArmoryMenuResourceTypes[iconIndex];
                    }
                }
            }
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                stock, iconX + 12, DAT_MenuHandlerState.y + 559, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
            iconX += 60;
        }
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
    }

}
}
