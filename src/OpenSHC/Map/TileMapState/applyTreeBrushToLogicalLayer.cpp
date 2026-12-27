#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BORDER;
    using OpenSHC::Map::LogicHelpers::L_MARSH;
    using OpenSHC::Map::LogicHelpers::L_MOAT;
    using OpenSHC::Map::LogicHelpers::L_SEA;
    using OpenSHC::Map::LogicHelpers::L_TREE_VARIATION;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00509150
    // FUNCTION: STRONGHOLDCRUSADER 0x00508DD0
    void TileMapState::applyTreeBrushToLogicalLayer(int treeID, BOOLEnum noVariation)
    {
        int const brushSize
            = DAT_TerrainDefinedData.BrushSizeArray[DAT_LandscapeState.getValueFrom0UpTo3ForTreeTypeAndTreeStage(
                DAT_LandscapeState.trees[treeID].treeType, DAT_LandscapeState.trees[treeID].stage)];
        int tile = DAT_LandscapeState.trees[treeID].xPosition
            + DAT_ViewportRenderState.translationMatrix[DAT_LandscapeState.trees[treeID].yPosition].addXgetTile;
        int brushY = DAT_LandscapeState.trees[treeID].yPosition;
        int const baseTile = tile;
        int const baseY = brushY;
        for (int tileIndex = 0; tileIndex < brushSize; tileIndex++) {
            this->getTileForBrush(1, tileIndex, &tile, &brushY, baseTile, baseY);
            if ((this->LogicLayer[tile] & L_BORDER) != 0) {
                break;
            }
            if ((this->LogicLayer[tile] & (L_SEA | L_MARSH | L_MOAT)) != 0) {
                continue;
            }
            if (noVariation) {
                this->LogicLayer[tile] &= ~L_TREE_VARIATION;
            } else {
                this->LogicLayer[tile] |= L_TREE_VARIATION;
            }
        }
        DAT_PathFindingState.updateWalkAndPathLayer(
            7, DAT_LandscapeState.trees[treeID].xPosition, DAT_LandscapeState.trees[treeID].yPosition);
    }

}
}
