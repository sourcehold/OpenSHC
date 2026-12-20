#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_AttackInfoDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00b4d0f0.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using AI::Tribes::AITribeType;
        using Game::GameMode2;
        using Map::MapType2;
        using Map::Units::UnitInstructionType;
        using Map::Units::UnitLogicState;
        using Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051BA90
        // FUNCTION: STRONGHOLDCRUSADER 0x0051B710
        void TroopValueState::placeSiegeTentsAndAssignEngineers(int param_1, int param_2)
        {
            int owner = DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[param_1];
            if (!owner) {
                owner = 2;
            }
            if (DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP
                && DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_SIEGE) {
                owner = 2;
            }
            int engineerTotal = 0;
            DAT_TroopValueState.attackInfo.createTribeAmount = 0;
            for (int k = 0; k <= 4; k++) {
                Map::MappersEnum const buildingType = DAT_AttackInfoDefinedData.siegeEngineTentTypes[k];
                int const engineers = INT_ARRAY_00b4d0f0[k];
                int const count = (char)DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[param_1][k];
                for (int n = 0; n < count; n++) {
                    DAT_TroopValueState.attackInfo.engineerBuildQueue[DAT_TroopValueState.attackInfo.createTribeAmount]
                        .engineerBuildingType = buildingType;
                    DAT_TroopValueState.attackInfo.engineerBuildQueue[DAT_TroopValueState.attackInfo.createTribeAmount]
                        .engineerCount = engineers;
                    DAT_TroopValueState.attackInfo.createTribeAmount++;
                    engineerTotal += engineers;
                    if (DAT_TroopValueState.attackInfo.createTribeAmount >= 250) {
                        break;
                    }
                }
            }
            int const count = (char)DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[param_1][8];
            Map::MappersEnum const buildingType = DAT_AttackInfoDefinedData.siegeEngineTentTypes[8];
            int const engineers = INT_ARRAY_00b4d0f0[8];
            for (int n = 0; n < count; n++) {
                if (DAT_TroopValueState.attackInfo.createTribeAmount >= 250) {
                    break;
                }
                DAT_TroopValueState.attackInfo.engineerBuildQueue[DAT_TroopValueState.attackInfo.createTribeAmount]
                    .engineerBuildingType = buildingType;
                DAT_TroopValueState.attackInfo.engineerBuildQueue[DAT_TroopValueState.attackInfo.createTribeAmount]
                    .engineerCount = engineers;
                DAT_TroopValueState.attackInfo.createTribeAmount++;
                engineerTotal += engineers;
            }
            int tribeID = 1;
            DAT_TroopValueState.attackInfo.tribeIDArraySize = 0;
            for (; tribeID < OPENSHC_MAX_TRIBES; tribeID++) {
                if (DAT_TribesState.tribes[tribeID].tribeState && DAT_TribesState.tribes[tribeID].owner == owner
                    && DAT_TribesState.tribes[tribeID].attackWave == param_1
                    && DAT_TribesState.tribes[tribeID].tribeType == AI::Tribes::AITT_ENGINEERS) {
                    DAT_TroopValueState.attackInfo.tribeIDArray[DAT_TroopValueState.attackInfo.tribeIDArraySize]
                        = tribeID;
                    DAT_TroopValueState.attackInfo.tribeIDArraySize++;
                }
            }
            if (!DAT_TroopValueState.attackInfo.tribeIDArraySize) {
                return;
            }
            for (int i = 0; i < DAT_TroopValueState.attackInfo.tribeIDArraySize; i++) {
                tribeID = DAT_TroopValueState.attackInfo.tribeIDArray[i];
                for (; DAT_TribesState.tribes[tribeID].size && engineerTotal > 0; engineerTotal--) {
                    DAT_TribesState.popUnitFromTribe(tribeID);
                }
            }
            int unitID = 0;
            for (int q = 0; q < DAT_TroopValueState.attackInfo.createTribeAmount; q++) {
                int remaining = DAT_TroopValueState.attackInfo.engineerBuildQueue[q].engineerCount;
                int const newTribeID = DAT_TribesState.createTribe(DAT_TribesState.tribes[tribeID].owner, 0);
                DAT_TribesState.tribes[newTribeID].tribeType = AI::Tribes::AITT_ENGINEERS;
                DAT_TribesState.tribes[newTribeID].tribeBehaviorType = 1040;
                DAT_TribesState.tribes[newTribeID].attackWave = DAT_TribesState.tribes[tribeID].attackWave;
                DAT_TribesState.tribes[newTribeID].assignedAttackStage
                    = DAT_TribesState.tribes[tribeID].assignedAttackStage;
                if (unitID >= DAT_UnitsState.maxUnitCount) {
                    return;
                }
                for (;;) {
                    if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                        && DAT_UnitsState.units[unitID].owner == owner && !DAT_UnitsState.units[unitID].dying
                        && DAT_UnitsState.units[unitID].unitType == Map::Units::UT_E_ENGINEER
                        && !DAT_UnitsState.units[unitID].tribeID) {
                        DAT_TribesState.addUnitToTribe(unitID, newTribeID);
                        remaining--;
                        if (remaining <= 0) {
                            break;
                        }
                    }
                    unitID++;
                    if (unitID >= DAT_UnitsState.maxUnitCount) {
                        return;
                    }
                }
                unitID++;
                if (unitID >= DAT_UnitsState.maxUnitCount) {
                    return;
                }
                if (param_2) {
                    this->placeSiegeTentAtAttackAngle(
                        newTribeID, DAT_TroopValueState.attackInfo.engineerBuildQueue[q].engineerBuildingType);
                } else {
                    this->placeSiegeTentOrTunnelAtSuitableLocationAndAssignEngineers(newTribeID,
                        DAT_TroopValueState.attackInfo.engineerBuildQueue[q].engineerBuildingType, 0,
                        Map::Units::UIT_ASSIGN_ENGINEERS_TO_BUILDING);
                }
            }
        }

    }
}
}
