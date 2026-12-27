#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00459050
    // FUNCTION: STRONGHOLDCRUSADER 0x00458E20
    int GameStateStructures::computeAleCoverage(int playerID)
    {
        if (this->playerDataArray[playerID].workingInnsCount <= 0) {
            return 0;
        }
        if (this->playerDataArray[playerID].currentPopulation <= 0) {
            return 0;
        }
        int const aleCoverage = (this->playerDataArray[playerID].workingInnsCount * ALEC_PERCENTAGE_POINTS_PER_INN)
            / this->playerDataArray[playerID].currentPopulation;
        if (aleCoverage < 0) {
            return 0;
        }
        if (aleCoverage > 100) {
            return 100;
        }
        return aleCoverage;
    }

}
}
