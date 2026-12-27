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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00457D00
    // FUNCTION: STRONGHOLDCRUSADER 0x00457AD0
    void GameStateStructures::swapOwnership(int playerID_1, int playerID_2)
    {
        DAT_UnitsState.makeCourtMemberUnitsDisappearAndSwapAllOtherUnitsOwnership(playerID_1, playerID_2);
        DAT_BuildingsState.swapOwnersOfCastle(playerID_1, playerID_2);
        DAT_TribesState.swapTribeOwnership(playerID_1, playerID_2);
        DAT_TileMapState.swapWallOwnership(playerID_1, playerID_2);
        DAT_TileMapState.swapMoatOwnership(playerID_1, playerID_2);
        DAT_TileMapState.swapPitchOwnership(playerID_1, playerID_2);
        DAT_EntityState.swapEntityOwnership(playerID_1, playerID_2);
    }

}
}
