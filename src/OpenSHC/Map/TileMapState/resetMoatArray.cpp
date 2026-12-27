#include "../TileMapState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Moat.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Moat;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00500A00
    // FUNCTION: STRONGHOLDCRUSADER 0x00500680
    void TileMapState::resetMoatArray()
    {
        for (int i = 0; i < 16000; ++i) {
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->moats[i]), 0, &this->moats[i]);
        }
        this->moatTileCount = 0;
    }

}
}
