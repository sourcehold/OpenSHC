#include "../Map.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADER 0x005011C0
void Map::UpgradeMapLogicToVersion_125()
{
    for (int tile = 0; tile < OpenSHC::Map::MC_MAP_TILES_COUNT; ++tile) {
        if (DAT_TileMapState::instance.HeightLayer[tile] == 80) {
            DAT_TileMapState::instance.Logic2Layer[tile] = 4;
        } else if (DAT_TileMapState::instance.HeightLayer[tile] == 130) {
            DAT_TileMapState::instance.Logic2Layer[tile] = 8;
        }
    }
}

}
