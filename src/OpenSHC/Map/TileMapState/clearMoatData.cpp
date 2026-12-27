#include "../TileMapState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00500650
    // FUNCTION: STRONGHOLDCRUSADER 0x005002D0
    void TileMapState::clearMoatData(uint moatID)
    {
        if (moatID > 15999) {
            return;
        }
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->moats[moatID]), 0, &this->moats[moatID]);
        this->moatTileCount -= 1;
    }

}
}
