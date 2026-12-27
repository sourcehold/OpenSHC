#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00459420
    // FUNCTION: STRONGHOLDCRUSADER 0x004591F0
    void GameStateStructures::despawnPeasantOrWorker(int playerID)
    {
        for (int unitID = 1; unitID < (int)DAT_UnitsState.maxUnitCount; ++unitID) {
            if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                && DAT_UnitsState.units[unitID].dying == 0 && DAT_UnitsState.units[unitID].owner == playerID
                && DAT_UnitsState.units[unitID].unitType == Map::Units::UT_PEASANT) {
                DAT_UnitsState.clearHiddenFlagAndUpdatePosition(unitID);
                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitID);
                DAT_UnitsState.units[unitID].state.generic = Map::Units::States::US_DISAPPEAR;
                DAT_UnitsState.units[unitID].buildingID = 0;
                DAT_UnitsState.units[unitID].updateTickTracker = 0;
                return;
            }
        }
        int despawnUnitID = 0;
        int highestPriority = 0;
        for (int unitID = 1; unitID < (int)DAT_UnitsState.maxUnitCount; ++unitID) {
            if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                && DAT_UnitsState.units[unitID].dying == 0 && DAT_UnitsState.units[unitID].owner == playerID
                && DAT_UnitsState.units[unitID].isSelectable_OR_matchTime == 0
                && DAT_UnitsState.units[unitID].isLargeUnit == 0 && DAT_UnitsState.units[unitID].isStalked == 0) {
                int despawnPriority;
                switch (DAT_UnitsState.units[unitID].unitType) {
                case Map::Units::UT_WHEATFARMER:
                    despawnPriority = DSPP_WHEAT_FARMER;
                    break;
                case Map::Units::UT_HOPSFARMER:
                    despawnPriority = DSPP_HOPS_FARMER;
                    break;
                case Map::Units::UT_APPLEFARMER:
                    despawnPriority = DSPP_APPLE_FARMER;
                    break;
                case Map::Units::UT_DAIRYFARMER:
                    despawnPriority = DSPP_DAIRY_FARMER;
                    break;
                case Map::Units::UT_HUNTER:
                    despawnPriority = DSPP_HUNTER;
                    break;
                case Map::Units::UT_MILLER:
                    despawnPriority = DSPP_MILLER;
                    break;
                case Map::Units::UT_BAKER:
                    despawnPriority = DSPP_BAKER;
                    break;
                case Map::Units::UT_WOODCUTTER:
                    despawnPriority = DSPP_WOODCUTTER;
                    break;
                case Map::Units::UT_QUARRYMASON:
                    despawnPriority = DSPP_QUARRY_MASON;
                    break;
                case Map::Units::UT_QUARRYWORKER:
                    despawnPriority = DSPP_QUARRY_WORKER;
                    break;
                case Map::Units::UT_PITCHMAN:
                    despawnPriority = DSPP_PITCHMAN;
                    break;
                case Map::Units::UT_MINER:
                    despawnPriority = DSPP_MINER;
                    break;
                case Map::Units::UT_TRANSPORTMINER:
                    despawnPriority = DSPP_TRANSPORT_MINER;
                    break;
                case Map::Units::UT_FLETCHER:
                    despawnPriority = DSPP_FLETCHER;
                    break;
                case Map::Units::UT_BREWER:
                    despawnPriority = DSPP_BREWER;
                    break;
                case Map::Units::UT_POLETURNER:
                    despawnPriority = DSPP_POLETURNER;
                    break;
                case Map::Units::UT_SMITH:
                    despawnPriority = DSPP_SMITH;
                    break;
                case Map::Units::UT_ARMORER:
                    despawnPriority = DSPP_ARMORER;
                    break;
                case Map::Units::UT_TANNER:
                    despawnPriority = DSPP_TANNER;
                    break;
                case Map::Units::UT_PRIEST:
                    despawnPriority = DSPP_PRIEST;
                    break;
                case Map::Units::UT_HEALER:
                    despawnPriority = DSPP_HEALER;
                    break;
                case Map::Units::UT_INNKEEPER:
                    despawnPriority = DSPP_INNKEEPER;
                    break;
                default:
                    continue;
                }
                if (despawnPriority > highestPriority) {
                    highestPriority = despawnPriority;
                    despawnUnitID = unitID;
                }
            }
        }
        if (despawnUnitID != 0) {
            DAT_UnitsState.clearHiddenFlagAndUpdatePosition(despawnUnitID);
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(despawnUnitID);
            DAT_UnitsState.units[despawnUnitID].state.generic = Map::Units::States::US_DISAPPEAR;
            DAT_UnitsState.units[despawnUnitID].buildingID = 0;
            DAT_UnitsState.units[despawnUnitID].updateTickTracker = 0;
        }
    }

}
}
