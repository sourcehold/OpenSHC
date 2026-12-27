#include "../LandscapeState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/LandscapeStateConstants.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F39A0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F3610
    int LandscapeState::selectClosestAppleTree(int xPosition, int yPosition, int param_3)
    {
        int closestDistance = 1000;
        int closestTreeID = 0;
        for (int treeID = 1; treeID < this->maxTreeCount; ++treeID) {
            if (this->trees[treeID].state == 2 && this->trees[treeID].treeType == Trees::TT_TREE_APPLE
                && this->trees[treeID].stage == 3) {
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                    xPosition, yPosition, this->trees[treeID].xPosition, this->trees[treeID].yPosition);
                if (DAT_DirectionAlgorithmState.distanceHigh < closestDistance) {
                    closestDistance = DAT_DirectionAlgorithmState.distanceHigh;
                    closestTreeID = treeID;
                }
            }
        }
        if (closestDistance >= APTS_MAX_DISTANCE) {
            return 0;
        }
        if (closestTreeID <= 0) {
            return 0;
        }
        this->x = this->trees[closestTreeID].xPosition;
        this->y = this->trees[closestTreeID].yPosition;
        if (param_3 == 0) {
            this->x -= 2;
        } else if (param_3 == 1) {
            this->y += 2;
        } else if (param_3 == 2) {
            this->x += 2;
        } else {
            this->y -= 2;
        }
        return closestTreeID;
    }

}
}
