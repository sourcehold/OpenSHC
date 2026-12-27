#include "../LandscapeState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F33A0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F3010
    BOOLEnum LandscapeState::damageTreeAndTriggerDeathIfDepleted(int treeID, undefined4 healthDelta, int treeUID)
    {
        if (this->trees[treeID].uid == treeUID && this->trees[treeID].fellState == 0) {
            this->trees[treeID].health += healthDelta;
            if (this->trees[treeID].health <= 0) {
                this->trees[treeID].health = 0;
                this->trees[treeID].fellState = 1;
                this->trees[treeID].animationFrameIndex = 0;
                DAT_TileMapState.applyTreeBrushToLogicalLayer(treeID, 1);
                return TRUE;
            }
        }
        return FALSE;
    }

}
}
