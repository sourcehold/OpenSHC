#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00419970
        // FUNCTION: STRONGHOLDCRUSADER 0x00419960
        void BuildingsState::updatePathLinkageTileMap(int param_1)
        {
            for (int buildingID = 1; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (DAT_BuildingsState.buildings[buildingID].logicalState != 0
                    && (DAT_BuildingsState.buildings[buildingID].buildingType == BT_GATEHOUSELARGE
                        || DAT_BuildingsState.buildings[buildingID].buildingType == BT_GATEHOUSESMALL)) {
                    if (param_1 == 1) {
                        DAT_BuildingsState.buildings[buildingID].savedGatePhase
                            = (char)DAT_BuildingsState.buildings[buildingID].gatePhase;
                        DAT_BuildingsState.buildings[buildingID].gatePhase = OpenSHC::Map::Buildings::Enums::GP_CLOSED;
                    } else if (param_1 == 2) {
                        DAT_BuildingsState.buildings[buildingID].savedGatePhase
                            = (char)DAT_BuildingsState.buildings[buildingID].gatePhase;
                        DAT_BuildingsState.buildings[buildingID].gatePhase = OpenSHC::Map::Buildings::Enums::GP_OPEN;
                    } else {
                        DAT_BuildingsState.buildings[buildingID].gatePhase
                            = (byte)DAT_BuildingsState.buildings[buildingID].savedGatePhase;
                    }
                    int const climbDataID = DAT_BuildingsState.buildings[buildingID].laddermanDataID;
                    if (DAT_BuildingsState.buildings[buildingID].gatePhase
                        == OpenSHC::Map::Buildings::Enums::GP_CLOSED) {
                        DAT_PathFindingState.climbData[climbDataID].isRecognizedByPathfinding = 0;
                    } else {
                        DAT_PathFindingState.climbData[climbDataID].isRecognizedByPathfinding = 1;
                    }
                    DAT_PathFindingState.updateGatePassagePathLinkage(buildingID);
                }
            }
        }

    }
}
}
