#include "../TroopValueState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Map/Enums/TribeState.hpp"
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
            // recounts every 16th call, or now
            int counter;
            if (recountNow) {
                counter = 16;
            } else {
                counter = DAT_TroopValueState::instance.attackInfo.counter;
            }
            DAT_TroopValueState::instance.attackInfo.counter = counter + 1;
            if (DAT_TroopValueState::instance.attackInfo.counter >= 16) {
                DAT_TroopValueState::instance.attackInfo.counter = 0;
                DAT_TroopValueState::instance.attackInfo.lowTroopValueRelated = FALSE;
                DAT_TroopValueState::instance.attackInfo.size = 0;
                DAT_TroopValueState::instance.attackInfo.aiTroops = 0;
                DAT_TroopValueState::instance.attackInfo.attackTribeCount = 0;
                DAT_TroopValueState::instance.attackInfo.spearmenAndMacemen = 0;
                DAT_TroopValueState::instance.attackInfo.pikemenSwordsmenAndMore = 0;
                DAT_TroopValueState::instance.attackInfo.engineers = 0;
                DAT_TroopValueState::instance.attackInfo.laddermen = 0;
                DAT_TroopValueState::instance.attackInfo.assassinTribeCount = 0;
                DAT_TroopValueState::instance.attackInfo.catapults = 0;
                DAT_TroopValueState::instance.attackInfo.knights = 0;
                DAT_TroopValueState::instance.attackInfo.ranged = 0;
                MACRO_CALL_MEMBER(IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(DAT_TroopValueState::instance.attackInfo.aiTribeSizesPerTribeType), 0,
                    DAT_TroopValueState::instance.attackInfo.aiTribeSizesPerTribeType);
                for (int tribeID = 1; tribeID < countof(DAT_TribesState::instance.tribes); ++tribeID) {
                    if (DAT_TribesState::instance.tribes[tribeID].tribeState != Map::Enums::TS_UNUSED) {
                        BOOLEnum const fullIDIsMinus1
                            = MACRO_CALL_MEMBER(Game::GameStateStructures_Func::isFullIDEqualsToMinus1,
                                DAT_GameState::ptr)(DAT_TribesState::instance.tribes[tribeID].owner);
                        if (!fullIDIsMinus1) {
                            if (DAT_TribesState::instance.tribes[tribeID].owner
                                == DAT_GameSynchronyState::instance.currentPlayerSlotID) {
                                DAT_TroopValueState::instance.attackInfo.size
                                    += DAT_TribesState::instance.tribes[tribeID].size;
                            }
                        } else {
                            DAT_TroopValueState::instance.attackInfo
                                .aiTribeSizesPerTribeType[DAT_TribesState::instance.tribes[tribeID].tribeType]
                                += DAT_TribesState::instance.tribes[tribeID].size;
                            if (DAT_TribesState::instance.tribes[tribeID].tribeType == AITT_ENGINEERS) {
                                DAT_TroopValueState::instance.attackInfo.engineers++;
                            } else if (DAT_TribesState::instance.tribes[tribeID].tribeType == AITT_LADDERMEN) {
                                DAT_TroopValueState::instance.attackInfo.laddermen++;
                            } else if (DAT_TribesState::instance.tribes[tribeID].tribeType != AITT_BATTERING_RAM
                                && DAT_TribesState::instance.tribes[tribeID].tribeType != AITT_SIEGE_TOWER
                                && DAT_TribesState::instance.tribes[tribeID].tribeType != AITT_PORTABLE_SHIELD) {
                                if (DAT_TribesState::instance.tribes[tribeID].tribeType == AITT_CATAPULT) {
                                    if (DAT_UnitsState::instance
                                            .units[DAT_TribesState::instance.tribes[tribeID].selectionTargetUnitID]
                                            .stoneAmmunition
                                        > 0) {
                                        DAT_TroopValueState::instance.attackInfo.catapults++;
                                    }
                                } else if (DAT_TribesState::instance.tribes[tribeID].tribeType == AITT_TREBUCHET) {
                                    if (DAT_UnitsState::instance
                                            .units[DAT_TribesState::instance.tribes[tribeID].selectionTargetUnitID]
                                            .stoneAmmunition
                                        > 0) {
                                        DAT_TroopValueState::instance.attackInfo.catapults++;
                                    }
                                } else if (DAT_TribesState::instance.tribes[tribeID].tribeType != AITT_TUNNELERS
                                    && (DAT_TribesState::instance.tribes[tribeID].tribeType < AITT_DEER
                                        || DAT_TribesState::instance.tribes[tribeID].tribeType >= AITT_ARAB_ARCHER)) {
                                    DAT_TroopValueState::instance.attackInfo.aiTroops
                                        += DAT_TribesState::instance.tribes[tribeID].size;
                                    DAT_TroopValueState::instance.attackInfo.attackTribeCount++;
                                    if (DAT_TribesState::instance.tribes[tribeID].tribeType == AITT_SPEARMEN) {
                                        DAT_TroopValueState::instance.attackInfo.spearmenAndMacemen++;
                                    } else if (DAT_TribesState::instance.tribes[tribeID].tribeType == AITT_MACEMEN) {
                                        DAT_TroopValueState::instance.attackInfo.spearmenAndMacemen++;
                                    } else if (DAT_TribesState::instance.tribes[tribeID].tribeType == AITT_ARAB_SLAVE) {
                                        DAT_TroopValueState::instance.attackInfo.assassinTribeCount++;
                                    } else if (DAT_TribesState::instance.tribes[tribeID].tribeType == AITT_PIKEMEN) {
                                        DAT_TroopValueState::instance.attackInfo.pikemenSwordsmenAndMore++;
                                    } else if (DAT_TribesState::instance.tribes[tribeID].tribeType == AITT_SWORDSMEN) {
                                        DAT_TroopValueState::instance.attackInfo.pikemenSwordsmenAndMore++;
                                    } else if (DAT_TribesState::instance.tribes[tribeID].tribeType
                                        == AITT_ARAB_SWORDSMAN) {
                                        DAT_TroopValueState::instance.attackInfo.pikemenSwordsmenAndMore++;
                                    } else if (DAT_TribesState::instance.tribes[tribeID].tribeType
                                        == AITT_ARAB_ASSASSIN) {
                                        DAT_TroopValueState::instance.attackInfo.pikemenSwordsmenAndMore++;
                                    } else if (DAT_TribesState::instance.tribes[tribeID].tribeType == AITT_KNIGHTS) {
                                        DAT_TroopValueState::instance.attackInfo.knights++;
                                    } else if (DAT_TribesState::instance.tribes[tribeID].tribeType
                                        == AITT_HOPS_FARMER_UNK) {
                                        DAT_TroopValueState::instance.attackInfo.pikemenSwordsmenAndMore++;
                                    } else if (DAT_TribesState::instance.tribes[tribeID].tribeType == AITT_ARCHERS
                                        || DAT_TribesState::instance.tribes[tribeID].tribeType == AITT_CROSSBOWMEN
                                        || DAT_TribesState::instance.tribes[tribeID].tribeType == AITT_ARAB_ARCHER
                                        || DAT_TribesState::instance.tribes[tribeID].tribeType == AITT_ARAB_HORSE_ARCHER
                                        || DAT_TribesState::instance.tribes[tribeID].tribeType == AITT_ARAB_SLINGER
                                        || DAT_TribesState::instance.tribes[tribeID].tribeType
                                            == AITT_ARAB_FIRETHROWER) {
                                        DAT_TroopValueState::instance.attackInfo.ranged++;
                                    }
                                }
                            }
                        }
                    }
                }
                if (DAT_TroopValueState::instance.attackInfo.knights) {
                    if (DAT_TroopValueState::instance.attackInfo.spearmenAndMacemen) {
                        DAT_TroopValueState::instance.attackInfo.knights = 0;
                    }
                    if (DAT_TroopValueState::instance.attackInfo.pikemenSwordsmenAndMore) {
                        DAT_TroopValueState::instance.attackInfo.knights = 0;
                    }
                }
                int aiTroopsLimit = 6;
                if (!DAT_GameState::instance.mapAndTime.difficulty) {
                    aiTroopsLimit = 3;
                }
                if (DAT_TroopValueState::instance.attackInfo.aiTroops <= 0
                    || DAT_TroopValueState::instance.attackInfo.attackTribeCount <= 0) {
                    DAT_TroopValueState::instance.attackInfo.lowTroopValueRelated = TRUE;
                }
                if (DAT_TroopValueState::instance.attackInfo.size
                        > DAT_TroopValueState::instance.attackInfo.aiTroops * 3
                    && DAT_TroopValueState::instance.attackInfo.aiTroops < aiTroopsLimit) {
                    MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::recountTotalTroopValue, this)();
                    if (DAT_TroopValueState::instance.attackInfo.playerTotalTroopValueArray[2]
                            + DAT_TroopValueState::instance.attackInfo.playerTotalTroopValueArray[3]
                            + DAT_TroopValueState::instance.attackInfo.playerTotalTroopValueArray[4]
                            + DAT_TroopValueState::instance.attackInfo.playerTotalTroopValueArray[5]
                        < 30) {
                        DAT_TroopValueState::instance.attackInfo.lowTroopValueRelated = TRUE;
                    }
                }
            }
        }

    }
}
}
