#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Enums/ClimbDataType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x004A9510
        int PathFindingState::createClimbData(int size, int buildingID, int unitID, int direction, int param_5)
        {
            // the bound is tested before the slot, so a full table returns 0 straight from the loop
            int climbID = 1;
            for (;; ++climbID) {
                if (climbID >= countof(this->climbData)) {
                    return 0;
                }
                if (!this->climbData[climbID].canBeUsed) {
                    break;
                }
            }
            this->climbData[climbID].canBeUsed = TRUE;
            this->climbData[climbID].type = size;
            this->climbData[climbID].isRecognizedByPathfinding = 0;
            this->climbData[climbID].climbDataRelated = DAT_GameCore::instance.uniqueGameObjectTracker;
            ++DAT_GameCore::instance.uniqueGameObjectTracker;
            this->climbData[climbID].buildingID = buildingID;
            this->climbData[climbID].unitID = unitID;
            if (buildingID != 0) {
                this->climbData[climbID].sourceUID = DAT_BuildingsState::instance.buildings[buildingID].uid;
                this->climbData[climbID].owner = DAT_BuildingsState::instance.buildings[buildingID].owner;
                this->climbData[climbID].bottomXPosition = DAT_BuildingsState::instance.buildings[buildingID].x;
                this->climbData[climbID].bottomYPosition = DAT_BuildingsState::instance.buildings[buildingID].y;
                this->climbData[climbID].bottomTilePosition
                    = DAT_BuildingsState::instance.buildings[buildingID].currentTilePositionAdjusted;
                // one test and return per size: the original merges them into two blocks (|| or a range reads lower)
                if (size == OpenSHC::Map::Enums::CDT_6Unk) {
                    this->climbData[climbID].ladderDirection = direction;
                    return climbID;
                }
                if (size == OpenSHC::Map::Enums::CDT_BUILDING_5Unk) {
                    this->climbData[climbID].ladderDirection = direction;
                    return climbID;
                }
                if (size == OpenSHC::Map::Enums::CDT_BUILDING_4Unk) {
                    this->climbData[climbID].ladderDirection = direction;
                    return climbID;
                }
                if (size == OpenSHC::Map::Enums::CDT_BUILDING_3Unk) {
                    this->climbData[climbID].ladderDirection = direction;
                }
                return climbID;
            }
            if (unitID != 0) {
                this->climbData[climbID].sourceUID = DAT_UnitsState::instance.units[unitID].uid;
                this->climbData[climbID].owner = DAT_UnitsState::instance.units[unitID].owner;
                this->climbData[climbID].bottomXPosition = DAT_UnitsState::instance.units[unitID].x;
                this->climbData[climbID].bottomYPosition = DAT_UnitsState::instance.units[unitID].y;
                this->climbData[climbID].bottomTilePosition = DAT_UnitsState::instance.units[unitID].tile;
                DAT_UnitsState::instance.units[unitID].wallDataID = (short)climbID;
                return climbID;
            }
            // neither a building nor a unit: nothing to climb
            MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::clearClimbData, this)(climbID);
            return climbID;
        }

    }
}
}
