#include "../Rocks.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Rocks/Rock.hpp"

#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Rocks::Rock;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F3C90
    // FUNCTION: STRONGHOLDCRUSADER 0x004F3900
    void Rocks::VersionUpgradeClearRocks2000To3999()
    {
        for (int i = 2000; i < 4000; ++i) {
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(DAT_LandscapeState.rocks[i]), 0, &DAT_LandscapeState.rocks[i]);
        }
    }

}
}
