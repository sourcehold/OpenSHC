#include "../Units.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00530B80
    // FUNCTION: STRONGHOLDCRUSADER 0x00530760
    void Units::DetachLadderman(int unitID)
    {
        int const tile = DAT_UnitsState.units[unitID].tile;
        DAT_TileMapState.LogicLayer[tile] &= ~OpenSHC::Map::LogicHelpers::L_CLIMBABLE;
        DAT_UnitsState.units[unitID].wallDataID = 0;
        DAT_PathFindingState.updatePathLinkagesInAllEightDirections(DAT_UnitsState.units[unitID].y, tile);
        DAT_UnitsState.units[unitID].laddermanIsInPosition = 0;
    }

}
}
