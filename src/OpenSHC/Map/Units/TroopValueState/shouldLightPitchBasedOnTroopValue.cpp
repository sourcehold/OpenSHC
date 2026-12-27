#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051C2A0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051BF20
        BOOLEnum TroopValueState::shouldLightPitchBasedOnTroopValue(int tile, int playerID, int param_3)
        {
            DAT_PathFindingState.computeTotalUnitsWithinDistance(playerID, 1, 1, tile, PTLT_OWN_TROOPS_RADIUS);
            int const nearbyTroopValue = DAT_PathFindingState.ALGO_TotalTroopValue;
            DAT_PathFindingState.computeTotalUnitsWithinDistance(playerID, 0, 1, tile, PTLT_ENEMY_TROOPS_RADIUS);
            return DAT_PathFindingState.ALGO_TotalTroopValue > nearbyTroopValue * PTLT_ENEMY_TO_OWN_RATIO;
        }

    }
}
}
