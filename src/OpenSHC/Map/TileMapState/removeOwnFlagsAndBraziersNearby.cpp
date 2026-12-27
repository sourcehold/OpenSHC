#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501520
    // FUNCTION: STRONGHOLDCRUSADER 0x005011A0
    void TileMapState::removeOwnFlagsAndBraziersNearby(int playerID, uint x, uint y)
    {
        DAT_PathFindingState.findOrRemoveOwnFlagsAndBraziersNearby(playerID, x, y, FABR_SEARCH_DISTANCE, 1);
    }

}
}
