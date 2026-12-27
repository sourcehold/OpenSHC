#include "../Buildings.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Buildings/Building.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::Building;
    using OpenSHC::Map::Buildings::BuildingLogicalState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A470
    // FUNCTION: STRONGHOLDCRUSADER 0x0041A460
    void Buildings::VersionUpgradeDestroyDrawbridgesInFirst10Buildings()
    {
        for (int buildingID = 1; buildingID < 2000; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].logicalState != (BuildingLogicalState)0
                && DAT_BuildingsState.buildings[buildingID].buildingType == Buildings::BT_DRAWBRIDGE) {
                DAT_TileMapState.clearDrawBridgeWater(
                    DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y);
                DAT_TileMapState.clearBuildingDisplayFlagsAndEntities(buildingID, 1);
                int x = DAT_BuildingsState.buildings[buildingID].x;
                int y = DAT_BuildingsState.buildings[buildingID].y;
                int orientation = DAT_BuildingsState.buildings[buildingID].buildingVariation;
                int owner = DAT_BuildingsState.buildings[buildingID].owner;
                DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(Building), 0, &DAT_BuildingsState.buildings[buildingID]);
                DAT_TileMapState.buildingPlacementFail = 0;
                DAT_TileMapState.skipPlacementCheck = 1;
                DAT_TileMapState.placeBuilding(owner, x, y, Map::M_MAPPER_DRAWBRIDGE, 5, orientation);
            }
        }
    }

}
}
