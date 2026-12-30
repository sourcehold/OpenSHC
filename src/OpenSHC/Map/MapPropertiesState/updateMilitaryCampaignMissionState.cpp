#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Map/MapPropertiesStateConstants.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition3.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C23F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004C2280
    void MapPropertiesState::updateMilitaryCampaignMissionState()
    {
        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState != 0) {
            if (DAT_BinkControlState.binkObjPtrArray[1] == 0 && DAT_VideoBikQueue.storedMessages_0x924 == 0) {
                DAT_GameState.mapAndTime.gameEndCountdown -= 1;
            }
            if (DAT_GameState.mapAndTime.gameEndCountdown == 0) {
                DAT_VideoBikQueue.storedMessages_0x924 = 0;
                DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                DAT_MenuModalComposition2.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                DAT_MenuModalComposition3.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                DAT_MenuTextInputState.savedTextArrayIndex = 9;
                DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                if (DAT_GameCore.gameMode_2 == 0) {
                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState == 1) {
                        DAT_GameCore.incrementMissionProgress();
                        DAT_GameCore.section1066 = 2;
                    }
                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState == 2) {
                        DAT_GameCore.switchToMenuView(UI::Enums::MVT_GAME_LOST, 0);
                        DAT_GameCore.section1066 = 0;
                    }
                    UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                        UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 0);
                }
                UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                    UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 0);
            }
            return;
        }
        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordKilledByPlayerID != 0) {
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState = 2;
            DAT_UnitsState.holdBackAllAIPlayers();
            DAT_GameState.mapAndTime.gameEndCountdown = 240;
            if (DAT_GameCore.gameMode_2 == 2 && DAT_MapPropertiesState.SEC_U3_MapType2_1 == 0) {
                DAT_GameState.mapAndTime.gameEndCountdown = 640;
            }
            UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 2);
            if (DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab == UI::Enums::BMTT_SOLDIERS
                || DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab == 62) {
                DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab = DAT_GameCore.tabTypeSiegeSubset;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0);
            }
            DAT_TileMapState.currentMapperCommand = Map::M_MAPPER_NULL;
            if (DAT_UnitsState.totalUnitsInSelection > 0) {
                DAT_UnitsState.deselectAllUnitsOneByOne();
                DAT_UnitsState.queueEscapeCommand();
                DAT_MouseState.resetMouseCursorState();
            }
            return;
        }
        bool missionWon = false;
        if (DAT_GameCore.missionNumber1to20 == 16) {
            if (DAT_GameState.mapAndTime.militaryCampaignStage == 0) {
                int hits = 0;
                for (int i = 1; i < countof(DAT_GameState.mapAndTime.emenyHitArray); ++i) {
                    hits += DAT_GameState.mapAndTime.emenyHitArray[i];
                }
                if (hits >= MCHT_MISSION_16_ENEMY_HITS) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 1;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 1),
                        (char*)S_GOOD_SOLDIER_NERVOUS_BIK_005AA81C, (char*)S_AP_MILIT21_WAV_005AAA58);
                    DAT_GameState.mapAndTime.yearCopy = DAT_GameState.mapAndTime.year;
                    DAT_GameState.mapAndTime.monthCopy = DAT_GameState.mapAndTime.month + 3;
                    if (DAT_GameState.mapAndTime.month >= 12) {
                        DAT_GameState.mapAndTime.month -= 12;
                        DAT_GameState.mapAndTime.year += 1;
                    }
                }
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 3;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 1) {
                if (DAT_GameState.mapAndTime.month == DAT_GameState.mapAndTime.monthCopy
                    && DAT_GameState.mapAndTime.year == DAT_GameState.mapAndTime.yearCopy) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 2;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 2),
                        (char*)S_GOOD_SOLDIER_NERVOUS_BIK_005AA81C, (char*)S_AP_MILIT22_WAV_005AAA48);
                    this->spawnAttackWaveForPlayer(
                        2, 24, MCWV_MISSION_16_SPEARMEN, 75, MCWV_MISSION_16_ARABIAN_SWORDSMEN, 3);
                    DAT_GameState.playerDataArray[2].currentWaveRandomAttackingStrength = 0;
                    DAT_GameState.mapAndTime.yearCopy = DAT_GameState.mapAndTime.year;
                    DAT_GameState.mapAndTime.monthCopy = DAT_GameState.mapAndTime.month + 1;
                    if (DAT_GameState.mapAndTime.month >= 12) {
                        DAT_GameState.mapAndTime.month -= 12;
                        DAT_GameState.mapAndTime.year += 1;
                    }
                }
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 3;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 2) {
                if (DAT_GameState.mapAndTime.month == DAT_GameState.mapAndTime.monthCopy
                    && DAT_GameState.mapAndTime.year == DAT_GameState.mapAndTime.yearCopy) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 3;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 3),
                        (char*)S_BAD_ARAB_TAUNT_BIK_005A7D2C, (char*)S_AP_MILIT23_WAV_005AAA38);
                }
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 3;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 4) {
                if ((DAT_GameState.mapAndTime.month == DAT_GameState.mapAndTime.monthCopy
                        && DAT_GameState.mapAndTime.year == DAT_GameState.mapAndTime.yearCopy)
                    || DAT_GameState.mapAndTime.year > DAT_GameState.mapAndTime.yearCopy) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 5;
                    missionWon = true;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 3) {
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 4;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 4),
                        (char*)S_GOOD_SOLDIER_TAUNT_BIK_005AAA10, (char*)S_AP_MILIT24_WAV_005AAA28);
                    DAT_GameState.mapAndTime.yearCopy = DAT_GameState.mapAndTime.year;
                    DAT_GameState.mapAndTime.monthCopy = DAT_GameState.mapAndTime.month + 1;
                    if (DAT_GameState.mapAndTime.month >= 12) {
                        DAT_GameState.mapAndTime.month -= 12;
                        DAT_GameState.mapAndTime.year += 1;
                    }
                }
            }
        } else if (DAT_GameCore.missionNumber1to20 == 17) {
            if (DAT_GameState.mapAndTime.militaryCampaignStage == 0) {
                if (DAT_GameState.mapAndTime.month == DAT_GameState.mapAndTime.monthCopy
                    && DAT_GameState.mapAndTime.year == DAT_GameState.mapAndTime.yearCopy) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 1;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 5),
                        (char*)S_GOOD_SOLDIER_NERVOUS_BIK_005AA81C, (char*)S_AP_MILIT25_WAV_005AAA00);
                    DAT_GameState.mapAndTime.yearCopy = DAT_GameState.mapAndTime.year;
                    DAT_GameState.mapAndTime.monthCopy = DAT_GameState.mapAndTime.month + 2;
                    if (DAT_GameState.mapAndTime.month >= 12) {
                        DAT_GameState.mapAndTime.month -= 12;
                        DAT_GameState.mapAndTime.year += 1;
                    }
                }
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 5;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 1) {
                if (DAT_GameState.mapAndTime.month == DAT_GameState.mapAndTime.monthCopy
                    && DAT_GameState.mapAndTime.year == DAT_GameState.mapAndTime.yearCopy) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 2;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 6),
                        (char*)S_GOOD_SOLDIER_NERVOUS_BIK_005AA81C, (char*)S_AP_MILIT26_WAV_005AA9F0);
                    this->spawnAttackWaveForPlayer(2, 72, MCWV_MISSION_17_SLINGERS, 71, MCWV_MISSION_17_SLAVES, 3);
                    DAT_GameState.playerDataArray[2].currentWaveRandomAttackingStrength = 0;
                }
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 5;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 2) {
                if (DAT_GameState.playerDataArray[2].aiPlayerState == 4) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 3;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 7),
                        (char*)S_BAD_SOLDIER_TAUNT_BIK_005A7824, (char*)S_AP_MILIT27_WAV_005AA9E0);
                }
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 5;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 3) {
                if (DAT_GameState.playerDataArray[2].aiPlayerState == 8
                    || DAT_GameState.playerDataArray[2].aiPlayerState == 9) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 4;
                    DAT_GameState.mapAndTime.yearCopy = DAT_GameState.mapAndTime.year;
                    DAT_GameState.mapAndTime.monthCopy = DAT_GameState.mapAndTime.month + 2;
                    if (DAT_GameState.mapAndTime.month >= 12) {
                        DAT_GameState.mapAndTime.month -= 12;
                        DAT_GameState.mapAndTime.year += 1;
                    }
                }
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 5;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 4) {
                if (DAT_GameState.mapAndTime.month == DAT_GameState.mapAndTime.monthCopy
                    && DAT_GameState.mapAndTime.year == DAT_GameState.mapAndTime.yearCopy) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 5;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 8),
                        (char*)S_GOOD_SOLDIER_TAUNT_BIK_005AAA10, (char*)S_AP_MILIT28_WAV_005AA9D0);
                }
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 5;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 6) {
                if ((DAT_GameState.mapAndTime.month == DAT_GameState.mapAndTime.monthCopy
                        && DAT_GameState.mapAndTime.year == DAT_GameState.mapAndTime.yearCopy)
                    || DAT_GameState.mapAndTime.year > DAT_GameState.mapAndTime.yearCopy) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 7;
                    missionWon = true;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 5) {
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 6;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 9),
                        (char*)S_GOOD_SOLDIER_TAUNT_BIK_005AAA10, (char*)S_AP_MILIT29_WAV_005AA9C0);
                    DAT_GameState.mapAndTime.yearCopy = DAT_GameState.mapAndTime.year;
                    DAT_GameState.mapAndTime.monthCopy = DAT_GameState.mapAndTime.month + 1;
                    if (DAT_GameState.mapAndTime.month >= 12) {
                        DAT_GameState.mapAndTime.month -= 12;
                        DAT_GameState.mapAndTime.year += 1;
                    }
                }
            }
        } else if (DAT_GameCore.missionNumber1to20 == 18) {
            if (DAT_GameState.mapAndTime.militaryCampaignStage == 0) {
                if (DAT_GameState.mapAndTime.month == DAT_GameState.mapAndTime.monthCopy
                    && DAT_GameState.mapAndTime.year == DAT_GameState.mapAndTime.yearCopy) {
                    DAT_GameState.playerDataArray[2].currentWaveRandomAttackingStrength = 0;
                    DAT_GameState.playerDataArray[3].currentWaveRandomAttackingStrength = 0;
                    DAT_GameState.mapAndTime.militaryCampaignStage = 1;
                    DAT_GameState.playerDataArray[2].aiAttackCoordinationLevel = 1;
                    DAT_GameState.playerDataArray[3].aiAttackCoordinationLevel = 1;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 1) {
                if (DAT_GameState.playerDataArray[2].aiPlayerState >= 2
                    && DAT_GameState.playerDataArray[3].aiPlayerState >= 2) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 2;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 10),
                        (char*)S_GOOD_SOLDIER_NERVOUS_BIK_005AA81C, (char*)S_AP_MILIT30_WAV_005AA9B0);
                }
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0
                    && DAT_GameState.playerDataArray[3].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 3;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 2) {
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0
                    || DAT_GameState.playerDataArray[3].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 3;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 12),
                        (char*)S_GOOD_SOLDIER_TAUNT_BIK_005AAA10, (char*)S_AP_MILIT32_WAV_005AA9A0);
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 3) {
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0
                    && DAT_GameState.playerDataArray[3].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 4;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 13),
                        (char*)S_GOOD_SOLDIER_TAUNT_BIK_005AAA10, (char*)S_AP_MILIT33_WAV_005AA990);
                    DAT_GameState.mapAndTime.yearCopy = DAT_GameState.mapAndTime.year;
                    DAT_GameState.mapAndTime.monthCopy = DAT_GameState.mapAndTime.month + 1;
                    if (DAT_GameState.mapAndTime.month >= 12) {
                        DAT_GameState.mapAndTime.month -= 12;
                        DAT_GameState.mapAndTime.year += 1;
                    }
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 4) {
                if ((DAT_GameState.mapAndTime.month == DAT_GameState.mapAndTime.monthCopy
                        && DAT_GameState.mapAndTime.year == DAT_GameState.mapAndTime.yearCopy)
                    || DAT_GameState.mapAndTime.year > DAT_GameState.mapAndTime.yearCopy) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 5;
                    missionWon = true;
                }
            }
        } else if (DAT_GameCore.missionNumber1to20 == 19) {
            if (DAT_GameState.mapAndTime.militaryCampaignStage == 0) {
                if (DAT_GameState.mapAndTime.month == DAT_GameState.mapAndTime.monthCopy
                    && DAT_GameState.mapAndTime.year == DAT_GameState.mapAndTime.yearCopy) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 1;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 14),
                        (char*)S_BAD_SOLDIER_TAUNT_BIK_005A7824, (char*)S_AP_MILIT34_WAV_005AA980);
                    this->spawnAttackWaveForPlayer(
                        2, 70, MCWV_MISSION_19_ARABIAN_ARCHERS, 72, MCWV_MISSION_19_SLINGERS, 2);
                    DAT_GameState.playerDataArray[2].currentWaveRandomAttackingStrength = 0;
                }
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0
                    && DAT_GameState.playerDataArray[3].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 5;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 1) {
                if (DAT_GameState.playerDataArray[2].aiPlayerState >= 2) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 2;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 15),
                        (char*)S_GOOD_SOLDIER_NERVOUS_BIK_005AA81C, (char*)S_AP_MILIT35_WAV_005AA970);
                }
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0
                    && DAT_GameState.playerDataArray[3].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 5;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 2) {
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 3;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 16),
                        (char*)S_GOOD_SOLDIER_TAUNT_BIK_005AAA10, (char*)S_AP_MILIT36_WAV_005AA960);
                    DAT_GameState.mapAndTime.emenyHitArray[3] = 0;
                }
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0
                    && DAT_GameState.playerDataArray[3].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 5;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 3) {
                if (DAT_GameState.mapAndTime.emenyHitArray[3] >= MCHT_MISSION_19_PLAYER_3_ENEMY_HITS) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 4;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 17),
                        (char*)S_GOOD_SOLDIER_TAUNT_BIK_005AAA10, (char*)S_AP_MILIT37_WAV_005AA950);
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 18),
                        (char*)S_BAD_SOLDIER_TAUNT_BIK_005A7824, (char*)S_AP_MILIT38_WAV_005AA940);
                }
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0
                    && DAT_GameState.playerDataArray[3].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 5;
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 4) {
                if (DAT_GameState.playerDataArray[3].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 5;
                    DAT_GameState.mapAndTime.yearCopy = DAT_GameState.mapAndTime.year;
                    DAT_GameState.mapAndTime.monthCopy = DAT_GameState.mapAndTime.month + 1;
                    if (DAT_GameState.mapAndTime.month >= 12) {
                        DAT_GameState.mapAndTime.month -= 12;
                        DAT_GameState.mapAndTime.year += 1;
                    }
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 5) {
                if ((DAT_GameState.mapAndTime.month == DAT_GameState.mapAndTime.monthCopy
                        && DAT_GameState.mapAndTime.year == DAT_GameState.mapAndTime.yearCopy)
                    || DAT_GameState.mapAndTime.year > DAT_GameState.mapAndTime.yearCopy) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 6;
                    missionWon = true;
                }
            }
        } else if (DAT_GameCore.missionNumber1to20 == 20) {
            BOOLEnum enemy3Down = FALSE;
            BOOLEnum enemy2Down = FALSE;
            BOOLEnum enemy4Down = FALSE;
            if (DAT_GameState.mapAndTime.militaryCampaignStage == 0) {
                if (DAT_GameState.mapAndTime.month == DAT_GameState.mapAndTime.monthCopy
                    && DAT_GameState.mapAndTime.year == DAT_GameState.mapAndTime.yearCopy) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 1;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 19),
                        (char*)S_GOOD_SOLDIER_NERVOUS_BIK_005AA81C, (char*)S_AP_MILIT39_WAV_005AA930);
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 1) {
                if (DAT_GameState.playerDataArray[3].lordKilledByPlayerID != 0) {
                    enemy3Down = TRUE;
                    if ((1 & DAT_GameState.mapAndTime.militaryCampaignFlags) == 0) {
                        DAT_GameState.mapAndTime.militaryCampaignFlags |= 1;
                        DAT_GameState.mapAndTime.yearCopy = DAT_GameState.mapAndTime.year;
                        DAT_GameState.mapAndTime.monthCopy = DAT_GameState.mapAndTime.month + 1;
                        if (DAT_GameState.mapAndTime.month >= 12) {
                            DAT_GameState.mapAndTime.month -= 12;
                            DAT_GameState.mapAndTime.year += 1;
                        }
                    } else if ((DAT_GameState.mapAndTime.militaryCampaignFlags & 16) == 0
                        && DAT_GameState.mapAndTime.month == DAT_GameState.mapAndTime.monthCopy
                        && DAT_GameState.mapAndTime.year == DAT_GameState.mapAndTime.yearCopy) {
                        DAT_VideoBikQueue.playEventVideoBik(
                            DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 20),
                            (char*)S_GOOD_SOLDIER_TAUNT_BIK_005AAA10, (char*)S_AP_MILIT40_WAV_005AA920);
                        DAT_GameState.mapAndTime.militaryCampaignFlags |= 16;
                    }
                }
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0) {
                    enemy2Down = TRUE;
                    if ((2 & DAT_GameState.mapAndTime.militaryCampaignFlags) == 0) {
                        DAT_GameState.mapAndTime.militaryCampaignFlags |= 2;
                        DAT_GameState.mapAndTime.yearCopy = DAT_GameState.mapAndTime.year;
                        DAT_GameState.mapAndTime.monthCopy = DAT_GameState.mapAndTime.month + 1;
                        if (DAT_GameState.mapAndTime.month >= 12) {
                            DAT_GameState.mapAndTime.month -= 12;
                            DAT_GameState.mapAndTime.year += 1;
                        }
                    } else if ((DAT_GameState.mapAndTime.militaryCampaignFlags & 32) == 0
                        && DAT_GameState.mapAndTime.month == DAT_GameState.mapAndTime.monthCopy
                        && DAT_GameState.mapAndTime.year == DAT_GameState.mapAndTime.yearCopy) {
                        if (DAT_GameState.playerDataArray[4].lordKilledByPlayerID == 0) {
                            DAT_VideoBikQueue.playEventVideoBik(
                                DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 21),
                                (char*)S_GOOD_SOLDIER_TAUNT_BIK_005AAA10, (char*)S_AP_MILIT41_WAV_005AA910);
                        }
                        DAT_GameState.mapAndTime.militaryCampaignFlags |= 32;
                    }
                }
                if (DAT_GameState.playerDataArray[4].lordKilledByPlayerID != 0) {
                    enemy4Down = TRUE;
                    if ((4 & DAT_GameState.mapAndTime.militaryCampaignFlags) == 0) {
                        DAT_GameState.mapAndTime.militaryCampaignFlags |= 4;
                        DAT_GameState.mapAndTime.yearCopy = DAT_GameState.mapAndTime.year;
                        DAT_GameState.mapAndTime.monthCopy = DAT_GameState.mapAndTime.month + 1;
                        if (DAT_GameState.mapAndTime.month >= 12) {
                            DAT_GameState.mapAndTime.month -= 12;
                            DAT_GameState.mapAndTime.year += 1;
                        }
                    } else if ((DAT_GameState.mapAndTime.militaryCampaignFlags & 64) == 0
                        && DAT_GameState.mapAndTime.month == DAT_GameState.mapAndTime.monthCopy
                        && DAT_GameState.mapAndTime.year == DAT_GameState.mapAndTime.yearCopy) {
                        if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID == 0) {
                            DAT_VideoBikQueue.playEventVideoBik(
                                DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 21),
                                (char*)S_GOOD_SOLDIER_TAUNT_BIK_005AAA10, (char*)S_AP_MILIT41_WAV_005AA910);
                        }
                        DAT_GameState.mapAndTime.militaryCampaignFlags |= 64;
                    }
                }
                if (DAT_GameState.playerDataArray[5].aiPlayerState >= 2
                    && DAT_GameState.mapAndTime.militaryCampaignAttackTauntPlayed == 0) {
                    DAT_GameState.mapAndTime.militaryCampaignAttackTauntPlayed = 1;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 22),
                        (char*)S_GOOD_SOLDIER_TAUNT_BIK_005AAA10, (char*)S_AP_MILIT42_WAV_005AA900);
                }
                if (enemy3Down && enemy2Down && enemy4Down
                    && DAT_GameState.playerDataArray[5].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage += 1;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 23),
                        (char*)S__005A5339, (char*)S__005A5339);
                    missionWon = true;
                }
            }
        }
        if (!missionWon) {
            return;
        }
        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState = 1;
        DAT_GameState.mapAndTime.gameEndCountdown = 240;
        UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
            UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 1);
        if (DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab == UI::Enums::BMTT_SOLDIERS
            || DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab == 62) {
            DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab = DAT_GameCore.tabTypeSiegeSubset;
            DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0);
        }
        DAT_TileMapState.currentMapperCommand = Map::M_MAPPER_NULL;
        if (DAT_UnitsState.totalUnitsInSelection > 0) {
            DAT_UnitsState.deselectAllUnitsOneByOne();
            DAT_UnitsState.queueEscapeCommand();
            DAT_MouseState.resetMouseCursorState();
        }
    }

}
}
