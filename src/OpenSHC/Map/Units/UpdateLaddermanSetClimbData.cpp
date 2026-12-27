#include "../Units.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00530B40
    // FUNCTION: STRONGHOLDCRUSADER 0x00530720
    void Units::UpdateLaddermanSetClimbData(int unitID)
    {
        DAT_TileMapState.LogicLayer[DAT_UnitsState.units[unitID].tile] |= LogicHelpers::L_CLIMBABLE;
        DAT_PathFindingState.createClimbData(1, 0, unitID, 0, 0);
        DAT_UnitsState.units[unitID].laddermanIsInPosition = 1;
    }

}
}
