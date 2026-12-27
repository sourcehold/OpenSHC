#include "../TileMapState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00500690
    // FUNCTION: STRONGHOLDCRUSADER 0x00500310
    void TileMapState::clearMoatDataAtTile(int x, int y)
    {
        for (int moatID = 0; moatID < this->currentMoatCount; moatID++) {
            if (this->moats[moatID].x == x && this->moats[moatID].y == y) {
                DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(Moat), 0, &this->moats[moatID]);
                this->moatTileCount -= 1;
            }
        }
    }

}
}
