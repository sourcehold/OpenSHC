#include "../TileMapState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/PitchDitch.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::PitchDitch;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00500B50
    // FUNCTION: STRONGHOLDCRUSADER 0x005007D0
    void TileMapState::resetPitchDitchArray()
    {
        this->maxPitchDitchCount = 4000;
        for (int i = 0; i < 4000; ++i) {
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->pitchDitches[i]), 0, &this->pitchDitches[i]);
        }
    }

}
}
