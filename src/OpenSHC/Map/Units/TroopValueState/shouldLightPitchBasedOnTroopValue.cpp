#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x0051BF20
        BOOLEnum TroopValueState::shouldLightPitchBasedOnTroopValue(int tile, int playerID, int param_3)
        {
            DAT_PathFindingState.computeTotalUnitsWithinDistance(playerID, 1, 1, tile, 10);
            int const nearbyTroopValue = DAT_PathFindingState.ALGO_TotalTroopValue;
            DAT_PathFindingState.computeTotalUnitsWithinDistance(playerID, 0, 1, tile, 6);
            return DAT_PathFindingState.ALGO_TotalTroopValue > nearbyTroopValue * 2;
        }

    }
}
}
