#include "../Rocks.func.hpp"

#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F3BD0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F3840
    void Rocks::VersionUpgradeRemoveOrphanedRocks()
    {
        for (int rockID = 1; rockID < 4000; ++rockID) {
            if (DAT_LandscapeState.rocks[rockID].isInUse != 0) {
                uint tile = DAT_LandscapeState.rocks[rockID].tile;
                if (DAT_TileMapState.OrganismLayer[tile] != rockID + 2000
                    || (DAT_TileMapState.LogicLayer[tile] & LogicHelpers::L_ROCKY) == 0) {
                    DAT_LandscapeState.removeRock(rockID);
                }
            }
        }
    }

}
}
