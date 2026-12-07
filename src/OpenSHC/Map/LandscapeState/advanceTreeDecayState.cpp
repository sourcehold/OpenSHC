#include "../LandscapeState.func.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004F3080
    void LandscapeState::advanceTreeDecayState(int treeID, int treeUID)
    {
        if (this->trees[treeID].uid != treeUID) {
            return;
        }
        if (this->trees[treeID].treeAdultHoodStageRelatedVisual3 > 0) {
            this->trees[treeID].treeAdultHoodStageRelatedVisual3--;
        }
        if (this->trees[treeID].treeAdultHoodStageRelatedVisual3 <= 0) {
            this->trees[treeID].state = OpenSHC::Map::Trees::TSE_TO_BE_REMOVED;
        }
        this->trees[treeID].zeroUpTo2 = 2;
    }

}
}
