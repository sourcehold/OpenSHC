#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using AI::Tribes::AITribeType;
        using Map::Units::UnitLogicState;
        using Map::Units::UnitType;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051D030
        // FUNCTION: STRONGHOLDCRUSADER 0x0051CCB0
        void TroopValueState::assignMacemenAndKnightsNotFromPlayer1ToTribes()
        {
            int const playerID = DAT_TroopValueState.attackInfo.defendingPlayerID;
            int macemenCount = 0;
            int knightCount = 0;
            for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; unitID++) {
                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_INVISIBLE
                    || !this->getPlayerNot1AndHasKeep(DAT_UnitsState.units[unitID].owner)) {
                    continue;
                }
                if (DAT_UnitsState.units[unitID].unitType == Map::Units::UT_E_MACE) {
                    macemenCount++;
                } else if (DAT_UnitsState.units[unitID].unitType == Map::Units::UT_E_KNIGHT) {
                    knightCount++;
                } else {
                    continue;
                }
                DAT_TribesState.removeUnitFromTribe(unitID, DAT_UnitsState.units[unitID].tribeID);
            }
            int macemenLimit;
            if (macemenCount > MATS_MACEMEN_LARGE_ARMY) {
                macemenLimit = MATS_MACEMEN_PER_TRIBE_LARGE_ARMY;
            } else if (macemenCount > MATS_MACEMEN_MEDIUM_ARMY) {
                macemenLimit = MATS_MACEMEN_PER_TRIBE_MEDIUM_ARMY;
            } else {
                macemenLimit = MATS_MACEMEN_PER_TRIBE_SMALL_ARMY;
            }
            int knightLimit;
            if (knightCount > MATS_KNIGHTS_LARGE_ARMY) {
                knightLimit = MATS_KNIGHTS_PER_TRIBE_LARGE_ARMY;
            } else if (knightCount > MATS_KNIGHTS_MEDIUM_ARMY) {
                knightLimit = MATS_KNIGHTS_PER_TRIBE_MEDIUM_ARMY;
            } else {
                knightLimit = MATS_KNIGHTS_PER_TRIBE_SMALL_ARMY;
            }
            if (macemenCount <= 0) {
                DAT_TroopValueState.attackInfo.macemenTribeCount = 0;
            } else if (macemenCount <= macemenLimit) {
                DAT_TroopValueState.attackInfo.macemenTribeCount = 1;
            } else {
                DAT_TroopValueState.attackInfo.macemenTribeCount = macemenCount / macemenLimit + 1;
                if (DAT_TroopValueState.attackInfo.macemenTribeCount > 100) {
                    DAT_TroopValueState.attackInfo.macemenTribeCount = 100;
                }
            }
            if (knightCount <= 0) {
                DAT_TroopValueState.attackInfo.knightTribeCount = 0;
            } else if (knightCount <= knightLimit) {
                DAT_TroopValueState.attackInfo.knightTribeCount = 1;
            } else {
                DAT_TroopValueState.attackInfo.knightTribeCount = knightCount / knightLimit + 1;
                if (DAT_TroopValueState.attackInfo.knightTribeCount > 100) {
                    DAT_TroopValueState.attackInfo.knightTribeCount = 100;
                }
            }
            int macemenUnitID = 0;
            int tribeIndex;
            for (tribeIndex = 0; tribeIndex < DAT_TroopValueState.attackInfo.macemenTribeCount; tribeIndex++) {
                int const tribeID = DAT_TribesState.createTribe(playerID, 0);
                DAT_TroopValueState.attackInfo.macemenTribeArray[tribeIndex] = tribeID;
                DAT_TribesState.tribes[tribeID].tribeType = AI::Tribes::AITT_MACEMEN;
                for (int assigned = 0; assigned < macemenLimit;) {
                    macemenUnitID++;
                    if (DAT_UnitsState.units[macemenUnitID].logicalState != Map::Units::ULS_INVISIBLE
                        && this->getPlayerNot1AndHasKeep(DAT_UnitsState.units[macemenUnitID].owner)
                        && DAT_UnitsState.units[macemenUnitID].unitType == Map::Units::UT_E_MACE) {
                        DAT_TribesState.addUnitToTribe(macemenUnitID, tribeID);
                        macemenCount--;
                        if (macemenCount <= 0) {
                            break;
                        }
                        assigned++;
                    }
                }
                if (macemenCount <= 0) {
                    break;
                }
            }
            int knightUnitID = 0;
            for (tribeIndex = 0; tribeIndex < DAT_TroopValueState.attackInfo.knightTribeCount; tribeIndex++) {
                int const tribeID = DAT_TribesState.createTribe(playerID, 0);
                DAT_TroopValueState.attackInfo.knightTribeArray[tribeIndex] = tribeID;
                DAT_TribesState.tribes[tribeID].tribeType = AI::Tribes::AITT_KNIGHTS;
                for (int assigned = 0; assigned < knightLimit;) {
                    knightUnitID++;
                    if (DAT_UnitsState.units[knightUnitID].logicalState != Map::Units::ULS_INVISIBLE
                        && this->getPlayerNot1AndHasKeep(DAT_UnitsState.units[knightUnitID].owner)
                        && DAT_UnitsState.units[knightUnitID].unitType == Map::Units::UT_E_KNIGHT) {
                        DAT_TribesState.addUnitToTribe(knightUnitID, tribeID);
                        knightCount--;
                        if (knightCount <= 0) {
                            return;
                        }
                        assigned++;
                    }
                }
                if (knightCount <= 0) {
                    break;
                }
            }
        }

    }
}
}
