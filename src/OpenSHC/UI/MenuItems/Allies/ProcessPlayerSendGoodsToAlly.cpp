#include "../Allies.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

#ifdef UNICODE
#include "OpenSHC/Global.func.hpp"
#endif

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using namespace OpenSHC::Game::Resources;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ADF40
        // FUNCTION: STRONGHOLDCRUSADER 0x004ADDD0
        void Allies::ProcessPlayerSendGoodsToAlly(
            int receiverPlayerID, ResourceType requestedResource, int amount, int senderPlayerID)
        {
            ResourceType resourceType = requestedResource;
            if (resourceType == RT_GOLD) {
                if (DAT_GameState.playerDataArray[senderPlayerID].currentResources[RT_GOLD] < amount) {
                    amount = DAT_GameState.playerDataArray[senderPlayerID].currentResources[RT_GOLD];
                }
                DAT_GameSynchronyState.finalResults.finalGoodsRecieved[receiverPlayerID] += amount;
                DAT_GameState.playerDataArray[receiverPlayerID].currentResources[RT_GOLD] += amount;
                DAT_GameState.playerDataArray[senderPlayerID].currentResources[RT_GOLD] -= amount;
                DAT_GameSynchronyState.finalResults.finalGoodsSent[senderPlayerID] += amount;
            } else {
                if (resourceType == RT_PARTIALPITCH) {
                    resourceType = RT_PITCH;
                }
                DAT_BuildingsState.processResourceGain(receiverPlayerID, resourceType, amount);
                DAT_BuildingsState.processResourceLoss(senderPlayerID, resourceType, amount, 0);
                DAT_GameSynchronyState.finalResults.finalGoodsRecieved[receiverPlayerID]
                    += DAT_GameState.getSellPrice(receiverPlayerID, resourceType, amount);
                DAT_GameSynchronyState.finalResults.finalGoodsSent[senderPlayerID]
                    += DAT_GameState.getSellPrice(receiverPlayerID, resourceType, amount);
            }
            if (receiverPlayerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                switch (requestedResource) {
                case RT_IRON:
                case RT_GOLD:
                    DAT_SFXState.scheduleSFX(Audio::SFX::SEID_IRON_DEPOSIT);
                    break;
                case RT_BOW:
                case RT_CROSSBOW:
                case RT_SPEAR:
                case RT_PIKE:
                case RT_MACE:
                case RT_SWORD:
                case RT_LEATHERARMOR:
                case RT_IRONARMOR:
                    DAT_SFXState.scheduleSFX(Audio::SFX::SEID_SWORD_DEPOSIT);
                    break;
                default:
                    DAT_SFXState.scheduleSFX(Audio::SFX::SEID_FLOUR_DEPOSIT);
                    break;
                }
            }
            if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
                && DAT_GameSynchronyState.currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (receiverPlayerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                    _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ALLIES2, 1));
                    DAT_GameSynchronyState.addChatMessageToDisplayList(senderPlayerID, 0);
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__D__S___005A7674),
                        amount,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_GOODS, requestedResource));
#else
                    OS::_sprintf(DAT_GameSynchronyState.receivedChatMessage, s__d__s___005a7674, amount,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_GOODS, requestedResource));
#endif
                    DAT_GameSynchronyState.addChatMessageToDisplayList(senderPlayerID, receiverPlayerID);
                }
                if (senderPlayerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                    _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ALLIES2, 2));
                    DAT_GameSynchronyState.addChatMessageToDisplayList(senderPlayerID, 0);
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__D__S_005A766C),
                        amount,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_GOODS, requestedResource));
#else
                    OS::_sprintf(DAT_GameSynchronyState.receivedChatMessage, s__d__s_005a766c, amount,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_GOODS, requestedResource));
#endif
                    DAT_GameSynchronyState.addChatMessageToDisplayList(senderPlayerID, 0);
                }
            }
            if (requestedResource
                == DAT_GameState.playerDataArray[senderPlayerID].goodsRequestTypeByPlayer[receiverPlayerID]) {
                DAT_GameState.playerDataArray[senderPlayerID].goodsRequestTypeByPlayer[receiverPlayerID] = 0;
                DAT_GameState.playerDataArray[senderPlayerID].goodsRequestAmountByPlayer[receiverPlayerID] = 0;
            }
            DAT_AICState.playThanksBikFromPlayerToPlayer(receiverPlayerID, senderPlayerID);
        }

    }
}
}
