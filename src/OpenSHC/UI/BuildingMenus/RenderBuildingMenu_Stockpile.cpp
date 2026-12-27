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
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_StockpileIconsPositionNudges.hpp"
#include "OpenSHC/Globals/DAT_StockpileMenuResourceIcons.hpp"
#include "OpenSHC/Globals/DAT_StockpileMenuResourceTypes.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::DE::SHCDE::eGM;
    using OpenSHC::DE::SHCDE::eTextSections;
    using OpenSHC::Game::Resources::ResourceType;
    using OpenSHC::Game::Resources::ResourceTypeInt;
    using OpenSHC::Rendering::Colors::BGR24;
    using OpenSHC::Rendering::Enums::RenderTarget;
    using OpenSHC::Text::TextAlignment;
    using OpenSHC::UI::Enums::MenuViewType;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    using OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043C8E0
    // FUNCTION: STRONGHOLDCRUSADER 0x0043C6A0
    void BuildingMenus::RenderBuildingMenu_Stockpile()
    {
        int x = DAT_MenuHandlerState.x + 30;
        int iconsY = DAT_MenuHandlerState.y + 512;
        // Render stockpile title
        int titleY = DAT_MenuHandlerState.y + 467;
        int titleX = DAT_MenuHandlerState.x + 25;
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_GOODS_YARD, 0), titleX,
            titleY, OpenSHC::Text::TTA_LEFT, 0, 16, FALSE, 0);
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        for (int i = 0; i < 8; ++i) {
            int amount = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                             .currentResources[DAT_StockpileMenuResourceTypes[i]];
            // Render resource image
            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                DAT_StockpileMenuResourceIcons[i], DAT_StockpileIconsPositionNudges[i].x + x,
                DAT_StockpileIconsPositionNudges[i].y + iconsY);
            if (DAT_MouseState.leftClickStart != 0) {
                int image = DAT_StockpileMenuResourceIcons[i] + GMFirstPictureIndex[46] - 1;
                BOOLEnum inside = DAT_MouseState.isMouseInsideBox(DAT_StockpileIconsPositionNudges[i].x + x,
                    DAT_StockpileIconsPositionNudges[i].y + iconsY, DAT_GMImageHeaders.imh[image].width,
                    DAT_GMImageHeaders.imh[image].height);
                if (inside != FALSE
                    && DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[BEIE_MARKETPLACE]
                            .id
                        != 0
                    && DAT_GameState.isResourceTypeTradeable((ResourceType)DAT_StockpileMenuResourceTypes[i])
                        != FALSE) {
                    DAT_BuildingsState.newSelectedBuildingID
                        = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                              .buildingEntryInfos[BEIE_MARKETPLACE]
                              .id;
                    DAT_GameCore.buildingandstatusmenuMenuTabToSwitchTo = 57;
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU, 0);
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].marketSelectedResourceType
                        = DAT_StockpileMenuResourceTypes[i];
                }
            }
            // Render textfields for resources
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                amount, x + 12, DAT_MenuHandlerState.y + 559, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
            x += 60;
        }
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
    }

}
}
