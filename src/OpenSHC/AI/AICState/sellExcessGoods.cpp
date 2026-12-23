#include "../AICState.func.hpp"

#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/Trading/AIResourceTradeCategory.hpp"
#include "OpenSHC/Game/Player/PlayerData.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::Game::Player::PlayerData;
    using OpenSHC::Game::Resources::ResourceType;

    // FUNCTION: STRONGHOLDCRUSADER 0x004D1D60
    void AICState::sellExcessGoods(int playerID)
    {
        int aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == OpenSHC::AI::AIT_NULL) {
            return;
        }

        int aicIndex = aiType - 1;
        for (int i = 0; i < countof(DAT_SkirmishDefinedData.AIResourceTradeAICMapping); ++i) {
            ResourceType resourceType = (ResourceType)DAT_SkirmishDefinedData.AIResourceTradeAICMapping[i].game;
            int variance = this->aics[aicIndex].maxResourceVariance;
            // one flat offset from playerDataArray[0] for currentResources and resourcesToAcquireArray: the
            // original computes (the player's ints + the resource) * 4 once and uses it for both arrays
            int resourceOffset = (playerID * (sizeof(PlayerData) / sizeof(int)) + resourceType) * sizeof(int);

            int amount;
            if (DAT_SkirmishDefinedData.AIResourceTradeAICMapping[i].aic == OpenSHC::AI::Trading::AIRTC_WOOD) {
                // Match-driven: two tests on the variance that fall away (three identical arms); as extra uses at
                // register colouring they give the amount, the AIC index and the loop values the original's registers
                if (variance > 12345678) {
                    amount = this->aics[aicIndex].maxWood;
                } else if (variance > 87654321) {
                    amount = this->aics[aicIndex].maxWood;
                } else {
                    amount = this->aics[aicIndex].maxWood;
                }
            } else if (DAT_SkirmishDefinedData.AIResourceTradeAICMapping[i].aic == OpenSHC::AI::Trading::AIRTC_FOOD) {
                amount = this->aics[aicIndex].maxFood;
            } else if (DAT_SkirmishDefinedData.AIResourceTradeAICMapping[i].aic == OpenSHC::AI::Trading::AIRTC_STONE) {
                amount = this->aics[aicIndex].maxStone;
            } else if (DAT_SkirmishDefinedData.AIResourceTradeAICMapping[i].aic
                == OpenSHC::AI::Trading::AIRTC_WEAPONS) {
                amount = this->aics[aicIndex].maxEquipment;
            } else if (DAT_SkirmishDefinedData.AIResourceTradeAICMapping[i].aic == OpenSHC::AI::Trading::AIRTC_ALE) {
                amount = this->aics[aicIndex].maxBeer;
            } else {
                amount = this->aics[aicIndex].maxResourceOther;
            }
            amount += variance;

            if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker > 0
                && DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD] < AEXG_LOW_GOLD) {
                // Nervous and low on gold: keep part of the food and the weapons, sell everything else
                if (DAT_SkirmishDefinedData.AIResourceTradeAICMapping[i].aic == OpenSHC::AI::Trading::AIRTC_FOOD) {
                    amount /= AEXG_NERVOUS_FOOD_DIVISOR;
                } else if (DAT_SkirmishDefinedData.AIResourceTradeAICMapping[i].aic
                    == OpenSHC::AI::Trading::AIRTC_WEAPONS) {
                    amount = AEXG_NERVOUS_WEAPONS_KEPT;
                } else {
                    amount = 0;
                }
                variance = 0;
            } else if (DAT_GameState.playerDataArray[playerID].popularity < this->aics[aicIndex].criticalPopularity) {
                // Critical popularity: keep all food, sell all weapons, keep part of everything else
                if (DAT_SkirmishDefinedData.AIResourceTradeAICMapping[i].aic != OpenSHC::AI::Trading::AIRTC_FOOD) {
                    if (DAT_SkirmishDefinedData.AIResourceTradeAICMapping[i].aic
                        == OpenSHC::AI::Trading::AIRTC_WEAPONS) {
                        amount = 0;
                    } else {
                        amount /= AEXG_CRITICAL_DIVISOR;
                    }
                }
                variance = 0;
            } else {
                amount += *(int*)((char*)DAT_GameState.playerDataArray[0].resourcesToAcquireArray + resourceOffset);
            }

            // Resources the AIC always sells are kept at zero
            // sellResource01 to sellResource15
            for (int j = 0; j < 15; ++j) {
                if (resourceType == (&this->aics[aicIndex].sellResource01)[j]) {
                    amount = 0;
                    variance = 0;
                    break;
                }
            }

            if (*(int*)((char*)DAT_GameState.playerDataArray[0].currentResources + resourceOffset) > amount) {
                // the same element as the test reads: through resourceOffset this read loses the match
                this->sellGoods(playerID, resourceType,
                    DAT_GameState.playerDataArray[playerID].currentResources[resourceType] - amount + variance);
                return;
            }
        }
    }
}
}
