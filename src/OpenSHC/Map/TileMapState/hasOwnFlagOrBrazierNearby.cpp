#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501500
    // FUNCTION: STRONGHOLDCRUSADER 0x00501180
    int TileMapState::hasOwnFlagOrBrazierNearby(int playerID, uint x, uint y)
    {
        return DAT_PathFindingState.findOrRemoveOwnFlagsAndBraziersNearby(playerID, x, y, FABR_SEARCH_DISTANCE, 0);
    }

}
}
