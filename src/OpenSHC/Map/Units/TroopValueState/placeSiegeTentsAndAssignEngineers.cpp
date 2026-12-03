#include "../../../Map.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00b4c7cc.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADER 0x0051B710
        void TroopValueState::placeSiegeTentsAndAssignEngineers(int param_1, int param_2)
        {
            int owner = DAT_TroopValueState::instance.attackInfo.attackWavePlayerIDArray[param_1];
            if (!owner) {
                owner = 2;
            }
            if (DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk
                && DAT_MapPropertiesState::instance.SEC_U3_MapType2_1 == Map::MT_SIEGE) {
                owner = 2;
            }
            int engineerTotal = 0;
            DAT_TroopValueState::instance.attackInfo.createTribeAmount = 0;
            for (int k = 0; k <= 4; k++) {
                Commands::MappersEnum const buildingType = DAT_ARRAY_00b4c7cc::instance[k];
                int const engineers = INT_ARRAY_00b4d0f0::instance[k];
                int const count = (char)DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore[param_1][k];
                for (int n = 0; n < count; n++) {
                    DAT_TroopValueState::instance.attackInfo
                        .engineerBuildQueue[DAT_TroopValueState::instance.attackInfo.createTribeAmount]
                        .engineerBuildingType = buildingType;
                    DAT_TroopValueState::instance.attackInfo
                        .engineerBuildQueue[DAT_TroopValueState::instance.attackInfo.createTribeAmount]
                        .engineerCount = engineers;
                    DAT_TroopValueState::instance.attackInfo.createTribeAmount
                        = DAT_TroopValueState::instance.attackInfo.createTribeAmount + 1;
                    engineerTotal = engineerTotal + engineers;
                    if (DAT_TroopValueState::instance.attackInfo.createTribeAmount >= 250) {
                        break;
                    }
                }
            }
            int const count = (char)DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore[param_1][8];
            Commands::MappersEnum const buildingType = DAT_ARRAY_00b4c7cc::instance[8];
            int const engineers = INT_ARRAY_00b4d0f0::instance[8];
            for (int n = 0; n < count; n++) {
                if (DAT_TroopValueState::instance.attackInfo.createTribeAmount >= 250) {
                    break;
                }
                DAT_TroopValueState::instance.attackInfo
                    .engineerBuildQueue[DAT_TroopValueState::instance.attackInfo.createTribeAmount]
                    .engineerBuildingType = buildingType;
                DAT_TroopValueState::instance.attackInfo
                    .engineerBuildQueue[DAT_TroopValueState::instance.attackInfo.createTribeAmount]
                    .engineerCount = engineers;
                DAT_TroopValueState::instance.attackInfo.createTribeAmount
                    = DAT_TroopValueState::instance.attackInfo.createTribeAmount + 1;
                engineerTotal = engineerTotal + engineers;
            }
            // tribeID is initialised before the size reset: the original loads 1 with a mov, not as lea from the zero
            int tribeID = 1;
            DAT_TroopValueState::instance.attackInfo.tribeIDArraySize = 0;
            for (; tribeID < 1250; tribeID++) {
                if (DAT_TribesState::instance.tribes[tribeID].tribeState
                    && DAT_TribesState::instance.tribes[tribeID].owner == owner
                    && DAT_TribesState::instance.tribes[tribeID].attackWave == param_1
                    && DAT_TribesState::instance.tribes[tribeID].tribeType == AI::Tribes::AITT_ENGINEERS) {
                    DAT_TroopValueState::instance.attackInfo
                        .tribeIDArray[DAT_TroopValueState::instance.attackInfo.tribeIDArraySize] = tribeID;
                    DAT_TroopValueState::instance.attackInfo.tribeIDArraySize
                        = DAT_TroopValueState::instance.attackInfo.tribeIDArraySize + 1;
                }
            }
            if (!DAT_TroopValueState::instance.attackInfo.tribeIDArraySize) {
                return;
            }
            for (int i = 0; i < DAT_TroopValueState::instance.attackInfo.tribeIDArraySize; i++) {
                tribeID = DAT_TroopValueState::instance.attackInfo.tribeIDArray[i];
                while (DAT_TribesState::instance.tribes[tribeID].size && engineerTotal > 0) {
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::popUnitFromTribe, DAT_TribesState::ptr)(tribeID);
                    engineerTotal = engineerTotal - 1;
                }
            }
            int unitID = 0;
            for (int q = 0; q < DAT_TroopValueState::instance.attackInfo.createTribeAmount; q++) {
                int remaining = DAT_TroopValueState::instance.attackInfo.engineerBuildQueue[q].engineerCount;
                int const newTribeID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::createTribe,
                    DAT_TribesState::ptr)(DAT_TribesState::instance.tribes[tribeID].owner, 0);
                DAT_TribesState::instance.tribes[newTribeID].tribeType = AI::Tribes::AITT_ENGINEERS;
                DAT_TribesState::instance.tribes[newTribeID].tribeBehaviorType = 1040;
                DAT_TribesState::instance.tribes[newTribeID].attackWave
                    = DAT_TribesState::instance.tribes[tribeID].attackWave;
                DAT_TribesState::instance.tribes[newTribeID].attackInfo_someCounter1
                    = DAT_TribesState::instance.tribes[tribeID].attackInfo_someCounter1;
                if (unitID >= DAT_UnitsState::instance.maxUnitCount) {
                    return;
                }
                for (;;) {
                    if (DAT_UnitsState::instance.units[unitID].logicalState == Map::Units::ULS_NORMAL
                        && DAT_UnitsState::instance.units[unitID].owner == owner
                        && !DAT_UnitsState::instance.units[unitID].dying
                        && DAT_UnitsState::instance.units[unitID].unitType == Map::Units::UT_E_ENGINEER
                        && !DAT_UnitsState::instance.units[unitID].tribeID) {
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::addUnitToTribe, DAT_TribesState::ptr)(
                            unitID, newTribeID);
                        remaining = remaining - 1;
                        if (remaining <= 0) {
                            break;
                        }
                    }
                    unitID = unitID + 1;
                    if (unitID >= DAT_UnitsState::instance.maxUnitCount) {
                        return;
                    }
                }
                unitID = unitID + 1;
                if (unitID >= DAT_UnitsState::instance.maxUnitCount) {
                    return;
                }
                if (param_2) {
                    MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::placeSiegeTentAtAttackAngle, this)(newTribeID,
                        DAT_TroopValueState::instance.attackInfo.engineerBuildQueue[q].engineerBuildingType);
                } else {
                    MACRO_CALL_MEMBER(
                        Map::Units::TroopValueState_Func::placeSiegeTentOrTunnelAtSuitableLocationAndAssignEngineers,
                        this)(newTribeID,
                        DAT_TroopValueState::instance.attackInfo.engineerBuildQueue[q].engineerBuildingType, 0,
                        Map::Units::UIT_CONSTRUCT_SIEGE_EQUIPMENTOIL_DUTYENGINEERRELATED);
                }
            }
        }

    }
}
}
