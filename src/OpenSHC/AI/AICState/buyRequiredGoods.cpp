#include "../AICState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D3D60
    // FUNCTION: STRONGHOLDCRUSADER 0x004D39B0
    void AICState::buyRequiredGoods(int playerID)
    {
        int aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == OpenSHC::AI::AIT_NULL)
            return;
        int aicIndex = aiType - 1;

        for (int i = 0; i < countof(DAT_SkirmishDefinedData.ResourceAcquisitionPreferenceOrder); i++) {
            ResourceType resourceType = (ResourceType)DAT_SkirmishDefinedData.ResourceAcquisitionPreferenceOrder[i];
            if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker > 0 && i < 12)
                continue;

            if (DAT_GameState.playerDataArray[playerID].aiBuildingDestroyChoiceTracker != 0
                && DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_WOOD] < ASSH_WOOD)
                resourceType = Game::Resources::RT_WOOD;

            int amount = DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[resourceType];
            if (amount == 0)
                continue;
            if ((i > 3 || DAT_GameState.playerDataArray[playerID].popularity >= this->aics[aicIndex].criticalPopularity)
                && DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker <= 0
                && !DAT_GameState.playerDataArray[playerID].canStartSpending)
                continue;

            if (DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD]
                < DAT_GameState.getBuyPrice(playerID, resourceType, amount)) {
                this->requestGoods(playerID, resourceType, amount * AGRQ_AMOUNT_MULTIPLIER);
                continue;
            }

            if (this->buyGoods(playerID, resourceType, amount)) {
                DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[resourceType] = 0;
                return;
            }
        }
    }

}
}
