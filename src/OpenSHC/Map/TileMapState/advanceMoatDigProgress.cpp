#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"

#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L2_NONE;
    using OpenSHC::Map::LogicHelpers::L_MOAT;
    using OpenSHC::Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED;
    using OpenSHC::Map::LogicHelpers::L_PLAIN2_AND_PITCH;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00500880
    // FUNCTION: STRONGHOLDCRUSADER 0x00500500
    BOOLEnum TileMapState::advanceMoatDigProgress(int moatID)
    {
        this->moats[moatID].fillProgress += 1;
        if (this->moats[moatID].fillProgress >= MDIG_STEPS_PER_TILE) {
            int tile = this->moats[moatID].tile;
            this->moats[moatID].diggerCrowding = 0;
            this->moats[moatID].fillProgress = MDIG_STEPS_PER_TILE;
            this->moats[moatID].stage = 2;
            this->HeightLayer[tile] = 0;
            this->LogicLayer[this->moats[moatID].tile] &= ~L_MOAT_DUG_OR_PLANNED;
            this->LogicLayer[this->moats[moatID].tile] &= ~L_PLAIN2_AND_PITCH;
            this->LogicLayer[this->moats[moatID].tile] |= L_MOAT;
            this->Logic2Layer[this->moats[moatID].tile] = L2_NONE;
            DAT_PathFindingState.updateWalkAndPathLayer(2, this->moats[moatID].x, this->moats[moatID].y);
            DAT_PathFindingState.updatePathLinkagesInAllEightDirections(
                this->moats[moatID].y, this->moats[moatID].tile);
            DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
            DAT_MinimapViewState.triggerMinimapRedraw(1);
            return TRUE;
        }
        return FALSE;
    }

}
}
