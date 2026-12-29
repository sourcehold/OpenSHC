#include "../Allies.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::Game::Resources::ResourceType;
        using OpenSHC::Game::Resources::ResourceTypeMin1;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AD930
        // FUNCTION: STRONGHOLDCRUSADER 0x004AD7C0
        void Allies::ProcessPlayerRequestsGoodsFromAlly(
            int askedPlayerID, ResourceTypeMin1 requestedResource, int amount, int askee)
        {
            if (requestedResource + 1 == Game::Resources::RT_GOLD) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[askedPlayerID] == -1) {
                    return;
                }
                DAT_GameState.playerDataArray[askedPlayerID].goodsRequestTypeByPlayer[askee]
                    = (short)(requestedResource + 1);
                DAT_GameState.playerDataArray[askedPlayerID].goodsRequestAmountByPlayer[askee] = (short)amount;
                if (askedPlayerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                    _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 72));
                    DAT_GameSynchronyState.addChatMessageToDisplayList(askee, 0);
                }
                return;
            }
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[askedPlayerID] != -1) {
                DAT_GameState.playerDataArray[askedPlayerID].goodsRequestTypeByPlayer[askee]
                    = (short)(requestedResource + 1);
                DAT_GameState.playerDataArray[askedPlayerID].goodsRequestAmountByPlayer[askee] = (short)amount;
                if (askedPlayerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                    _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 72));
                    DAT_GameSynchronyState.addChatMessageToDisplayList(askee, 0);
                }
                return;
            }
            DAT_AICState.playGoodsSentBikFromPlayerToPlayer(askedPlayerID, askee);
            DAT_BuildingsState.processResourceGain(askee, (ResourceType)(requestedResource + 1), amount);
            DAT_BuildingsState.processResourceLoss(askedPlayerID, (ResourceType)(requestedResource + 1), amount, 0);
            DAT_GameSynchronyState.finalResults.finalGoodsRecieved[askee]
                += DAT_GameState.getSellPrice(askedPlayerID, requestedResource + 1, amount);
            DAT_GameSynchronyState.finalResults.finalGoodsSent[askedPlayerID]
                += DAT_GameState.getSellPrice(askedPlayerID, requestedResource + 1, amount);
        }

    }
}
}
