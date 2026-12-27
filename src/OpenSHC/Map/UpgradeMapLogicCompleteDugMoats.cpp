#include "../Map.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501AE0
// FUNCTION: STRONGHOLDCRUSADER 0x00501760
void Map::UpgradeMapLogicCompleteDugMoats()
{
    for (int moatID = 0; moatID < 16000; ++moatID) {
        // The moat tile is read as a full dword
        if (DAT_TileMapState.moats[moatID].owner != 0 && DAT_TileMapState.moats[moatID].stage == 1
            && (DAT_TileMapState.LogicLayer[*(uint*)&DAT_TileMapState.moats[moatID].tile] & LogicHelpers::L_MOAT)
                != 0) {
            DAT_TileMapState.moats[moatID].stage = 2;
            DAT_TileMapState.moats[moatID].fillProgress = 4;
        }
    }
}

}
