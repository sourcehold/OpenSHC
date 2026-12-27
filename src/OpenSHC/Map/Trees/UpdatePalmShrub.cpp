#include "../Trees.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentTreeID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_OrganismDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F29D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2640
    void Trees::UpdatePalmShrub()
    {
        if (DAT_LandscapeState.trees[DAT_CurrentTreeID].isStrongWindAnimation) {
            if (DAT_OrganismDefinedData.Tree_1_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                <= 0) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex = 0;
                DAT_LandscapeState.trees[DAT_CurrentTreeID].isStrongWindAnimation
                    = DAT_LandscapeState.trees[DAT_CurrentTreeID].windLevel == 2;
            }
        } else if (DAT_OrganismDefinedData.Tree_1_A[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
            <= 0) {
            DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex = 0;
            DAT_LandscapeState.trees[DAT_CurrentTreeID].isStrongWindAnimation
                = DAT_LandscapeState.trees[DAT_CurrentTreeID].windLevel == 2;
        }
        if (DAT_LandscapeState.trees[DAT_CurrentTreeID].isStrongWindAnimation) {
            DAT_LandscapeState.trees[DAT_CurrentTreeID].spriteFrame
                = DAT_OrganismDefinedData.Tree_1_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex];
        } else {
            DAT_LandscapeState.trees[DAT_CurrentTreeID].spriteFrame
                = DAT_OrganismDefinedData.Tree_1_A[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex];
        }
        if (DAT_LandscapeState.hideTrees != 0) {
            DAT_LandscapeState.trees[DAT_CurrentTreeID].spriteFrame = 0;
        }
    }

}
}
