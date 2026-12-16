#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADER 0x00419C70
        void BuildingsState::updatePathLinkageForGatesKeepsSiegeTowers()
        {
            if (this->pathLinkageKeepWasUpdatedUnk < 1) {
                return;
            }
            this->counter += 1;
            this->pathLinkageKeepWasUpdatedUnk = 0;
            for (int buildingID = 1; buildingID < 2000; ++buildingID) {
                if (DAT_BuildingsState.buildings[buildingID].logicalState == 0
                    || DAT_BuildingsState.buildings[buildingID].logicalState == BLS_REMOVE) {
                    continue;
                }
                if (DAT_BuildingsState.buildings[buildingID].buildingType == BT_GATEHOUSELARGE) {
                    DAT_PathFindingState.updatePathLinkageTileMapRelatedToGates(buildingID);
                } else if (DAT_BuildingsState.buildings[buildingID].buildingType == BT_GATEHOUSESMALL) {
                    DAT_PathFindingState.updatePathLinkageTileMapRelatedToGates(buildingID);
                } else if (DAT_BuildingsState.buildings[buildingID].buildingType == BT_WOODGATE1) {
                    DAT_PathFindingState.updatePathLinkageTileMapRelatedToGates(buildingID);
                } else if (DAT_BuildingsState.buildings[buildingID].buildingType == BT_STONEKEEP) {
                    DAT_PathFindingState.updatePathLinkageTileMapRelatedToKeeps(buildingID);
                } else if (DAT_BuildingsState.buildings[buildingID].buildingType == BT_STRONGHOLD) {
                    DAT_PathFindingState.updatePathLinkageTileMapRelatedToKeeps(buildingID);
                } else if (DAT_BuildingsState.buildings[buildingID].buildingType == BT_KEEPFOUR) {
                    DAT_PathFindingState.updatePathLinkageTileMapRelatedToKeeps(buildingID);
                } else if (DAT_BuildingsState.buildings[buildingID].buildingType == BT_KEEPFIVE) {
                    DAT_PathFindingState.updatePathLinkageTileMapRelatedToKeeps(buildingID);
                } else if (DAT_BuildingsState.buildings[buildingID].buildingType == BT_SIEGETOWER_PLACED) {
                    DAT_PathFindingState.updatePathLinkageTileMapRelatedToSiegeTower(buildingID);
                }
            }
        }

    }
}
}
