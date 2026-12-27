#include "../Map.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501AB0
// FUNCTION: STRONGHOLDCRUSADER 0x00501730
void Map::UpgradeMapLogicToVersion_147()
{
    for (int tile = 0; tile < OpenSHC::Map::MC_MAP_TILES_COUNT; ++tile) {
        if (DAT_TileMapState.DefaultHeightLayer[tile] > 156) {
            DAT_TileMapState.HeightLayer[tile] += 156 - DAT_TileMapState.DefaultHeightLayer[tile];
            DAT_TileMapState.DefaultHeightLayer[tile] = 156;
        }
    }
}

}
