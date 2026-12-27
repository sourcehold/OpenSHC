#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004015D0
        // FUNCTION: STRONGHOLDCRUSADER 0x004015D0
        void EntityState::processFireDamageToUnitsAtTile(int tile, int playerID, int fireLowIntensity)
        {
            for (int unitID = DAT_TileMapState.UnitLayer[tile]; unitID != 0;
                unitID = DAT_UnitsState.units[unitID].nextUnitOnTheSameTile) {
                DAT_UnitsState.processFireDamageToUnit(unitID, playerID, fireLowIntensity);
            }
        }

    }
}
}
