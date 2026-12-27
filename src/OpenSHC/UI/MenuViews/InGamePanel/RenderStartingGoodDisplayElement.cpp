#include "../InGamePanel.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00433FE0
        // FUNCTION: STRONGHOLDCRUSADER 0x00433DA0
        void InGamePanel::RenderStartingGoodDisplayElement(int posX, int posY, DWORD elementState)
        {
            // zeroed before the early returns, as the original does
            int startGoodsCount = 0;
            if (DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                return;
            }
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR) {
                return;
            }
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CUSTOM_MAP
                && DAT_MapPropertiesState.SEC_U3_MapType2_1 == OpenSHC::Map::MT_SIEGE
                && DAT_GameSynchronyState.currentPlayerSlotID == 2) {
                return;
            }
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordKilledByPlayerID
                    != 0) {
                    return;
                }
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState != 0) {
                    return;
                }
                if (DAT_GameState.areActivePlayersMostlySameTeam()) {
                    return;
                }
            }
            if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY || DAT_GameCore.mapU4Int0 == 0) {
                if (OpenSHC::UI::DisplayElements::GetIfDisplayElementStateNotZero(
                        OpenSHC::UI::Enums::DEID_TIME_UNTIL_VICTORY)
                    || OpenSHC::UI::DisplayElements::GetIfDisplayElementStateNotZero(
                        OpenSHC::UI::Enums::DEID_TIME_UNTIL_DEFEAT)) {
                    posY += 50;
                }
            } else {
                posY += 70;
            }
            int const playerSlotID = DAT_GameSynchronyState.currentPlayerSlotID;
            for (int i = 0; i < countof(DAT_GameState.playerDataArray[0].startResources); ++i) {
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].startResources[i] != 0) {
                    ++startGoodsCount;
                }
            }
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION) {
                if (startGoodsCount == 0) {
                    return;
                }
            } else if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].goodsBannerScrollX = 0;
                DAT_GameState.playerDataArray[playerSlotID].goodsPopupType = 0;
                DAT_GameState.playerDataArray[playerSlotID].textYOffset = 0;
            } else if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].goodsBannerScrollX = 2000;
                DAT_GameState.playerDataArray[playerSlotID].textYOffset = 30;
            }
            int const goodsPopupState = DAT_GameState.playerDataArray[playerSlotID].goodsPopupType;
            if (goodsPopupState != 0) {
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                    // "Available Goods"
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_STARTUP, 1), posX,
                        posY + 5, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 17, FALSE, 0);
                } else if (goodsPopupState == 1) {
                    // "Starting goods"
                    DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(OpenSHC::DE::SHCDE::TEXT_STARTUP, 0,
                        posX, posY + 30, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 17, FALSE);
                } else if (goodsPopupState == 2) {
                    // "Captured goods"
                    DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(OpenSHC::DE::SHCDE::TEXT_STARTUP, 2,
                        posX, posY + 30, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 17, FALSE);
                }
                // the slot is read again after the text calls, as the original does
                int const scrolledPlayerSlotID = DAT_GameSynchronyState.currentPlayerSlotID;
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].goodsBannerScrollX += 2;
                int const scrollIconIndex = DAT_GameState.playerDataArray[scrolledPlayerSlotID].goodsBannerScrollX >> 2;
                int const scrollX = DAT_GameState.playerDataArray[scrolledPlayerSlotID].goodsBannerScrollX - 40;
                if (scrollX < DAT_WindowAndDirectDraw.resolutionX) {
                    DAT_TextureRenderCoreObject.renderGM(
                        OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 204 + scrollIconIndex % 6, scrollX + posX, posY);
                } else if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT) {
                    DAT_GameState.playerDataArray[scrolledPlayerSlotID].goodsBannerScrollX = 0;
                    DAT_GameState.playerDataArray[scrolledPlayerSlotID].goodsPopupType = 0;
                }
            } else {
                int const remainingTextYOffset = DAT_GameState.playerDataArray[playerSlotID].textYOffset;
                if (remainingTextYOffset != 0) {
                    DAT_GameState.playerDataArray[playerSlotID].textYOffset = remainingTextYOffset - 1;
                }
            }
            int goodsRowY = 0;
            for (int goodIndex = 0; goodIndex < countof(DAT_GameState.playerDataArray[0].startResources); ++goodIndex) {
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].startResources[goodIndex]
                    == 0) {
                    continue;
                }
                // two pictures per good from 141
                int const goodGMFrame = goodIndex * 2 + 141;
                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, goodGMFrame,
                    (posX
                        - DAT_GMImageHeaders
                                .imh[GMFirstPictureIndex[OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2] + goodGMFrame - 1]
                                .width
                            / 2)
                        + 12,
                    (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].textYOffset
                        - DAT_GMImageHeaders
                                .imh[GMFirstPictureIndex[OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2] + goodGMFrame - 1]
                                .height
                            / 2)
                        + goodsRowY + 12 + posY);
                DAT_TextManagerObject.renderNumberWithShadow(
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].startResources[goodIndex],
                    posX + 30,
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].textYOffset + goodsRowY
                        + 6 + posY,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE, 0);
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].goodsPopupType != 0) {
                    int const labelY
                        = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].textYOffset
                        + goodsRowY + 6 + posY;
                    int const labelX = posX + 34;
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GOODS, goodIndex),
                        labelX, labelY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE,
                        0);
                }
                goodsRowY += 30;
            }
        }

    }
}
}
