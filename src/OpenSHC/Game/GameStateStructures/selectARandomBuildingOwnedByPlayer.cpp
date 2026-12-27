#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"

#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045B0E0
    // FUNCTION: STRONGHOLDCRUSADER 0x0045AEB0
    int GameStateStructures::selectARandomBuildingOwnedByPlayer(int playerID)
    {
        int const buildingCount = this->first500BuildingsCurrentIndexCounter[playerID];
        if (buildingCount <= 0) {
            return 0;
        }
        int const buildingIndex = SEC_RNG.currentNumber2 % buildingCount;
        SEC_RNG.nextRandomNumber2();
        return this->first500BuildingsPerPlayer[playerID][buildingIndex];
    }

}
}
