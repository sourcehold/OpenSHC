#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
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
    using OpenSHC::Map::LogicHelpers::MD_DESTROY_PENDING;

    using OpenSHC::Map::Entities::EntityType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FA280
    // FUNCTION: STRONGHOLDCRUSADER 0x004F9F00
    void TileMapState::spawnEraserTileEffect(undefined4 unused, int tile)
    {
        uint y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
        int const x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
        this->MiscDisplayLayer[tile] &= ~MD_DESTROY_PENDING;
        if (this->UnitLayer[tile] != 0) {
            return;
        }

        this->HeightLayer[tile] = this->DefaultHeightLayer[tile];
        DAT_EntityState.destroyEntitiesOnTile(tile);
        this->LogicLayer[tile] &= ~(L_WALL_OR_GATEHOUSE | L_CRENEL | L_STAIRS | L_LOW_WALL | L_CRENEL_MERLON);
        int microX = (tile
                         - DAT_ViewportRenderState
                             .translationMatrix[DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile]]
                             .addXgetTile)
            * 8;
        int microY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile] * 8;
        DAT_EntityState.spawnProjectileEntity(0, 0, 0, microX, microY, DAT_TileMapState.DefaultHeightLayer[tile],
            microX + 1, microY + 1, DAT_TileMapState.DefaultHeightLayer[tile], Entities::ET_SMOKE_PUFF, 0);
        this->BuildingWasLayer[tile] = 0;
        this->DamageLayer[tile] = 0;
        DAT_PathFindingState.updatePathLinkagesInAllEightDirections(y, tile);
        DAT_PathFindingState.updateWalkAndPathLayer(9, x, y);
        DAT_MinimapViewState.triggerMinimapRedraw(1);
        DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
        DAT_TileMapState.mapLayoutChanged = 1;
    }

}
}
