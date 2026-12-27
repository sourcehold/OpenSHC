#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_MOAT;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00511770
    // FUNCTION: STRONGHOLDCRUSADER 0x005113F0
    BOOLEnum TileMapState::removeMoat(uint moatID, int unused)
    {
        this->moats[moatID].fillProgress -= 1;
        if (this->moats[moatID].fillProgress <= 0) {
            this->HeightLayer[this->moats[moatID].tile] = 8;
            this->LogicLayer[this->moats[moatID].tile] &= ~L_MOAT;
            DAT_PathFindingState.updateWalkAndPathLayer(2, this->moats[moatID].x, this->moats[moatID].y);
            DAT_PathFindingState.updatePathLinkagesInAllEightDirections(
                this->moats[moatID].y, this->moats[moatID].tile);
            DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
            int tile = this->moats[moatID].tile;
            this->clearMoatData(moatID);
            if (this->BuildingLayer[tile] != 0) {
                this->updateBuildingGraphicsLayer(this->BuildingLayer[tile]);
            }
            DAT_MinimapViewState.triggerMinimapRedraw(1);
            return TRUE;
        }
        return FALSE;
    }

}
}
