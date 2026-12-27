#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00419A40
        // FUNCTION: STRONGHOLDCRUSADER 0x00419A30
        void BuildingsState::initializeGatePathfindingForOwner(int param_1)
        {
            for (int buildingID = 1; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (DAT_BuildingsState.buildings[buildingID].logicalState != 0
                    && DAT_BuildingsState.buildings[buildingID].owner == param_1
                    && (DAT_BuildingsState.buildings[buildingID].buildingType == BT_GATEHOUSELARGE
                        || DAT_BuildingsState.buildings[buildingID].buildingType == BT_GATEHOUSESMALL)
                    && DAT_BuildingsState.buildings[buildingID].capturingPlayerID == 0) {
                    DAT_PathFindingState.climbData[DAT_BuildingsState.buildings[buildingID].laddermanDataID]
                        .isRecognizedByPathfinding = 1;
                    DAT_BuildingsState.buildings[buildingID].gatePhase = OpenSHC::Map::Buildings::Enums::GP_OPEN;
                    DAT_BuildingsState.buildings[buildingID].gateCommand = OpenSHC::Map::Buildings::Enums::GC_OPEN;
                    DAT_BuildingsState.buildings[buildingID].gateCloseOpenTimer = GAO_INITIAL_OPEN_TICKS;
                    DAT_PathFindingState.updateGatePassagePathLinkage(buildingID);
                }
            }
        }

    }
}
}
