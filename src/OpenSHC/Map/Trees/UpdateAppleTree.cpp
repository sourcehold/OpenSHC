#include "../Trees.func.hpp"

#include "OpenSHC/Map/TreesConstants.hpp"

#include "OpenSHC/Globals/DAT_CurrentTreeID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_OrganismDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2A50
    // FUNCTION: STRONGHOLDCRUSADER 0x004F26C0
    void Trees::UpdateAppleTree()
    {
        if (DAT_LandscapeState.trees[DAT_CurrentTreeID].stage < 6) {
            DAT_LandscapeState.trees[DAT_CurrentTreeID].stageTracker += 1;
            if (DAT_LandscapeState.trees[DAT_CurrentTreeID].stageTracker >= DAT_OrganismDefinedData
                    .TreeStageLevels[TT_TREE_APPLE][DAT_LandscapeState.trees[DAT_CurrentTreeID].stage + 1]) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].stageTracker = 0;
                DAT_LandscapeState.trees[DAT_CurrentTreeID].stage += 1;
                if (DAT_LandscapeState.trees[DAT_CurrentTreeID].stage > 5) {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].stage = 0;
                }
            }
            int const color = DAT_LandscapeState.trees[DAT_CurrentTreeID].rng1 & 7;
            DAT_LandscapeState.trees[DAT_CurrentTreeID].appleTreeColorVariation = color;
            if (DAT_LandscapeState.trees[DAT_CurrentTreeID].stage == 0
                && DAT_LandscapeState.trees[DAT_CurrentTreeID].stageTracker < 250) {
                if (color == 0) {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].appleTreeColorVariation = 2;
                } else if (color == 1) {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].appleTreeColorVariation = 4;
                } else if (color == 3) {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].appleTreeColorVariation = 5;
                } else {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].appleTreeColorVariation = 7;
                }
            } else if (DAT_LandscapeState.trees[DAT_CurrentTreeID].stage == 5) {
                if (color == 0) {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].appleTreeColorVariation = 2;
                } else if (color == 1) {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].appleTreeColorVariation = 4;
                } else if (color == 3) {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].appleTreeColorVariation = 5;
                } else {
                    DAT_LandscapeState.trees[DAT_CurrentTreeID].appleTreeColorVariation = 7;
                }
            } else if (color == 2) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].appleTreeColorVariation = 0;
            } else if (color == 4) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].appleTreeColorVariation = 1;
            } else if (color == 5) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].appleTreeColorVariation = 3;
            } else {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].appleTreeColorVariation = 6;
            }
        } else {
            DAT_LandscapeState.trees[DAT_CurrentTreeID].appleTreeColorVariation = 0;
            DAT_LandscapeState.trees[DAT_CurrentTreeID].stageTracker += 1;
            if (DAT_LandscapeState.trees[DAT_CurrentTreeID].stageTracker > BAPT_UPDATES_UNTIL_REMOVED) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].state = 3;
            }
        }
        if (DAT_LandscapeState.trees[DAT_CurrentTreeID].isStrongWindAnimation) {
            if ((char)DAT_OrganismDefinedData.Tree_1_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                <= 0) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex = 0;
                DAT_LandscapeState.trees[DAT_CurrentTreeID].isStrongWindAnimation
                    = DAT_LandscapeState.trees[DAT_CurrentTreeID].windLevel == 2;
            }
        } else if ((char)
                       DAT_OrganismDefinedData.Tree_1_A[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
            <= 0) {
            DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex = 0;
            DAT_LandscapeState.trees[DAT_CurrentTreeID].isStrongWindAnimation
                = DAT_LandscapeState.trees[DAT_CurrentTreeID].windLevel == 2;
        }
        switch (DAT_LandscapeState.trees[DAT_CurrentTreeID].stage) {
        case 0:
        case 6:
            if (DAT_LandscapeState.trees[DAT_CurrentTreeID].isStrongWindAnimation) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].spriteFrame
                    = (char)DAT_OrganismDefinedData
                          .Tree_1_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex];
            } else {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].spriteFrame
                    = (char)DAT_OrganismDefinedData
                          .Tree_1_A[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex];
            }
            break;
        case 1:
            if (DAT_LandscapeState.trees[DAT_CurrentTreeID].isStrongWindAnimation) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].spriteFrame
                    = (char)DAT_OrganismDefinedData
                          .Tree_1_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                    + 25;
            } else {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].spriteFrame
                    = (char)DAT_OrganismDefinedData
                          .Tree_1_A[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                    + 25;
            }
            break;
        case 2:
        case 4:
        case 5:
            if (DAT_LandscapeState.trees[DAT_CurrentTreeID].isStrongWindAnimation) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].spriteFrame
                    = (char)DAT_OrganismDefinedData
                          .Tree_1_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                    + 75;
            } else {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].spriteFrame
                    = (char)DAT_OrganismDefinedData
                          .Tree_1_A[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                    + 75;
            }
            break;
        case 3:
            if (DAT_LandscapeState.trees[DAT_CurrentTreeID].isStrongWindAnimation) {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].spriteFrame
                    = (char)DAT_OrganismDefinedData
                          .Tree_1_B[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                    + 50;
            } else {
                DAT_LandscapeState.trees[DAT_CurrentTreeID].spriteFrame
                    = (char)DAT_OrganismDefinedData
                          .Tree_1_A[DAT_LandscapeState.trees[DAT_CurrentTreeID].animationFrameIndex]
                    + 50;
            }
            break;
        }
        if (DAT_LandscapeState.hideTrees != 0) {
            DAT_LandscapeState.trees[DAT_CurrentTreeID].spriteFrame = 0;
        }
    }

}
}
