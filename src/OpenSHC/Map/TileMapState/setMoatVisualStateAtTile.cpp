#include "../TileMapState.func.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00500AA0
    // FUNCTION: STRONGHOLDCRUSADER 0x00500720
    void TileMapState::setMoatVisualStateAtTile(int tile, undefined4 zeroOrTwo)
    {
        int const moatID = this->returnOwnedMoatAtTile(tile);
        if (moatID != 0) {
            this->moats[moatID].zeroOrTwo = zeroOrTwo;
        }
    }

}
}
