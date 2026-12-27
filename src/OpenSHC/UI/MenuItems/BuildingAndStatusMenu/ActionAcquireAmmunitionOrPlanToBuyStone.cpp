#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00466130
        // FUNCTION: STRONGHOLDCRUSADER 0x00465F20
        void BuildingAndStatusMenu::ActionAcquireAmmunitionOrPlanToBuyStone(int playerID, int unitID)
        {
            if (DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_STONE] >= 10) {
                DAT_BuildingsState.processResourceLoss(playerID, Game::Resources::RT_STONE, 10, 0);
                DAT_UnitsState.units[unitID].stoneAmmunition += 20;
            } else if (DAT_GameSynchronyState.currentGameMode != 0
                && DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1
                && DAT_GameSynchronyState.currentAIArray[playerID] != 0) {
                DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[Game::Resources::RT_STONE] = 10;
            }
        }

    }
}
}
