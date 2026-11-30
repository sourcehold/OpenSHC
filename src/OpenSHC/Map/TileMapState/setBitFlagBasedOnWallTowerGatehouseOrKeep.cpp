#include "../TileMapState.func.hpp"

#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Map/TileMapState/NeighbourFlagsGlobalAsm.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

#pragma optimize("", off)

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    // FUNCTION: STRONGHOLDCRUSADER 0x004FF870
    uint TileMapState::setBitFlagBasedOnWallTowerGatehouseOrKeep(int x, int y)
    {
        this->DAT_SomeY = y;
        this->DAT_SomeTile = MACRO_CALL_MEMBER(
            OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile, &DAT_ViewportRenderState::instance)(x, y);

        MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_8(1, L_WALL_OR_GATEHOUSE OR L_KEEP_NON_MANOR_HOUSE)

        return this->bitFlag;
    }

}
}

#pragma optimize("", on)
