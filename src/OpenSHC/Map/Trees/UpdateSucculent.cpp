#include "../Trees.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentTreeID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2CB0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2920
    void Trees::UpdateSucculent()
    {
        int const treeID = DAT_CurrentTreeID;
        int const frame = (DAT_LandscapeState.trees[treeID].rng1 & 3) + 1;
        DAT_LandscapeState.trees[treeID].spriteFrame = frame;
        if (frame == 4) {
            DAT_LandscapeState.trees[treeID].spriteFrame = 3;
        }
        DAT_LandscapeState.trees[treeID].animationFrame2Unk = DAT_LandscapeState.trees[treeID].spriteFrame;
    }

}
}
