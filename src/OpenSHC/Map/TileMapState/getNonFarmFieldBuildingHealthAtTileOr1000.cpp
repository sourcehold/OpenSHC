#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_APPLE;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_DAIRY;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_HOP;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_WHEAT;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F84E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F8160
    int TileMapState::getNonFarmFieldBuildingHealthAtTileOr1000(int tile)
    {
        short buildingID = this->BuildingLayer[tile];
        if (buildingID <= 0) {
            return 1000;
        }
        if (DAT_BuildingsState.buildings[buildingID].logicalState == 0) {
            return 1000;
        }
        if (DAT_BuildingsState.buildings[buildingID].logicalState == OpenSHC::Map::Buildings::BLS_REMOVE) {
            return 1000;
        }
        if (DAT_BuildingsState.buildings[buildingID].currentHealth == 0) {
            return 1000;
        }
        if (!DAT_BuildingDefinedData.BuildingTypeHasHealth[DAT_BuildingsState.buildings[buildingID].buildingType]) {
            return 1000;
        }

        if ((this->LogicLayer[tile] & (L_FARM_FIELD_WHEAT | L_FARM_FIELD_HOP | L_FARM_FIELD_APPLE | L_FARM_FIELD_DAIRY))
            != 0) {
            return 1000;
        }
        return DAT_BuildingsState.buildings[buildingID].currentHealth;
    }

}
}
