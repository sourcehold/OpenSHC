#include "../Trees.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentTreeID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_OrganismDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004F2380
    void Trees::UpdateFruitTree()
    {
        if (DAT_LandscapeState.trees[DAT_CurrentTreeID].zeroUpTo2 != 0) {
            short const frameIndex = DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex;
            if (DAT_LandscapeState.trees[DAT_CurrentTreeID].stage == 0) {
                if (DAT_OrganismDefinedData.Tree_2_A[frameIndex] <= 0) {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex = frameIndex - 1;
                }
            } else if (DAT_OrganismDefinedData.Tree_2_B[frameIndex] <= 0) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex = frameIndex - 1;
            }
        } else {
            int const frameIndex = DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex;
            if (DAT_LandscapeState.trees[DAT_CurrentTreeID].flag) {
                if (DAT_OrganismDefinedData.Tree_1_B[frameIndex] <= 0) {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex = 0;
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].flag
                        = DAT_LandscapeState.trees[DAT_CurrentTreeID].one == 2;
                }
            } else if (DAT_OrganismDefinedData.Tree_1_A[frameIndex] <= 0) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex = 0;
                DAT_LandscapeState.trees[DAT_CurrentTreeID].flag = DAT_LandscapeState.trees[DAT_CurrentTreeID].one == 2;
            }
        }
        switch (DAT_LandscapeState.trees[DAT_CurrentTreeID].stage) {
        case 0: {
            short const zeroUpTo2 = DAT_LandscapeState.trees[DAT_CurrentTreeID].zeroUpTo2;
            if (zeroUpTo2 == 1) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                    = DAT_OrganismDefinedData.Tree_2_A[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                    + 139;
                break;
            }
            if (zeroUpTo2 != 2) {
                if (DAT_LandscapeState.trees[DAT_CurrentTreeID].flag) {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                        = DAT_OrganismDefinedData
                              .Tree_1_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                        + 75;
                } else {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                        = DAT_OrganismDefinedData
                              .Tree_1_A[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                        + 75;
                }
                break;
            }
        }
        default:
            DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk = 146;
            break;
        case 1: {
            short const zeroUpTo2 = DAT_LandscapeState.trees[DAT_CurrentTreeID].zeroUpTo2;
            if (zeroUpTo2 == 1) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                    = DAT_OrganismDefinedData.Tree_2_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                    + 129;
            } else if (zeroUpTo2 == 2) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                    = 140 - DAT_LandscapeState.trees[DAT_CurrentTreeID].treeAdultHoodStageRelatedVisual3;
            } else {
                if (DAT_LandscapeState.trees[DAT_CurrentTreeID].flag) {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                        = DAT_OrganismDefinedData
                              .Tree_1_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                        + 50;
                } else {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                        = DAT_OrganismDefinedData
                              .Tree_1_A[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                        + 50;
                }
            }
            break;
        }
        case 2: {
            short const zeroUpTo2 = DAT_LandscapeState.trees[DAT_CurrentTreeID].zeroUpTo2;
            if (zeroUpTo2 == 1) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                    = DAT_OrganismDefinedData.Tree_2_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                    + 117;
            } else if (zeroUpTo2 == 2) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                    = 130 - DAT_LandscapeState.trees[DAT_CurrentTreeID].treeAdultHoodStageRelatedVisual3;
            } else {
                if (DAT_LandscapeState.trees[DAT_CurrentTreeID].flag) {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                        = DAT_OrganismDefinedData
                              .Tree_1_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                        + 25;
                } else {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                        = DAT_OrganismDefinedData
                              .Tree_1_A[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                        + 25;
                }
            }
            break;
        }
        case 3:
        case 4: {
            short const zeroUpTo2 = DAT_LandscapeState.trees[DAT_CurrentTreeID].zeroUpTo2;
            if (zeroUpTo2 == 1) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                    = DAT_OrganismDefinedData.Tree_2_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                    + 100;
            } else if (zeroUpTo2 == 2) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                    = 118 - DAT_LandscapeState.trees[DAT_CurrentTreeID].treeAdultHoodStageRelatedVisual3;
            } else {
                if (DAT_LandscapeState.trees[DAT_CurrentTreeID].flag) {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                        = DAT_OrganismDefinedData
                              .Tree_1_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex];
                } else {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk
                        = DAT_OrganismDefinedData
                              .Tree_1_A[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex];
                }
            }
            break;
        }
        }
        if (DAT_LandscapeState.field_0x0 != 0) {
            DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameUnk = 148;
        }
    }

}
}
