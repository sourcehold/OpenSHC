#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00457CA0
    // FUNCTION: STRONGHOLDCRUSADER 0x00457A70
    void GameStateStructures::changePlayerOwnership(int fromPlayer, int toPlayer)
    {
        DAT_UnitsState.transferNonCourtUnitsToPlayer(fromPlayer, toPlayer);
        DAT_BuildingsState.copyPlayerDataArrayValues(fromPlayer, toPlayer);
        DAT_TribesState.reassignActiveTribesOwner(fromPlayer, toPlayer);
        DAT_TileMapState.reassignWallOwnershipForPlayer(fromPlayer, toPlayer);
        DAT_TileMapState.setMoatOwnerForAllMatching(fromPlayer, toPlayer);
        DAT_EntityState.reassignEntitiesOwner(fromPlayer, toPlayer);
    }

}
}
