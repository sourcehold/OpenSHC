#include "../DisplayElements.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_00df5530.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/INT_00df552c.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::DE::SHCDE::eGM;
    using OpenSHC::DE::SHCDE::eTextSections;
    using OpenSHC::Game::GameMode;
    using OpenSHC::Game::GameMode2;
    using OpenSHC::IO::Graphics::GmID;
    using OpenSHC::Map::Buildings::BuildingType;
    using OpenSHC::Map::Buildings::BuildingTypeShort;
    using OpenSHC::Text::TextAlignment;
    using OpenSHC::UI::Enums::BuildingsAndStatusMenuTabType;
    using OpenSHC::UI::Enums::MenuModalType;
    using OpenSHC::UI::Enums::MenuViewType;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x004B0390
    void DisplayElements::RenderPlayerInfoOnHoverDisplayElement(int posX, int posY, DWORD elementState)
    {
        if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
            if (DAT_GameCore.currentMenuViewType != OpenSHC::UI::Enums::MVT_BUILD_MENU)
                return;
            if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR)
                return;
        }
        int hoveredOwner = 0;
        if (DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU) {
            if (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_BARRACKS_OR_MPMENU_MODEM) {
                posY -= 40;
            } else if (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_MERCENARYPOST) {
                posY -= 40;
            } else {
                posY -= 20;
            }
        }
        if ((DAT_ViewportRenderState.viewportState.mouseRayBuildingID == 0)
            || (DAT_ViewportRenderState.viewportState.isMouseInViewport == 0)) {
            if (DAT_ViewportRenderState.viewportState.cursorWallTile != 0
                && DAT_ViewportRenderState.viewportState.isMouseInViewport != 0
                && (hoveredOwner
                    = (DAT_TileMapState.WallOwnerLayer[DAT_ViewportRenderState.viewportState.cursorWallTile] & 7) + 1,
                    DAT_GameCore.mapU4Int0 != 0)
                && hoveredOwner == DAT_GameState.mapAndTime.neutralKeepPlayerID)
                return;
        } else {
            BuildingTypeShort _buildingType
                = DAT_BuildingsState.buildings[DAT_ViewportRenderState.viewportState.mouseRayBuildingID].buildingType;
            if (_buildingType == OpenSHC::Map::Buildings::BT_PITCHDITCH)
                return;
            if (_buildingType == OpenSHC::Map::Buildings::BT_KILLINGPIT)
                return;
            if (_buildingType == OpenSHC::Map::Buildings::BT_SIGNPOST)
                return;
            if ((DAT_GameCore.mapU4Int0 != 0)
                && (DAT_BuildingsState.buildings[DAT_ViewportRenderState.viewportState.mouseRayBuildingID].owner
                    == DAT_GameState.mapAndTime.neutralKeepPlayerID))
                return;
            hoveredOwner
                = (int)DAT_BuildingsState.buildings[DAT_ViewportRenderState.viewportState.mouseRayBuildingID].owner;
        }
        if (DAT_MenuModalComposition2.activeModalDialogID == OpenSHC::UI::Enums::MMT_DISPLAY_AI_LORD_MESSAGE) {
            DAT_00df5530 = 0;
            return;
        }
        uint blendStrength = 0;
        if (hoveredOwner != 0) {
            DAT_00df5530 = hoveredOwner;
            INT_00df552c = timeGetTime();
        } else if (DAT_00df5530 != 0) {
            uint elapsed = timeGetTime() - INT_00df552c;
            if (720 <= elapsed) {
                DAT_00df5530 = 0;
            } else if (400 < elapsed) {
                blendStrength = (elapsed - 400) / 10;
            }
        }
        if ((DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILD_MENU)
            && (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR)) {
            if (DAT_00df5530 == 0)
                return;
            DAT_TextManagerObject.computeTextWidthForTextGroup(
                OpenSHC::DE::SHCDE::TEXT_BUBBLE_HELP_TEXT, DAT_00df5530 + 204, 16);
            DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(OpenSHC::DE::SHCDE::TEXT_BUBBLE_HELP_TEXT,
                DAT_00df5530 + 204, posX, posY - 20, OpenSHC::Text::TTA_CENTER, Rendering::Colors::COL_C2F0EB, 0, 16,
                FALSE);
            return;
        }
        if (DAT_00df5530 == 0)
            return;
        int textWidth
            = DAT_TextManagerObject.computeTextWidth(DAT_GameSynchronyState.DAT_PlayerNames[DAT_00df5530], 16);
        if (blendStrength == 0) {
            int halfWidth = textWidth / 2;
            DAT_TextManagerObject.renderInGameTextWithShadow(DAT_GameSynchronyState.DAT_PlayerNames[DAT_00df5530],
                posX + 40, posY, OpenSHC::Text::TTA_CENTER, Rendering::Colors::COL_C2F0EB, 0, 16, FALSE, 0);
            // the width variable holds the player from here on
            textWidth = DAT_00df5530;
            posX += -48 - halfWidth;
            int aiIndex = 0;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[textWidth] == -1) {
                aiIndex = DAT_GameSynchronyState.currentAIArray[textWidth];
            }
            int iconY = posY - 38;
            DAT_TextureRenderCoreObject.renderGM(
                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, DAT_00df5530 + 546, posX, iconY);
            if (aiIndex == 0) {
                if (DAT_GameCore.lordIcons[DAT_00df5530] == 0) {
                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 539, posX, iconY);
                } else if (DAT_GameCore.lordIcons[DAT_00df5530] == 1) {
                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 540, posX, iconY);
                } else if (0 < DAT_TextureRenderCoreObject.bitmapFaceSizes[DAT_00df5530 + 19]) {
                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 541, posX, iconY);
                    DAT_TextureRenderCoreObject.drawBitmapFace(DAT_00df5530 + 19, posX + 4, posY - 34);
                }
            } else {
                DAT_TextureRenderCoreObject.renderGM(
                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, aiIndex + 522, posX, iconY);
            }
            int playerGroup = DAT_GameState.mapAndTime.playerGroupArray[DAT_00df5530];
            if (playerGroup <= 0)
                return;
            DAT_TextureRenderCoreObject.renderGM(
                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, playerGroup * 2 + 493, posX + 76, iconY);
        } else {
            int halfWidth = textWidth / 2;
            DAT_TextManagerObject.renderInGameTextWithShadow(DAT_GameSynchronyState.DAT_PlayerNames[DAT_00df5530],
                posX + 40, posY, OpenSHC::Text::TTA_CENTER, Rendering::Colors::COL_C2F0EB, 0, 16, FALSE,
                (int)(blendStrength));
            // the player, as above
            textWidth = DAT_00df5530;
            posX += -48 - halfWidth;
            int aiIndex = 0;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[textWidth] == -1) {
                aiIndex = DAT_GameSynchronyState.currentAIArray[textWidth];
            }
            // Match-driven: three equal arms, the two tests keep posX in front of blendStrength for the registers
            int iconY;
            if (posX == 1234567) {
                iconY = posY - 38;
            } else if (posX == 7654321) {
                iconY = posY - 38;
            } else {
                iconY = posY - 38;
            }
            DAT_TextureRenderCoreObject.renderGMWithBlending(
                OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, DAT_00df5530 + 546, posX, iconY, (int)(blendStrength));
            if (aiIndex == 0) {
                if (DAT_GameCore.lordIcons[DAT_00df5530] == 0) {
                    DAT_TextureRenderCoreObject.renderGMWithBlending(
                        OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 539, posX, iconY, (int)(blendStrength));
                } else if (DAT_GameCore.lordIcons[DAT_00df5530] == 1) {
                    DAT_TextureRenderCoreObject.renderGMWithBlending(
                        OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 540, posX, iconY, (int)(blendStrength));
                } else if (0 < DAT_TextureRenderCoreObject.bitmapFaceSizes[DAT_00df5530 + 19]) {
                    DAT_TextureRenderCoreObject.renderGMWithBlending(
                        OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 541, posX, iconY, (int)(blendStrength));
                    DAT_TextureRenderCoreObject.drawBitmapFaceWithBlend(
                        DAT_00df5530 + 19, posX + 4, posY - 34, (int)(blendStrength));
                }
            } else {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, aiIndex + 522, posX, iconY, (int)(blendStrength));
            }
            int playerGroup = DAT_GameState.mapAndTime.playerGroupArray[DAT_00df5530];
            if (playerGroup <= 0)
                return;
            DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                playerGroup * 2 + 493, posX + 76, iconY, (int)(blendStrength));
        }
    }
}
}
