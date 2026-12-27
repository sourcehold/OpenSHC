#include "../LandscapeState.func.hpp"

#include "OpenSHC/Globals/DAT_OrganismDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F23B0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2020
    void LandscapeState::resetTreeWoodAndHealthForStage(int treeID, int stage)
    {
        int const treeType = this->trees[treeID].treeType;
        short const woodChunks = DAT_OrganismDefinedData.TreeRelated1[treeType][stage];
        this->trees[treeID].stageRelated4 = woodChunks;
        this->trees[treeID].woodChunksLeft = woodChunks;
        short const stageRelated1 = DAT_OrganismDefinedData.TreeStageHealth[treeType][stage];
        this->trees[treeID].maxHealth = stageRelated1;
        this->trees[treeID].health = stageRelated1;
    }

}
}
