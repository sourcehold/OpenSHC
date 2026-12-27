#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FFE90
    // FUNCTION: STRONGHOLDCRUSADER 0x004FFB10
    int TileMapState::getTotalHeightAtTile(int tile)
    {
        int buildingID = this->BuildingLayer[tile];
        if (buildingID != 0) {
            if (DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_GATEHOUSELARGE) {
                return DAT_BuildingsState.getBuildingHeightForBuildingID(buildingID) + this->DefaultHeightLayer[tile];
            }
            if (DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_GATEHOUSESMALL) {
                return DAT_BuildingsState.getBuildingHeightForBuildingID(buildingID) + this->DefaultHeightLayer[tile];
            }
            return DAT_BuildingsState.getBuildingHeightForBuildingID(buildingID) + this->HeightLayer[tile];
        }
        return this->HeightLayer[tile];
    }

}
}
