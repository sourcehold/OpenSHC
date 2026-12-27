#include "../Trees.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentTreeID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2D00
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2970
    void Trees::UpdateCycad()
    {
        int const treeID = DAT_CurrentTreeID;
        int const frame = (DAT_LandscapeState.trees[treeID].rng1 & 3) + 4;
        DAT_LandscapeState.trees[treeID].spriteFrame = frame;
        if (frame == 7) {
            DAT_LandscapeState.trees[treeID].spriteFrame = 6;
        }
        DAT_LandscapeState.trees[treeID].animationFrame2Unk = DAT_LandscapeState.trees[treeID].spriteFrame;
    }

}
}
