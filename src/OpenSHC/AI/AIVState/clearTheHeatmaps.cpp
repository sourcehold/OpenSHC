#include "../AIVState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004EE020
    // FUNCTION: STRONGHOLDCRUSADER 0x004EDC90
    void AIVState::clearTheHeatmaps()
    {
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->heatMaps), 0, this->heatMaps);
    }

}
}
