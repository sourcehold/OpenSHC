#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004593A0
    // FUNCTION: STRONGHOLDCRUSADER 0x00459170
    int GameStateStructures::getNumberToDisplayPlayerTaxIncome(int playerIndex, int taxStep, int currentPopulation)
    {
        int taxIncome = 0;
        if (taxStep > 3) {
            taxIncome = this->calculateTaxIncomeForPlayer(playerIndex, taxStep, currentPopulation) * 4;
        }
        return taxIncome / TGR_ACCUMULATOR_DIVISOR;
    }

}
}
