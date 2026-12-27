#include "../TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_TREE;
    using OpenSHC::Map::LogicHelpers::L_TREE_VARIATION;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FBC60
    // FUNCTION: STRONGHOLDCRUSADER 0x004FB8E0
    void TileMapState::clearTreeFootprintFlags(int treeID)
    {
        int const treeX = DAT_LandscapeState.trees[treeID].xPosition;
        int const treeY = DAT_LandscapeState.trees[treeID].yPosition;
        this->OrganismLayer[DAT_LandscapeState.trees[treeID].tile] = 0;
        this->LogicLayer[DAT_LandscapeState.trees[treeID].tile] &= ~L_TREE;
        int index = 0;
        do {
            this->getBuildingSizeIndexMappingData(index, DAT_LandscapeState.trees[treeID].size);
            int const tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + treeY].addXgetTile + treeX
                + this->buildingX;
            index++;
            this->LogicLayer[tile] &= ~L_TREE_VARIATION;
        } while (index < this->constructionTileCount);
    }

}
}
