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

    // FUNCTION: STRONGHOLDCRUSADER 0x0041A520
    void Buildings::VersionUpgradePitchDitchBuildingIntoPitchDitchObject()
    {
        for (int buildingID = 1; buildingID < 2000; ++buildingID) {
            if (DAT_BuildingsState::instance.buildings[buildingID].logicalState != (BuildingLogicalState)0
                && DAT_BuildingsState::instance.buildings[buildingID].buildingType == Buildings::BT_PITCHDITCH) {
                DAT_TileMapState::instance
                    .BuildingLayer[DAT_BuildingsState::instance.buildings[buildingID].currentTilePositionAdjusted] = 0;
                DAT_TileMapState::instance
                    .LogicLayer[DAT_BuildingsState::instance.buildings[buildingID].currentTilePositionAdjusted]
                    &= ~LogicHelpers::L_BUILDING;
                DAT_TileMapState::instance
                    .BuildingWasLayer[DAT_BuildingsState::instance.buildings[buildingID].currentTilePositionAdjusted]
                    = 0;
                DAT_TileMapState::instance
                    .HeightLayer[DAT_BuildingsState::instance.buildings[buildingID].currentTilePositionAdjusted]
                    = DAT_TileMapState::instance.DefaultHeightLayer[DAT_BuildingsState::instance.buildings[buildingID]
                            .currentTilePositionAdjusted];
                MACRO_CALL_MEMBER(TileMapState_Func::placePitchDitch, DAT_TileMapState::ptr)(
                    DAT_BuildingsState::instance.buildings[buildingID].owner,
                    DAT_BuildingsState::instance.buildings[buildingID].x,
                    DAT_BuildingsState::instance.buildings[buildingID].y);
                MACRO_CALL_MEMBER(Navigation::PathFindingState_Func::updateWalkAndPathLayer, DAT_PathFindingState::ptr)(
                    4, DAT_BuildingsState::instance.buildings[buildingID].x,
                    DAT_BuildingsState::instance.buildings[buildingID].y);
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(Building), 0, &DAT_BuildingsState::instance.buildings[buildingID]);
            }
        }
    }

}
}
