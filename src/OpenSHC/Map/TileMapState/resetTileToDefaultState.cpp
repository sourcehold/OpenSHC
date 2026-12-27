#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_CRENEL;
    using OpenSHC::Map::LogicHelpers::L_CRENEL_MERLON;
    using OpenSHC::Map::LogicHelpers::L_LOW_WALL;
    using OpenSHC::Map::LogicHelpers::L_STAIRS;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F8550
    // FUNCTION: STRONGHOLDCRUSADER 0x004F81D0
    void TileMapState::resetTileToDefaultState(int tile, uint x, uint y)
    {
        this->LogicLayer[tile] &= ~(L_WALL_OR_GATEHOUSE | L_CRENEL | L_STAIRS | L_LOW_WALL | L_CRENEL_MERLON);
        this->HeightLayer[tile] = this->DefaultHeightLayer[tile];
        DAT_EntityState.destroyEntitiesOnTile(tile);
        DAT_PathFindingState.updateWalkAndPathLayer(5, x, y);
    }

}
}
