#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004592B0
    // FUNCTION: STRONGHOLDCRUSADER 0x00459080
    int GameStateStructures::calculateTaxIncomeForPlayer(int playerIndex, int taxStep, int currentPeasants)
    {
        int taxIncome = ((taxStep - 1) * currentPeasants) / TGR_PEASANTS_DIVISOR;
        if (DAT_GameSynchronyState.currentGameMode != GM_SOLITARY) {
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerIndex] == -1
                && DAT_GameSynchronyState.currentAIArray[playerIndex] != 0) {
                if (DAT_GameSynchronyState.skirmishCurrentAdvantageBalance == 4) {
                    taxIncome = (taxIncome * TIAP_AI_SMALL_ADVANTAGE) / 100;
                } else if (DAT_GameSynchronyState.skirmishCurrentAdvantageBalance == 5) {
                    taxIncome = (taxIncome * TIAP_AI_LARGE_ADVANTAGE) / 100;
                }
            } else if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerIndex] != -1) {
                if (DAT_GameSynchronyState.skirmishCurrentAdvantageBalance == 1) {
                    taxIncome = (taxIncome * TIAP_HUMAN_LARGE_ADVANTAGE) / 100;
                } else if (DAT_GameSynchronyState.skirmishCurrentAdvantageBalance == 2) {
                    taxIncome = (taxIncome * TIAP_HUMAN_SMALL_ADVANTAGE) / 100;
                }
            }
        }
        return taxIncome;
    }

}
}
