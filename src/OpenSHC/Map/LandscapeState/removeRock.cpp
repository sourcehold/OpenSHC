#include "../LandscapeState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F25B0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2220
    void LandscapeState::removeRock(int rockID)
    {
        DAT_TileMapState.clearRockFootprintFlags(rockID);
        DAT_PathFindingState.updatePathLinkagesInAllEightDirections(this->rocks[rockID].y, this->rocks[rockID].tile);
        DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->rocks[rockID]), 0, &this->rocks[rockID]);
    }

}
}
