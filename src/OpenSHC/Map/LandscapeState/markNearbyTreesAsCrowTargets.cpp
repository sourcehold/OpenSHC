#include "../LandscapeState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/LandscapeStateConstants.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F3460
    // FUNCTION: STRONGHOLDCRUSADER 0x004F30D0
    void LandscapeState::markNearbyTreesAsCrowTargets(int x, int y)
    {
        for (int treeID = 1; treeID < this->maxTreeCount; treeID++) {
            if (this->trees[treeID].state != OpenSHC::Map::Trees::TSE_ALIVE) {
                continue;
            }
            if (this->trees[treeID].stage >= 4) {
                continue;
            }
            if (!this->isTreeAdult(treeID, this->trees[treeID].uid)) {
                continue;
            }
            DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                x, y, this->trees[treeID].xPosition, this->trees[treeID].yPosition);
            if (DAT_DirectionAlgorithmState.distanceHigh < CRWT_TREE_RANGE) {
                this->trees[treeID].hasCrow = 1;
            }
        }
    }

}
}
