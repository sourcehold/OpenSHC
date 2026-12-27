#include "../Trees.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentTreeID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2D50
    // FUNCTION: STRONGHOLDCRUSADER 0x004F29C0
    void Trees::UpdatePricklyPear()
    {
        int const treeID = DAT_CurrentTreeID;
        int const frame = (DAT_LandscapeState.trees[treeID].rng1 & 3) + 7;
        DAT_LandscapeState.trees[treeID].spriteFrame = frame;
        if (frame == 10) {
            DAT_LandscapeState.trees[treeID].spriteFrame = 9;
        }
        DAT_LandscapeState.trees[treeID].animationFrame2Unk = DAT_LandscapeState.trees[treeID].spriteFrame;
    }

}
}
