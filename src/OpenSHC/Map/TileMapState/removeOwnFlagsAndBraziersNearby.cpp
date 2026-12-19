#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x005011A0
    void TileMapState::removeOwnFlagsAndBraziersNearby(int playerID, uint x, uint y)
    {
        DAT_PathFindingState.findOrRemoveOwnFlagsAndBraziersNearby(playerID, x, y, 4, 1);
    }

}
}
