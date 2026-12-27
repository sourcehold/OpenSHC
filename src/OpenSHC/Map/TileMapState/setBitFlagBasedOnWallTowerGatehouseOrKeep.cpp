#include "../TileMapState.func.hpp"

#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Map/TileMapState/NeighbourFlagsGlobalAsm.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FFBF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004FF870
    uint TileMapState::setBitFlagBasedOnWallTowerGatehouseOrKeep(int x, int y)
    {
        this->scanTileY = y;
        this->scanTile = DAT_ViewportRenderState.translateXYToTile(x, y);

        MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_8(1, L_WALL_OR_GATEHOUSE OR L_KEEP_NON_MANOR_HOUSE)

        return this->bitFlag;
    }

}
}
