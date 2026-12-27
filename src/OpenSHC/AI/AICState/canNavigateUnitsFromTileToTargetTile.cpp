#include "../AICState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CD4A0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CD250
    BOOLEnum AICState::canNavigateUnitsFromTileToTargetTile(int tribeID, int tile)
    {
        int owner = DAT_TribesState.tribes[tribeID].owner;
        int fromArea = DAT_TileMapState.PathConnectionLayer
                           [DAT_UnitsState.units[DAT_TribesState.tribes[tribeID].selectionTargetUnitID].tile];
        return DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                   owner, fromArea, DAT_TileMapState.PathConnectionLayer[tile], 0)
            != 0;
    }
}
}
