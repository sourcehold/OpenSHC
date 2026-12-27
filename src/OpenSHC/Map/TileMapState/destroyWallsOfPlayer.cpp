#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_CRENEL;
    using OpenSHC::Map::LogicHelpers::L_CRENEL_MERLON;
    using OpenSHC::Map::LogicHelpers::L_LOW_WALL;
    using OpenSHC::Map::LogicHelpers::L_STAIRS;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
    using OpenSHC::Map::LogicHelpers::WO_OWNER_MASK;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F9760
    // FUNCTION: STRONGHOLDCRUSADER 0x004F93E0
    void TileMapState::destroyWallsOfPlayer(int playerID)
    {
        for (int tile = 0; tile < countof(this->LogicLayer); tile++) {
            if ((this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) == 0) {
                continue;
            }
            if ((this->WallOwnerLayer[tile] & WO_OWNER_MASK) + 1 != playerID) {
                continue;
            }

            DAT_EntityState.destroyEntitiesOnTile(tile);
            this->LogicLayer[tile] &= ~(L_WALL_OR_GATEHOUSE | L_CRENEL | L_STAIRS | L_LOW_WALL | L_CRENEL_MERLON);
            this->HeightLayer[tile] = this->DefaultHeightLayer[tile];
            this->DamageLayer[tile] = 0;
            int y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
            DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
            DAT_TileMapState.mapLayoutChanged = 1;
            int x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
            DAT_PathFindingState.updatePathLinkagesInAllEightDirections(y, tile);
            DAT_PathFindingState.updateWalkAndPathLayer(7, x, y);
        }
    }

}
}
