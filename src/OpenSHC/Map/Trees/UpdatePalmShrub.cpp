#include "../Trees.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentTreeID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_OrganismDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004F2640
    void Trees::UpdatePalmShrub()
    {
        if (DAT_LandscapeState.trees[DAT_CurrentTreeID].flag) {
            if (DAT_OrganismDefinedData.Tree_1_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                <= 0) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex = 0;
                DAT_LandscapeState.trees[DAT_CurrentTreeID].flag = DAT_LandscapeState.trees[DAT_CurrentTreeID].one == 2;
            }
        } else if (DAT_OrganismDefinedData.Tree_1_A[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
            <= 0) {
            DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex = 0;
            DAT_LandscapeState.trees[DAT_CurrentTreeID].flag = DAT_LandscapeState.trees[DAT_CurrentTreeID].one == 2;
        }
        if (DAT_LandscapeState.trees[DAT_CurrentTreeID].flag) {
            DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                = DAT_OrganismDefinedData.Tree_1_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex];
        } else {
            DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                = DAT_OrganismDefinedData.Tree_1_A[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex];
        }
        if (DAT_LandscapeState.field_0x0 != 0) {
            DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk = 0;
        }
    }

}
}
