#include "../Map.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005017C0
// FUNCTION: STRONGHOLDCRUSADER 0x00501440
void Map::UpgradeMapLogicToVersion_128()
{
    for (int tile = 0; tile < OpenSHC::Map::MC_MAP_TILES_COUNT; ++tile) {
        if ((DAT_TileMapState.LogicLayer[tile] & LogicHelpers::L_MOAT) != 0) {
            int moatID = DAT_TileMapState.returnOwnedMoatAtTile(tile);
            if (moatID != 0 && DAT_TileMapState.moats[moatID].stage == 2
                && DAT_TileMapState.moats[moatID].fillProgress == 4) {
                DAT_TileMapState.HeightLayer[tile] = 0;
            }
        }
    }
}

}
