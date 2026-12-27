#include "../WildlifeState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052BE10
    // FUNCTION: STRONGHOLDCRUSADER 0x0052B9F0
    void WildlifeState::clearWildlifeState()
    {
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_WildlifeState.grid), 0, DAT_WildlifeState.grid);
    }

}
}
