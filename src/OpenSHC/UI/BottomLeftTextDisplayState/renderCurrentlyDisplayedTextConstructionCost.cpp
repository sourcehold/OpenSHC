#include "../BottomLeftTextDisplayState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/InGamePanel.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/UI/Enums/BuildMenuTabType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00ee1090.hpp"
#include "OpenSHC/Globals/DAT_00ee1094.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_TroopDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace UI {

    using namespace OpenSHC::DE::SHCDE;
    using namespace OpenSHC::Text;
    using namespace OpenSHC::Game::Resources;

    // FUNCTION: STRONGHOLDCRUSADER 0x004F4F60
    void BottomLeftTextDisplayState::renderCurrentlyDisplayedTextConstructionCost(int param_1)
    {
        int const activeMenuTab = DAT_GameCore.activeMenuTab.tabType;
        int const menuViewType = DAT_GameCore.currentMenuViewType;
        if (param_1 == 0 && menuViewType == Enums::MVT_BUILDING_AND_STATUS_MENU
            && (activeMenuTab == Enums::BASMTT_BARRACKS_OR_MPMENU_MODEM
                || activeMenuTab == Enums::BASMTT_MERCENARYPOST)) {
            return;
        }
        if (this->currentlyDisplayedTextIsDisplayedUnk == 0) {
            return;
        }
        if (this->currentlyDisplayedTextIsDisplayedUnk != 6 && this->currentlyDisplayedTextIsDisplayedUnk != 12
            && this->currentlyDisplayedTextIsDisplayedUnk != 7 && this->currentlyDisplayedTextIsDisplayedUnk != 13) {
            DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            DAT_ButtonX += DAT_ViewportRenderState.viewportState.currentCameraOffsetX;
            DAT_ButtonY += DAT_ViewportRenderState.viewportState.currentCameraOffsetY;
        }
        if (menuViewType == Enums::MVT_BUILD_MENU && activeMenuTab == Enums::BMTT_SOLDIERS) {
            DAT_ButtonX += 130;
            DAT_ButtonY -= 2;
        }
        switch (this->currentlyDisplayedTextIsDisplayedUnk) {
        case 6: {
            int const unitIndex = this->currentlyDisplayedUnktextExtraObject.unitsAndWeaponsType;
            if (unitIndex < 10) {
                if (DAT_GameState.mapAndTime.euroRecruitable[unitIndex] == 0) {
                    break;
                }
                DAT_TextManagerObject.renderText((eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                    this->currentlyDisplayedUnkTextNumInGroup_0x8, DAT_ButtonX + 260, DAT_ButtonY, TTA_CENTER,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE);
                if (DAT_GameSynchronyState.currentGameMode != 0 && DAT_GameSynchronyState.skirmishTroopsCostGold == 0) {
                    break;
                }
                DAT_TextManagerObject.renderText((eTextSections)22, 2, DAT_ButtonX, DAT_ButtonY, TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE);
                DAT_TextManagerObject.renderNumber(
                    DAT_TroopDefinedData
                        .BarracksUnitCost[this->currentlyDisplayedUnktextExtraObject.unitsAndWeaponsType],
                    DAT_ButtonX + 6, DAT_ButtonY, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderGM(
                    GM_INTERFACE_ICONS2, 124, DAT_TextManagerObject.currentXOffset_0x0 + DAT_ButtonX + 10, DAT_ButtonY);
            } else {
                if (DAT_GameState.mapAndTime.euroRecruitable[unitIndex - 10] == 0) {
                    break;
                }
                DAT_TextManagerObject.renderText((eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                    this->currentlyDisplayedUnkTextNumInGroup_0x8, DAT_ButtonX, DAT_ButtonY, TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE);
            }
            break;
        }
        case 12:
            if (this->currentlyDisplayedUnktextExtraObject.unitsAndWeaponsType >= 10) {
                break;
            }
            DAT_TextManagerObject.renderText((eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                this->currentlyDisplayedUnkTextNumInGroup_0x8, DAT_ButtonX + 260, DAT_ButtonY + 152, TTA_CENTER,
                OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE);
            if (DAT_GameSynchronyState.currentGameMode != 0 && DAT_GameSynchronyState.skirmishTroopsCostGold == 0) {
                break;
            }
            DAT_TextManagerObject.renderText((eTextSections)22, 2, DAT_ButtonX + 10, DAT_ButtonY + 152, TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE);
            DAT_TextManagerObject.renderNumber(
                DAT_TroopDefinedData.NonEuroUnitCost[this->currentlyDisplayedUnktextExtraObject.unitsAndWeaponsType],
                DAT_ButtonX + 16, DAT_ButtonY + 152, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_TextureRenderCoreObject.renderGM(GM_INTERFACE_ICONS2, 124,
                DAT_TextManagerObject.currentXOffset_0x0 + DAT_ButtonX + 20, DAT_ButtonY + 152);
            break;
        case 13:
            if (menuViewType == Enums::MVT_LOBBY_MENU && DAT_MenuModalComposition1.activeModalDialogID == -1
                && DAT_TextManagerObject.gameLanguage != 0 && DAT_TextManagerObject.gameLanguage != 1) {
                DAT_TextManagerObject.renderMultilineText3Unk(
                    (eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                    this->currentlyDisplayedUnkTextNumInGroup_0x8, DAT_ButtonX - 50, DAT_ButtonY, DAT_ButtonW + 100,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, 0);
            } else {
                DAT_TextManagerObject.renderMultilineText3Unk(
                    (eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                    this->currentlyDisplayedUnkTextNumInGroup_0x8, DAT_ButtonX, DAT_ButtonY, DAT_ButtonW,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, 0);
            }
            break;
        case 1:
            if (this->currentlyDisplayedUnkTextGroupIndex_0x4 == 8
                && this->currentlyDisplayedUnkTextNumInGroup_0x8 == 202) {
                this->currentlyDisplayedUnkTextNumInGroup_0x8 = DAT_00ee1090;
            }
            if (this->currentlyDisplayedUnkTextGroupIndex_0x4 == 8
                && this->currentlyDisplayedUnkTextNumInGroup_0x8 == 291) {
                this->currentlyDisplayedUnkTextNumInGroup_0x8 = DAT_00ee1094;
            }
            if (this->currentlyDisplayedUnkTextGroupIndex_0x4 == 77) {
                int const height = DAT_TextManagerObject.renderMultilineText2(
                    (eTextSections)77, this->currentlyDisplayedUnkTextNumInGroup_0x8, 480, 18);
                DAT_TextManagerObject.renderMultilineText3Unk(
                    (eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                    this->currentlyDisplayedUnkTextNumInGroup_0x8, DAT_ButtonX, DAT_ButtonY - height + 24, 480,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, 0);
            } else {
                DAT_TextManagerObject.renderText((eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                    this->currentlyDisplayedUnkTextNumInGroup_0x8, DAT_ButtonX, DAT_ButtonY, TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE);
            }
            break;
        case 10:
            this->currentlyDisplayedUnkTextNumInGroup_0x8 = DAT_RenderingDefinedData.field_0x525a4[DAT_UnitsState
                    .selectionSlots[this->currentlyDisplayedUnktextExtraObject.unitsAndWeaponsType]];
            if (this->currentlyDisplayedUnkTextNumInGroup_0x8 != 0) {
                DAT_TextManagerObject.renderText((eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                    this->currentlyDisplayedUnkTextNumInGroup_0x8, DAT_ButtonX, DAT_ButtonY, TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE);
            }
            break;
        case 7:
            if (DAT_MenuModalComposition1.activeModalDialogID == -1) {
                if (this->currentlyDisplayedUnkTextNumInGroup_0x8 >= 310
                    && this->currentlyDisplayedUnkTextNumInGroup_0x8 <= 313) {
                    int const height = DAT_TextManagerObject.renderMultilineText2(
                        (eTextSections)7, this->currentlyDisplayedUnkTextNumInGroup_0x8 - 309, DAT_ButtonW, 18);
                    DAT_TextManagerObject.field_0x24 = 1;
                    DAT_TextManagerObject.renderMultilineText3Unk((eTextSections)7,
                        this->currentlyDisplayedUnkTextNumInGroup_0x8 - 309, DAT_ButtonX, DAT_ButtonY, DAT_ButtonW,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 18, 0);
                    DAT_TextManagerObject.field_0x24 = 1;
                    DAT_TextManagerObject.renderMultilineText3Unk((eTextSections)250,
                        this->currentlyDisplayedUnkTextNumInGroup_0x8 - 301, DAT_ButtonX, DAT_ButtonY + height,
                        DAT_ButtonW, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 18, 0);
                    break;
                }
                DAT_TextManagerObject.field_0x24 = 1;
                if (this->currentlyDisplayedUnkTextGroupIndex_0x4 == 8
                    && this->currentlyDisplayedUnkTextNumInGroup_0x8 == 229 && DAT_GameCore.directDrawStatus < 1792) {
                    DAT_TextManagerObject.renderMultilineText3Unk(
                        (eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4, 344, DAT_ButtonX, DAT_ButtonY,
                        DAT_ButtonW, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 18, 0);
                } else {
                    DAT_TextManagerObject.renderMultilineText3Unk(
                        (eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                        this->currentlyDisplayedUnkTextNumInGroup_0x8, DAT_ButtonX, DAT_ButtonY, DAT_ButtonW,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 17, 0);
                }
            } else {
                this->currentlyDisplayedTextIsDisplayedUnk = 0;
            }
            break;
        case 5:
            DAT_TextManagerObject.renderText((eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                this->currentlyDisplayedUnkTextNumInGroup_0x8, DAT_ButtonX, DAT_ButtonY, TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE);
            break;
        case 2: {
            Map::Buildings::BuildingType const buildingType
                = DAT_BuildingsState.convertCommandBuildingTypeToBuildingType(
                    this->currentlyDisplayedUnktextExtraObject.buildingType);
            int stone = DAT_BuildingsState.buildingCosts[buildingType].requiredStone_0x4;
            int wood = DAT_BuildingsState.buildingCosts[buildingType].requiredWood;
            int iron = DAT_BuildingsState.buildingCosts[buildingType].requiredIron_0x8;
            int pitch = DAT_BuildingsState.buildingCosts[buildingType].requiredPitch_0xc;
            int gold = DAT_BuildingsState.buildingCosts[buildingType].requiredGold;
            int const playerID = DAT_GameSynchronyState.currentPlayerSlotID;
            int stoneOwned = DAT_GameState.playerDataArray[playerID].currentResources[RT_STONE];
            int goldOwned = DAT_GameState.playerDataArray[playerID].currentResources[RT_GOLD];
            if (DAT_BuildingsState.hasLessWoodThanTheCostOfAWoodcuttersHutAndNoWoodcutters(playerID, buildingType)
                != 0) {
                wood = 0;
            }
            if (DAT_GameCore.gameMode_2 == Game::GM_EDITOR) {
                iron = 0;
                gold = 0;
                pitch = 0;
                stone = 0;
                wood = 0;
            } else if (DAT_GameCore.gameMode_2 == Game::GM_SIEGE_THAT) {
                goldOwned
                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].startResources[RT_GOLD];
                stoneOwned = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                 .startResources[RT_STONE];
                pitch = 0;
                iron = 0;
                wood = 0;
                DAT_BuildingsState.getBuildingCost(
                    this->currentlyDisplayedUnktextExtraObject.buildingType, &stone, &gold);
            }
            DAT_TextManagerObject.renderText((eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                this->currentlyDisplayedUnkTextNumInGroup_0x8, DAT_ButtonX, DAT_ButtonY, TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE);
            int offset = 30;
            if (wood != 0) {
                DAT_TextManagerObject.renderNumber2(wood, DAT_ButtonX + offset, DAT_ButtonY, TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                offset += 2;
                DAT_TextureRenderCoreObject.renderGM(GM_INTERFACE_ICONS2, 126,
                    DAT_TextManagerObject.currentXOffset_0x0 + DAT_ButtonX + offset, DAT_ButtonY - 6);
                offset += 32;
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_close_005a2778, DAT_ButtonX + offset,
                    DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                DAT_TextManagerObject.renderNumber2(
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].currentResources[RT_WOOD],
                    DAT_ButtonX + offset, DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE,
                    0);
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_open_005a2774, DAT_ButtonX + offset,
                    DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                offset += 30;
            }
            if (stone != 0) {
                DAT_TextManagerObject.renderNumber2(stone, DAT_ButtonX + offset, DAT_ButtonY, TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                offset += 2;
                DAT_TextureRenderCoreObject.renderGM(GM_INTERFACE_ICONS2, 123,
                    DAT_TextManagerObject.currentXOffset_0x0 + DAT_ButtonX + offset, DAT_ButtonY - 4);
                offset += 32;
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_close_005a2778, DAT_ButtonX + offset,
                    DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                DAT_TextManagerObject.renderNumber2(stoneOwned, DAT_ButtonX + offset, DAT_ButtonY, TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_open_005a2774, DAT_ButtonX + offset,
                    DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                offset += 30;
            }
            if (iron != 0) {
                DAT_TextManagerObject.renderNumber2(iron, DAT_ButtonX + offset, DAT_ButtonY, TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                offset += 2;
                DAT_TextureRenderCoreObject.renderGM(GM_INTERFACE_ICONS2, 125,
                    DAT_TextManagerObject.currentXOffset_0x0 + DAT_ButtonX + offset, DAT_ButtonY - 4);
                offset += 32;
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_close_005a2778, DAT_ButtonX + offset,
                    DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                DAT_TextManagerObject.renderNumber2(
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].currentResources[RT_IRON],
                    DAT_ButtonX + offset, DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE,
                    0);
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_open_005a2774, DAT_ButtonX + offset,
                    DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                offset += 30;
            }
            if (pitch != 0) {
                DAT_TextManagerObject.renderNumber2(pitch, DAT_ButtonX + offset, DAT_ButtonY, TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                offset += 2;
                DAT_TextureRenderCoreObject.renderGM(GM_INTERFACE_ICONS2, 155,
                    DAT_TextManagerObject.currentXOffset_0x0 + DAT_ButtonX + offset, DAT_ButtonY - 10);
                offset += 26;
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_close_005a2778, DAT_ButtonX + offset,
                    DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                DAT_TextManagerObject.renderNumber2(
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .currentResources[RT_PITCH],
                    DAT_ButtonX + offset, DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE,
                    0);
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_open_005a2774, DAT_ButtonX + offset,
                    DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                offset += 10;
            }
            if (gold != 0) {
                DAT_TextManagerObject.renderNumber2(gold, DAT_ButtonX + offset, DAT_ButtonY, TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                offset += 2;
                DAT_TextureRenderCoreObject.renderGM(GM_INTERFACE_ICONS2, 124,
                    DAT_TextManagerObject.currentXOffset_0x0 + DAT_ButtonX + offset, DAT_ButtonY + 6);
                offset += 32;
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_close_005a2778, DAT_ButtonX + offset,
                    DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                DAT_TextManagerObject.renderNumber2(goldOwned, DAT_ButtonX + offset, DAT_ButtonY, TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_open_005a2774, DAT_ButtonX + offset,
                    DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            }
            break;
        }
        case 4:
            DAT_TextManagerObject.renderText((eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                this->currentlyDisplayedUnkTextNumInGroup_0x8, DAT_ButtonX, DAT_ButtonY, TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE);
            DAT_TextureRenderCoreObject.renderGM(
                GM_INTERFACE_ICONS2, 123, DAT_TextManagerObject.currentXOffset_0x0 + DAT_ButtonX + 30, DAT_ButtonY - 4);
            DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_close_005a2778, DAT_ButtonX + 62, DAT_ButtonY,
                TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            if (DAT_GameCore.gameMode_2 == Game::GM_SIEGE_THAT) {
                DAT_TextManagerObject.renderNumber2(
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].startResources[RT_STONE],
                    DAT_ButtonX + 62, DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            } else {
                DAT_TextManagerObject.renderNumber2(
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .currentResources[RT_STONE],
                    DAT_ButtonX + 62, DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            }
            DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_open_005a2774, DAT_ButtonX + 62, DAT_ButtonY,
                TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            break;
        case 9:
            DAT_TextManagerObject.renderText((eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                this->currentlyDisplayedUnkTextNumInGroup_0x8, DAT_ButtonX, DAT_ButtonY, TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE);
            DAT_TextureRenderCoreObject.renderGM(
                GM_INTERFACE_ICONS2, 126, DAT_TextManagerObject.currentXOffset_0x0 + DAT_ButtonX + 30, DAT_ButtonY - 4);
            DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_close_005a2778, DAT_ButtonX + 62, DAT_ButtonY,
                TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumber2(
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].currentResources[RT_WOOD],
                DAT_ButtonX + 62, DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_open_005a2774, DAT_ButtonX + 62, DAT_ButtonY,
                TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            break;
        case 11: {
            int cost = 0;
            switch (this->currentlyDisplayedUnktextExtraObject.unitsAndWeaponsType) {
            case 0:
            case 2:
                cost = 30;
                break;
            case 1:
                cost = 4;
                break;
            case 3:
                cost = 10;
                break;
            }
            DAT_TextManagerObject.renderText((eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                this->currentlyDisplayedUnkTextNumInGroup_0x8, DAT_ButtonX, DAT_ButtonY, TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE);
            DAT_TextManagerObject.renderNumber2(
                cost, DAT_ButtonX + 30, DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            DAT_TextureRenderCoreObject.renderGM(
                GM_INTERFACE_ICONS2, 124, DAT_TextManagerObject.currentXOffset_0x0 + DAT_ButtonX + 32, DAT_ButtonY - 4);
            DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_close_005a2778, DAT_ButtonX + 64, DAT_ButtonY,
                TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumber2(
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].currentResources[RT_GOLD],
                DAT_ButtonX + 64, DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_open_005a2774, DAT_ButtonX + 64, DAT_ButtonY,
                TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            break;
        }
        case 3: {
            int const scroll = this->countdown / 15 + DAT_ButtonW;
            if (this->currentlyDisplayedUnkTextNumInGroup_0x8 == 1) {
                DAT_TextManagerObject.setTextClipRange(DAT_ButtonX + 20, DAT_ButtonX + DAT_ButtonW);
                int const crowding = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].crowding;
                int textOffset;
                if (crowding <= 30) {
                    textOffset = 2;
                } else {
                    textOffset = crowding <= 70;
                }
                DAT_TextManagerObject.renderText((eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                    this->currentlyDisplayedUnkTextNumInGroup_0x8 + textOffset, DAT_ButtonX + scroll, DAT_ButtonY,
                    TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE);
                int percentage;
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].currentPopulation == 0) {
                    percentage = 0;
                } else {
                    int const crowdingNow
                        = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].crowding;
                    if (crowdingNow <= 100) {
                        percentage = 0;
                    } else if (crowdingNow <= 120) {
                        percentage = -50;
                    } else if (crowdingNow <= 140) {
                        percentage = -100;
                    } else if (crowdingNow <= 160) {
                        percentage = -150;
                    } else if (crowdingNow <= 180) {
                        percentage = -200;
                    } else {
                        percentage = -250;
                    }
                }
                int const percentageX = DAT_TextManagerObject.currentXOffset_0x0 + DAT_ButtonX + scroll + 28;
                if (percentageX + 20 > DAT_TextManagerObject.textClipMin
                    && percentageX < DAT_TextManagerObject.textClipMax) {
                    OpenSHC::UI::MenuViews::InGamePanel::TransformAndRenderPercentage(
                        percentageX, DAT_ButtonY, percentage, FALSE);
                }
                DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                    IO::Graphics::GID_INTERFACE_ICONS_2, 206, 124, 578, IO::Graphics::GID_INTERFACE_ICONS_2, 208, 0);
                DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                    IO::Graphics::GID_INTERFACE_ICONS_2, 207, 522, 578, IO::Graphics::GID_INTERFACE_ICONS_2, 209, 0);
                if (scroll < -300) {
                    this->countdown = 0;
                }
                DAT_TextManagerObject.resetTextClipRange();
            } else if (this->currentlyDisplayedUnkTextNumInGroup_0x8 == 4) {
                int textOffset;
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].storedPopularityPercent
                    > DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].popularity) {
                    textOffset = 0;
                } else if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                               .storedPopularityPercent
                    < DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].popularity) {
                    textOffset = 2;
                } else {
                    textOffset = 1;
                }
                DAT_TextManagerObject.renderText((eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                    textOffset + 4, DAT_ButtonX, DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18,
                    FALSE);
            }
            break;
        }
        case 8: {
            int const woodCost = DAT_BuildingsState.INT_SelectedBuildingStoneWoodCost;
            int const stoneCost = DAT_BuildingsState.INT_SelectedBuildingStoneRepairCost;
            DAT_TextManagerObject.renderText((eTextSections)this->currentlyDisplayedUnkTextGroupIndex_0x4,
                this->currentlyDisplayedUnkTextNumInGroup_0x8, DAT_ButtonX, DAT_ButtonY, TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE);
            int offset = 30;
            if (woodCost != 0) {
                DAT_TextManagerObject.renderNumber2(woodCost, DAT_ButtonX + offset, DAT_ButtonY, TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                offset += 2;
                DAT_TextureRenderCoreObject.renderGM(GM_INTERFACE_ICONS2, 126,
                    DAT_TextManagerObject.currentXOffset_0x0 + DAT_ButtonX + offset, DAT_ButtonY - 6);
                offset += 32;
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_close_005a2778, DAT_ButtonX + offset,
                    DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                DAT_TextManagerObject.renderNumber2(
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].currentResources[RT_WOOD],
                    DAT_ButtonX + offset, DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE,
                    0);
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_open_005a2774, DAT_ButtonX + offset,
                    DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                offset += 30;
            }
            if (stoneCost != 0) {
                DAT_TextManagerObject.renderNumber2(stoneCost, DAT_ButtonX + offset, DAT_ButtonY, TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                offset += 2;
                DAT_TextureRenderCoreObject.renderGM(GM_INTERFACE_ICONS2, 123,
                    DAT_TextManagerObject.currentXOffset_0x0 + DAT_ButtonX + offset, DAT_ButtonY - 4);
                offset += 32;
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_close_005a2778, DAT_ButtonX + offset,
                    DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                DAT_TextManagerObject.renderNumber2(
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .currentResources[RT_STONE],
                    DAT_ButtonX + offset, DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE,
                    0);
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_open_005a2774, DAT_ButtonX + offset,
                    DAT_ButtonY, TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            }
            break;
        }
        }
        DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
    }

} // namespace UI
} // namespace OpenSHC
