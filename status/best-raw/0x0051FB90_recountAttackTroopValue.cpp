// Best raw score kept for SHC_3BB0A8C1_0x0051FB90 recountAttackTroopValue: 96.7% (reccmp f4a5d223),
// source as of d0b2735bbd (src/OpenSHC/Map/Units/TroopValueState/recountAttackTroopValue.cpp). Replaced on
// work/match103h by the structurally closer fill-first / in-memory-increment form (raw 81.1, kind 0.9667 -> 1.0000,
// delta 0 -> 0). Not built: see status/best-raw/README.md.

#include "../TroopValueState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Map/Enums/TribeState.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using namespace AI::Tribes;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x0051FB90
        void TroopValueState::recountAttackTroopValue(BOOLEnum recountNow)
        {
            // recounts every TRCT_INTERVAL-th call, or now
            int counter;
            if (recountNow) {
                counter = TRCT_INTERVAL;
            } else {
                counter = DAT_TroopValueState.attackInfo.troopRecountCounter;
            }
            DAT_TroopValueState.attackInfo.troopRecountCounter = counter + 1;
            if (DAT_TroopValueState.attackInfo.troopRecountCounter >= TRCT_INTERVAL) {
                DAT_TroopValueState.attackInfo.troopRecountCounter = 0;
                DAT_TroopValueState.attackInfo.attackForceTooWeak = FALSE;
                DAT_TroopValueState.attackInfo.size = 0;
                DAT_TroopValueState.attackInfo.aiTroops = 0;
                DAT_TroopValueState.attackInfo.attackTribeCount = 0;
                DAT_TroopValueState.attackInfo.spearmenAndMacemen = 0;
                DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore = 0;
                DAT_TroopValueState.attackInfo.engineers = 0;
                DAT_TroopValueState.attackInfo.laddermen = 0;
                DAT_TroopValueState.attackInfo.assassinTribeCount = 0;
                DAT_TroopValueState.attackInfo.catapults = 0;
                DAT_TroopValueState.attackInfo.knights = 0;
                DAT_TroopValueState.attackInfo.ranged = 0;
                DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TroopValueState.attackInfo.aiTribeSizesPerTribeType),
                    0, DAT_TroopValueState.attackInfo.aiTribeSizesPerTribeType);
                for (int tribeID = 1; tribeID < countof(DAT_TribesState.tribes); ++tribeID) {
                    if (DAT_TribesState.tribes[tribeID].tribeState != Map::Enums::TS_UNUSED) {
                        BOOLEnum const fullIDIsMinus1
                            = DAT_GameState.isNonHumanPlayer(DAT_TribesState.tribes[tribeID].owner);
                        if (!fullIDIsMinus1) {
                            if (DAT_TribesState.tribes[tribeID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                                DAT_TroopValueState.attackInfo.size += DAT_TribesState.tribes[tribeID].size;
                            }
                        } else {
                            DAT_TroopValueState.attackInfo
                                .aiTribeSizesPerTribeType[DAT_TribesState.tribes[tribeID].tribeType]
                                += DAT_TribesState.tribes[tribeID].size;
                            if (DAT_TribesState.tribes[tribeID].tribeType == AITT_ENGINEERS) {
                                DAT_TroopValueState.attackInfo.engineers++;
                            } else if (DAT_TribesState.tribes[tribeID].tribeType == AITT_LADDERMEN) {
                                DAT_TroopValueState.attackInfo.laddermen++;
                            } else if (DAT_TribesState.tribes[tribeID].tribeType != AITT_BATTERING_RAM
                                && DAT_TribesState.tribes[tribeID].tribeType != AITT_SIEGE_TOWER
                                && DAT_TribesState.tribes[tribeID].tribeType != AITT_PORTABLE_SHIELD) {
                                if (DAT_TribesState.tribes[tribeID].tribeType == AITT_CATAPULT) {
                                    if (DAT_UnitsState.units[DAT_TribesState.tribes[tribeID].selectionTargetUnitID]
                                            .stoneAmmunition
                                        > 0) {
                                        DAT_TroopValueState.attackInfo.catapults++;
                                    }
                                } else if (DAT_TribesState.tribes[tribeID].tribeType == AITT_TREBUCHET) {
                                    if (DAT_UnitsState.units[DAT_TribesState.tribes[tribeID].selectionTargetUnitID]
                                            .stoneAmmunition
                                        > 0) {
                                        DAT_TroopValueState.attackInfo.catapults++;
                                    }
                                } else if (DAT_TribesState.tribes[tribeID].tribeType != AITT_TUNNELERS
                                    && (DAT_TribesState.tribes[tribeID].tribeType < AITT_DEER
                                        || DAT_TribesState.tribes[tribeID].tribeType >= AITT_ARAB_ARCHER)) {
                                    DAT_TroopValueState.attackInfo.aiTroops += DAT_TribesState.tribes[tribeID].size;
                                    DAT_TroopValueState.attackInfo.attackTribeCount++;
                                    if (DAT_TribesState.tribes[tribeID].tribeType == AITT_SPEARMEN) {
                                        DAT_TroopValueState.attackInfo.spearmenAndMacemen++;
                                    } else if (DAT_TribesState.tribes[tribeID].tribeType == AITT_MACEMEN) {
                                        DAT_TroopValueState.attackInfo.spearmenAndMacemen++;
                                    } else if (DAT_TribesState.tribes[tribeID].tribeType == AITT_ARAB_SLAVE) {
                                        DAT_TroopValueState.attackInfo.assassinTribeCount++;
                                    } else if (DAT_TribesState.tribes[tribeID].tribeType == AITT_PIKEMEN) {
                                        DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore++;
                                    } else if (DAT_TribesState.tribes[tribeID].tribeType == AITT_SWORDSMEN) {
                                        DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore++;
                                    } else if (DAT_TribesState.tribes[tribeID].tribeType == AITT_ARAB_SWORDSMAN) {
                                        DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore++;
                                    } else if (DAT_TribesState.tribes[tribeID].tribeType == AITT_ARAB_ASSASSIN) {
                                        DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore++;
                                    } else if (DAT_TribesState.tribes[tribeID].tribeType == AITT_KNIGHTS) {
                                        DAT_TroopValueState.attackInfo.knights++;
                                    } else if (DAT_TribesState.tribes[tribeID].tribeType == AITT_HOPS_FARMER_UNK) {
                                        DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore++;
                                    } else if (DAT_TribesState.tribes[tribeID].tribeType == AITT_ARCHERS
                                        || DAT_TribesState.tribes[tribeID].tribeType == AITT_CROSSBOWMEN
                                        || DAT_TribesState.tribes[tribeID].tribeType == AITT_ARAB_ARCHER
                                        || DAT_TribesState.tribes[tribeID].tribeType == AITT_ARAB_HORSE_ARCHER
                                        || DAT_TribesState.tribes[tribeID].tribeType == AITT_ARAB_SLINGER
                                        || DAT_TribesState.tribes[tribeID].tribeType == AITT_ARAB_FIRETHROWER) {
                                        DAT_TroopValueState.attackInfo.ranged++;
                                    }
                                }
                            }
                        }
                    }
                }
                if (DAT_TroopValueState.attackInfo.knights) {
                    if (DAT_TroopValueState.attackInfo.spearmenAndMacemen) {
                        DAT_TroopValueState.attackInfo.knights = 0;
                    }
                    if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore) {
                        DAT_TroopValueState.attackInfo.knights = 0;
                    }
                }
                int aiTroopsLimit = AFTW_MAX_AI_TROOPS;
                if (!DAT_GameState.mapAndTime.difficulty) {
                    aiTroopsLimit = AFTW_MAX_AI_TROOPS_DIFFICULTY_0;
                }
                if (DAT_TroopValueState.attackInfo.aiTroops <= 0
                    || DAT_TroopValueState.attackInfo.attackTribeCount <= 0) {
                    DAT_TroopValueState.attackInfo.attackForceTooWeak = TRUE;
                }
                if (DAT_TroopValueState.attackInfo.size
                        > DAT_TroopValueState.attackInfo.aiTroops * AFTW_ENEMY_SIZE_MULTIPLIER
                    && DAT_TroopValueState.attackInfo.aiTroops < aiTroopsLimit) {
                    this->recountTotalTroopValue();
                    if (DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[2]
                            + DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[3]
                            + DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[4]
                            + DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[5]
                        < AFTW_MIN_AI_TROOP_VALUE) {
                        DAT_TroopValueState.attackInfo.attackForceTooWeak = TRUE;
                    }
                }
            }
        }

    }
}
}
