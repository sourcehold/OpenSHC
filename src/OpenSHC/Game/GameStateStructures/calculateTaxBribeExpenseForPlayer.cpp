#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00459370
    // FUNCTION: STRONGHOLDCRUSADER 0x00459140
    int GameStateStructures::calculateTaxBribeExpenseForPlayer(int playerIndex, int taxStep, int currentPopulation)
    {
        int bribeExpense = ((TGR_BRIBE_BASE_STEP - taxStep) * currentPopulation) / TGR_PEASANTS_DIVISOR;
        if (this->playerDataArray[playerIndex].currentResources[Resources::RT_GOLD] <= 0) {
            bribeExpense = 0;
        }
        return bribeExpense;
    }

}
}
