#include "../Map.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501810
// FUNCTION: STRONGHOLDCRUSADER 0x00501490
void Map::UpgradeMapLogicToVersion_102()
{
    // Older maps stored the logic layer as 16-bit values: widen them in place
    ushort oldLogicLayer[OpenSHC::Map::MC_MAP_TILES_COUNT];
    DAT_LowLevelMemory.copyData(sizeof(oldLogicLayer), DAT_TileMapState.LogicLayer, oldLogicLayer);
    for (int tile = 0; tile < OpenSHC::Map::MC_MAP_TILES_COUNT; ++tile) {
        DAT_TileMapState.LogicLayer[tile] = oldLogicLayer[tile];
    }
}

}
