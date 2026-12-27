#include "../LandscapeState.func.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F3410
    // FUNCTION: STRONGHOLDCRUSADER 0x004F3080
    void LandscapeState::advanceTreeDecayState(int treeID, int treeUID)
    {
        if (this->trees[treeID].uid != treeUID) {
            return;
        }
        if (this->trees[treeID].woodChunksLeft > 0) {
            this->trees[treeID].woodChunksLeft--;
        }
        if (this->trees[treeID].woodChunksLeft <= 0) {
            this->trees[treeID].state = OpenSHC::Map::Trees::TSE_TO_BE_REMOVED;
        }
        this->trees[treeID].fellState = 2;
    }

}
}
