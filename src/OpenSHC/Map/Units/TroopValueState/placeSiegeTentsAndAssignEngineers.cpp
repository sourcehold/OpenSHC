#include "../TroopValueState.func.hpp"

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

        // FUNCTION: STRONGHOLDCRUSADER 0x0051B710
        void TroopValueState::placeSiegeTentsAndAssignEngineers(int attackWave, BOOLEnum useAttackAngle)
        {
            int owner = DAT_TroopValueState::instance.attackInfo.attackWavePlayerIDArray[attackWave];
            if (!owner) {
                owner = 2;
            }
            if (DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk
                && DAT_MapPropertiesState::instance.SEC_U3_MapType2_1 == Map::MT_SIEGE) {
                owner = 2;
            }
            int engineerTotal = 0;
            DAT_TroopValueState::instance.attackInfo.createTribeAmount = 0;
            // slots 0-4 of the siege tables are the tents: catapult, trebuchet, battering ram, siege tower and
            // portable shield; slots 5-7 are empty
            for (int k = 0; k <= 4; k++) {
                MappersEnum const buildingType = DAT_AttackInfoDefinedData::instance.field_0xc8[k];
                int const engineers = INT_ARRAY_00b4d0f0::instance[k];
                int const count = DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore[attackWave][k];
                for (int n = 0; n < count; n++) {
                    DAT_TroopValueState::instance.attackInfo
                        .engineerBuildQueue[DAT_TroopValueState::instance.attackInfo.createTribeAmount]
                        .engineerBuildingType = buildingType;
                    DAT_TroopValueState::instance.attackInfo
                        .engineerBuildQueue[DAT_TroopValueState::instance.attackInfo.createTribeAmount]
                        .engineerCount = engineers;
                    DAT_TroopValueState::instance.attackInfo.createTribeAmount++;
                    engineerTotal += engineers;
                    if (DAT_TroopValueState::instance.attackInfo.createTribeAmount
                        >= countof(DAT_TroopValueState::instance.attackInfo.engineerBuildQueue)) {
                        break;
                    }
                }
            }
            // slot 8 is the fire ballista
            int const count = DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore[attackWave][8];
            MappersEnum const buildingType = DAT_AttackInfoDefinedData::instance.field_0xc8[8];
            int const engineers = INT_ARRAY_00b4d0f0::instance[8];
            for (int n = 0; n < count; n++) {
                if (DAT_TroopValueState::instance.attackInfo.createTribeAmount
                    >= countof(DAT_TroopValueState::instance.attackInfo.engineerBuildQueue)) {
                    break;
                }
                DAT_TroopValueState::instance.attackInfo
                    .engineerBuildQueue[DAT_TroopValueState::instance.attackInfo.createTribeAmount]
                    .engineerBuildingType = buildingType;
                DAT_TroopValueState::instance.attackInfo
                    .engineerBuildQueue[DAT_TroopValueState::instance.attackInfo.createTribeAmount]
                    .engineerCount = engineers;
                DAT_TroopValueState::instance.attackInfo.createTribeAmount++;
                engineerTotal += engineers;
            }
            int tribeID = 1;
            DAT_TroopValueState::instance.attackInfo.tribeIDArraySize = 0;
            for (; tribeID < countof(DAT_TribesState::instance.tribes); tribeID++) {
                if (DAT_TribesState::instance.tribes[tribeID].tribeState
                    && DAT_TribesState::instance.tribes[tribeID].owner == owner
                    && DAT_TribesState::instance.tribes[tribeID].attackWave == attackWave
                    && DAT_TribesState::instance.tribes[tribeID].tribeType == AI::Tribes::AITT_ENGINEERS) {
                    DAT_TroopValueState::instance.attackInfo
                        .tribeIDArray[DAT_TroopValueState::instance.attackInfo.tribeIDArraySize] = tribeID;
                    DAT_TroopValueState::instance.attackInfo.tribeIDArraySize++;
                }
            }
            if (!DAT_TroopValueState::instance.attackInfo.tribeIDArraySize) {
                return;
            }
            for (int i = 0; i < DAT_TroopValueState::instance.attackInfo.tribeIDArraySize; i++) {
                tribeID = DAT_TroopValueState::instance.attackInfo.tribeIDArray[i];
                for (; DAT_TribesState::instance.tribes[tribeID].size && engineerTotal > 0; engineerTotal--) {
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::popUnitFromTribe, DAT_TribesState::ptr)(tribeID);
                }
            }
            int unitID = 0;
            for (int q = 0; q < DAT_TroopValueState::instance.attackInfo.createTribeAmount; q++) {
                int remaining = DAT_TroopValueState::instance.attackInfo.engineerBuildQueue[q].engineerCount;
                int const newTribeID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::createTribe,
                    DAT_TribesState::ptr)(DAT_TribesState::instance.tribes[tribeID].owner, 0);
                DAT_TribesState::instance.tribes[newTribeID].tribeType = AI::Tribes::AITT_ENGINEERS;
                DAT_TribesState::instance.tribes[newTribeID].tribeBehaviorType
                    = Map::Units::STBT_0x410_SIEGE_EQUIPMENT_CONSTRUCTION;
                DAT_TribesState::instance.tribes[newTribeID].attackWave
                    = DAT_TribesState::instance.tribes[tribeID].attackWave;
                DAT_TribesState::instance.tribes[newTribeID].attackInfo_someCounter1
                    = DAT_TribesState::instance.tribes[tribeID].attackInfo_someCounter1;
                if (unitID >= DAT_UnitsState::instance.maxUnitCount) {
                    return;
                }
                // as one for-loop over the units (bound tested first or last) this drops to 0.91-0.99 in quick_diff
                for (;;) {
                    if (DAT_UnitsState::instance.units[unitID].logicalState == Map::Units::ULS_NORMAL
                        && DAT_UnitsState::instance.units[unitID].owner == owner
                        && !DAT_UnitsState::instance.units[unitID].dying
                        && DAT_UnitsState::instance.units[unitID].unitType == Map::Units::UT_E_ENGINEER
                        && !DAT_UnitsState::instance.units[unitID].tribeID) {
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::addUnitToTribe, DAT_TribesState::ptr)(
                            unitID, newTribeID);
                        remaining--;
                        if (remaining <= 0) {
                            break;
                        }
                    }
                    unitID++;
                    if (unitID >= DAT_UnitsState::instance.maxUnitCount) {
                        return;
                    }
                }
                unitID++;
                if (unitID >= DAT_UnitsState::instance.maxUnitCount) {
                    return;
                }
                if (useAttackAngle) {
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
