#include "../Trees.func.hpp"

#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Trees/TreeType.hpp"

#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F3B40
    // FUNCTION: STRONGHOLDCRUSADER 0x004F37B0
    void Trees::VersionUpgradeFixFruitTreeOriginsAndSpacing()
    {
        for (int treeID = 1; treeID < 2000; ++treeID) {
            if (DAT_LandscapeState.trees[treeID].treeType == Trees::TT_TREE_OLIVE
                || DAT_LandscapeState.trees[treeID].treeType == Trees::TT_TREE_DATE
                || DAT_LandscapeState.trees[treeID].treeType == Trees::TT_TREE_COCONUT
                || DAT_LandscapeState.trees[treeID].treeType == Trees::TT_TREE_CHERRY) {
                DAT_LandscapeState.trees[treeID].gmOriginX
                    = DAT_TextureRenderCoreObject
                          .gmFileHeaderColorpaletteArray[DAT_LandscapeState.trees[treeID].treeGmID]
                          .originX;
                DAT_LandscapeState.trees[treeID].gmOriginY
                    = DAT_TextureRenderCoreObject
                          .gmFileHeaderColorpaletteArray[DAT_LandscapeState.trees[treeID].treeGmID]
                          .originY;
                if (!DAT_PathFindingState.findNoTreeInRange(
                        2, DAT_LandscapeState.trees[treeID].xPosition, DAT_LandscapeState.trees[treeID].yPosition)) {
                    DAT_LandscapeState.removeTree(treeID);
                }
            }
        }
    }

}
}
