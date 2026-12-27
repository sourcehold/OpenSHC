#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004593E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004591B0
    int GameStateStructures::getNumberToDisplayBribeIncome(int playerIndex, int taxStep, int currentPopulation)
    {
        int bribeIncome = 0;
        if (taxStep < 3) {
            bribeIncome = this->calculateTaxBribeExpenseForPlayer(playerIndex, taxStep, currentPopulation) * 4;
        }
        return bribeIncome / TGR_ACCUMULATOR_DIVISOR;
    }

}
}
