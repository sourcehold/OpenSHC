#include "../Map.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005016D0
// FUNCTION: STRONGHOLDCRUSADER 0x00501350
void Map::UpgradeMapLogicRemoveFlatStairs()
{
    for (int tile = 0; tile < OpenSHC::Map::MC_MAP_TILES_COUNT; ++tile) {
        if ((DAT_TileMapState.LogicLayer[tile] & LogicHelpers::L_STAIRS) != 0
            && DAT_TileMapState.HeightLayer[tile] <= DAT_TileMapState.DefaultHeightLayer[tile]) {
            DAT_TileMapState.HeightLayer[tile] = DAT_TileMapState.DefaultHeightLayer[tile];
            DAT_TileMapState.LogicLayer[tile] &= ~LogicHelpers::L_WALL_OR_GATEHOUSE;
            DAT_TileMapState.LogicLayer[tile] &= ~LogicHelpers::L_CRENEL;
            DAT_TileMapState.LogicLayer[tile] &= ~LogicHelpers::L_STAIRS;
            DAT_TileMapState.LogicLayer[tile] &= ~LogicHelpers::L_LOW_WALL;
            DAT_TileMapState.LogicLayer[tile] &= ~LogicHelpers::L_CRENEL_MERLON;
        }
    }
}

}
