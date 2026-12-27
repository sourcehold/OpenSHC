#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00466070
        // FUNCTION: STRONGHOLDCRUSADER 0x00465E60
        void BuildingAndStatusMenu::ActionBuyOrSell(int playerID, int buyOrSell, ResourceType resourceType)
        {
            if (buyOrSell == 0) {
                int const price = DAT_GameState.getBatchBuyPrice(playerID, resourceType);
                if (price <= DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD]
                    && DAT_BuildingsState.processResourceGain(playerID, resourceType, 5)) {
                    DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD] -= price;
                    DAT_GameState.playerDataArray[playerID].marketGold -= price;
                }
            } else if (buyOrSell == 1) {
                if (DAT_GameState.playerDataArray[playerID].currentResources[resourceType] >= 0) {
                    int const amount = DAT_GameState.getSellResourceAmount(playerID, resourceType);
                    int const price = DAT_GameState.getSalesPrice(playerID, resourceType);
                    DAT_GameSynchronyState.finalResults.finalGold[playerID] += price;
                    DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD] += price;
                    DAT_GameState.playerDataArray[playerID].marketGold += price;
                    DAT_BuildingsState.processResourceLoss(playerID, resourceType, amount, 0);
                }
            }
        }

    }
}
}
