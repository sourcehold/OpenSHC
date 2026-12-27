#include "../AICState.func.hpp"

#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CB2B0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CB060
    void AICState::setFoodBuyPlan(int playerID)
    {
        int const aiType = DAT_GameState.playerDataArray[playerID].aiType;

        // Early return if not an AI player (human player has aiType == 0)
        if (aiType == AI::AITA_NULL) {
            return;
        }

        // Get AI configuration index (convert 1-based to 0-based index)
        int const aiConfigIndex = aiType - 1;

        // Check each food type and queue purchase if current stock is below minimum

        // Apples: special handling with >= 0 check (allows -1 to disable)
        int const minimumApples = this->aics[aiConfigIndex].minimumApples;
        int* currentResources = DAT_GameState.playerDataArray[playerID].currentResources;
        if (minimumApples >= 0 && currentResources[Game::Resources::RT_APPLE] < minimumApples) {
            DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[Game::Resources::RT_APPLE]
                = this->aics[aiConfigIndex].tradeAmountFood;
        }

        // Cheese: standard check with > 0
        int const minimumCheese = this->aics[aiConfigIndex].minimumCheese;
        if (minimumCheese > 0 && currentResources[Game::Resources::RT_CHEESE] < minimumCheese) {
            DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[Game::Resources::RT_CHEESE]
                = this->aics[aiConfigIndex].tradeAmountFood;
        }

        // Bread: standard check with > 0
        int const minimumBread = this->aics[aiConfigIndex].minimumBread;
        if (minimumBread > 0 && currentResources[Game::Resources::RT_BREAD] < minimumBread) {
            DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[Game::Resources::RT_BREAD]
                = this->aics[aiConfigIndex].tradeAmountFood;
        }

        // Wheat: standard check with > 0
        int const minimumWheat = this->aics[aiConfigIndex].minimumWheat;
        if (minimumWheat > 0 && currentResources[Game::Resources::RT_WHEAT] < minimumWheat) {
            DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[Game::Resources::RT_WHEAT]
                = this->aics[aiConfigIndex].tradeAmountFood;
        }

        // Hops: standard check with > 0
        int const minimumHop = this->aics[aiConfigIndex].minimumHop;
        if (minimumHop > 0 && currentResources[Game::Resources::RT_HOPS] < minimumHop) {
            DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[Game::Resources::RT_HOPS]
                = this->aics[aiConfigIndex].tradeAmountFood;
        }
    }
}
}
