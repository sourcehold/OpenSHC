#include "../AICState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CC1F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CBFA0
    void AICState::sellGoods(int playerID, ResourceType resourceType, int amount)
    {
        int const reward = DAT_GameState.getSellPrice(playerID, resourceType, amount);
        DAT_GameSynchronyState.finalResults.finalGold[playerID] += reward;
        DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD] += reward;
        DAT_GameState.playerDataArray[playerID].marketGold += reward;
        DAT_BuildingsState.processResourceLoss(playerID, resourceType, amount, 0);
        DAT_GameState.displayPlayerTradeVisualEffect(playerID, 1, -amount, resourceType);
    }
}
}
