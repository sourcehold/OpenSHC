#include "../AICState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CC250
    // FUNCTION: STRONGHOLDCRUSADER 0x004CC000
    BOOLEnum AICState::buyGoods(int playerID, ResourceType resourceType, int amount)
    {
        int const cost = DAT_GameState.getBuyPrice(playerID, resourceType, amount);
        if (DAT_BuildingsState.processResourceGain(playerID, resourceType, amount)) {
            DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD] -= cost;
            DAT_GameState.playerDataArray[playerID].marketGold -= cost;
            DAT_GameState.displayPlayerTradeVisualEffect(playerID, 0, amount, resourceType);
            return TRUE;
        }
        return FALSE;
    }

}
}
