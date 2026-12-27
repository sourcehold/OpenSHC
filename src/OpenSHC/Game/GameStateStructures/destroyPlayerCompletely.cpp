#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00457D70
    // FUNCTION: STRONGHOLDCRUSADER 0x00457B40
    void GameStateStructures::destroyPlayerCompletely(int playerID)
    {
        DAT_UnitsState.killUnits(playerID);
        DAT_BuildingsState.destroyBuildings(playerID);
        DAT_TileMapState.destroyWallsOfPlayer(playerID);
        DAT_EntityState.destroyEntitiesOfPlayer(playerID);
    }

}
}
