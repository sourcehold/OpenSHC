#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00428080
        // FUNCTION: STRONGHOLDCRUSADER 0x00428050
        void LobbyMenu::ResetAiVariationArrayValue(int playerID)
        {
            if (playerID < 1 || playerID > 8) {
                return;
            }
            DAT_GameSynchronyState.aiVariationArray[playerID] = -1;
            BOOLEnum variationUsed[9] = { FALSE };
            for (int other = 1; other < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++other) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[other] == -1
                    && DAT_GameSynchronyState.currentAIArray[other] == DAT_GameSynchronyState.currentAIArray[playerID]
                    && DAT_GameSynchronyState.aiVariationArray[other] != -1) {
                    variationUsed[DAT_GameSynchronyState.aiVariationArray[other]] = TRUE;
                }
            }
            for (int variation = 0; variation < countof(variationUsed); ++variation) {
                if (!variationUsed[variation]) {
                    DAT_GameSynchronyState.aiVariationArray[playerID] = variation;
                    return;
                }
            }
        }

    }
}
}
