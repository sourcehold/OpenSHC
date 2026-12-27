#include "../Trees.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentTreeID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2C80
    // FUNCTION: STRONGHOLDCRUSADER 0x004F28F0
    void Trees::UpdatePipeCactus()
    {
        int const frame = (DAT_LandscapeState.trees[DAT_CurrentTreeID].rng1 & 7U) + 10;
        DAT_LandscapeState.trees[DAT_CurrentTreeID].spriteFrame = frame;
        DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrame2Unk = frame;
    }

}
}
