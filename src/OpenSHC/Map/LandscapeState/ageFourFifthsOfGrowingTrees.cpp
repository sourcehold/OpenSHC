#include "../LandscapeState.func.hpp"

#include "OpenSHC/Map/LandscapeStateConstants.hpp"

#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F3130
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2DA0
    void LandscapeState::ageFourFifthsOfGrowingTrees()
    {
        for (int treeID = 1; treeID < this->maxTreeCount; treeID++) {
            if (this->trees[treeID].state == OpenSHC::Map::Trees::TSE_UNUSED) {
                continue;
            }
            int const treeType = this->trees[treeID].treeType;
            if (treeType >= OpenSHC::Map::Trees::TT_TREE_OLIVE && treeType <= OpenSHC::Map::Trees::TT_TREE_CHERRY
                && this->trees[treeID].stage >= 2 && this->trees[treeID].stage <= 4
                && (SEC_RNG.currentNumber2 ^ this->trees[treeID].rng1) % TRAG_SPARED_ONE_IN != 0) {
                this->trees[treeID].stage = 5;
            }
        }
    }

}
}
