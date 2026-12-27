#include "../AICState.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CDEF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CDCA0
    int AICState::selectRandomBuildingIDFromListOfBuildingTypes(int playerID, undefined4 raidTribeIndex)
    {
        int const count = DAT_GameState.playerDataArray[playerID].top100TargetableBuildingsTracker;
        if (count <= 0) {
            return 0;
        }

        int const index = SEC_RNG.currentNumber2 % count;
        SEC_RNG.nextRandomNumber2();
        return DAT_GameState.playerDataArray[playerID].top100TargetableBuildings[index];
    }

}
}
