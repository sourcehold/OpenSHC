#include "../LandscapeState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2400
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2070
    void LandscapeState::removeTree(int treeID)
    {
        DAT_TileMapState.clearTreeFootprintFlags(treeID);
        DAT_PathFindingState.updatePathLinkagesInAllEightDirections(
            this->trees[treeID].yPosition, this->trees[treeID].tile);
        DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
        DAT_TileMapState.applyTreeBrushToLogicalLayer(treeID, 1);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->trees[treeID]), 0, &this->trees[treeID]);
    }

}
}
