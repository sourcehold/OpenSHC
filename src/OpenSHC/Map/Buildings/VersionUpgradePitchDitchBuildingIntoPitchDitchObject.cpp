#include "../Buildings.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Buildings/Building.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::Building;
    using OpenSHC::Map::Buildings::BuildingLogicalState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A530
    // FUNCTION: STRONGHOLDCRUSADER 0x0041A520
    void Buildings::VersionUpgradePitchDitchBuildingIntoPitchDitchObject()
    {
        for (int buildingID = 1; buildingID < 2000; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].logicalState != (BuildingLogicalState)0
                && DAT_BuildingsState.buildings[buildingID].buildingType == Buildings::BT_PITCHDITCH) {
                DAT_TileMapState.BuildingLayer[DAT_BuildingsState.buildings[buildingID].currentTilePositionAdjusted]
                    = 0;
                DAT_TileMapState.LogicLayer[DAT_BuildingsState.buildings[buildingID].currentTilePositionAdjusted]
                    &= ~LogicHelpers::L_BUILDING;
                DAT_TileMapState.BuildingWasLayer[DAT_BuildingsState.buildings[buildingID].currentTilePositionAdjusted]
                    = 0;
                DAT_TileMapState.HeightLayer[DAT_BuildingsState.buildings[buildingID].currentTilePositionAdjusted]
                    = DAT_TileMapState
                          .DefaultHeightLayer[DAT_BuildingsState.buildings[buildingID].currentTilePositionAdjusted];
                DAT_TileMapState.placePitchDitch(DAT_BuildingsState.buildings[buildingID].owner,
                    DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y);
                DAT_PathFindingState.updateWalkAndPathLayer(
                    4, DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y);
                DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(Building), 0, &DAT_BuildingsState.buildings[buildingID]);
            }
        }
    }

}
}
