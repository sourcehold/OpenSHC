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
#include "OpenSHC/string-literals.hpp"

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
                        (char*)s_good_soldier_nervous_bik_005aa81c, (char*)s_Ap_Milit21_wav_005aaa58);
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
                        (char*)s_good_soldier_nervous_bik_005aa81c, (char*)s_Ap_Milit22_wav_005aaa48);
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
                        (char*)s_bad_arab_taunt_bik_005a7d2c, (char*)s_Ap_Milit23_wav_005aaa38);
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
                        (char*)s_good_soldier_taunt_bik_005aaa10, (char*)s_Ap_Milit24_wav_005aaa28);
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
                        (char*)s_good_soldier_nervous_bik_005aa81c, (char*)s_Ap_Milit25_wav_005aaa00);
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
                        (char*)s_good_soldier_nervous_bik_005aa81c, (char*)s_Ap_Milit26_wav_005aa9f0);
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
                        (char*)s_bad_soldier_taunt_bik_005a7824, (char*)s_Ap_Milit27_wav_005aa9e0);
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
                        (char*)s_good_soldier_taunt_bik_005aaa10, (char*)s_Ap_Milit28_wav_005aa9d0);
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
                        (char*)s_good_soldier_taunt_bik_005aaa10, (char*)s_Ap_Milit29_wav_005aa9c0);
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
                        (char*)s_good_soldier_nervous_bik_005aa81c, (char*)s_Ap_Milit30_wav_005aa9b0);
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
                        (char*)s_good_soldier_taunt_bik_005aaa10, (char*)s_Ap_Milit32_wav_005aa9a0);
                }
            } else if (DAT_GameState.mapAndTime.militaryCampaignStage == 3) {
                if (DAT_GameState.playerDataArray[2].lordKilledByPlayerID != 0
                    && DAT_GameState.playerDataArray[3].lordKilledByPlayerID != 0) {
                    DAT_GameState.mapAndTime.militaryCampaignStage = 4;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 13),
                        (char*)s_good_soldier_taunt_bik_005aaa10, (char*)s_Ap_Milit33_wav_005aa990);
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
                        (char*)s_bad_soldier_taunt_bik_005a7824, (char*)s_Ap_Milit34_wav_005aa980);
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
                        (char*)s_good_soldier_nervous_bik_005aa81c, (char*)s_Ap_Milit35_wav_005aa970);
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
                        (char*)s_good_soldier_taunt_bik_005aaa10, (char*)s_Ap_Milit36_wav_005aa960);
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
                        (char*)s_good_soldier_taunt_bik_005aaa10, (char*)s_Ap_Milit37_wav_005aa950);
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 18),
                        (char*)s_bad_soldier_taunt_bik_005a7824, (char*)s_Ap_Milit38_wav_005aa940);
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
                        (char*)s_good_soldier_nervous_bik_005aa81c, (char*)s_Ap_Milit39_wav_005aa930);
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
                            (char*)s_good_soldier_taunt_bik_005aaa10, (char*)s_Ap_Milit40_wav_005aa920);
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
                                (char*)s_good_soldier_taunt_bik_005aaa10, (char*)s_Ap_Milit41_wav_005aa910);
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
                                (char*)s_good_soldier_taunt_bik_005aaa10, (char*)s_Ap_Milit41_wav_005aa910);
                        }
                        DAT_GameState.mapAndTime.militaryCampaignFlags |= 64;
                    }
                }
                if (DAT_GameState.playerDataArray[5].aiPlayerState >= 2
                    && DAT_GameState.mapAndTime.militaryCampaignAttackTauntPlayed == 0) {
                    DAT_GameState.mapAndTime.militaryCampaignAttackTauntPlayed = 1;
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_NEW_TEXT2, 22),
                        (char*)s_good_soldier_taunt_bik_005aaa10, (char*)s_Ap_Milit42_wav_005aa900);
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
