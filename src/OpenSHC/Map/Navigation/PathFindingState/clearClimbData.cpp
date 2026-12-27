#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A4CF0
        // FUNCTION: STRONGHOLDCRUSADER 0x004A4B80
        void PathFindingState::clearClimbData(int climbID)
        {
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->climbData[climbID]), 0, &this->climbData[climbID]);
        }

    }
}
}
