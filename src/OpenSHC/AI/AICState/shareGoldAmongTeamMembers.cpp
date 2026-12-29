// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../AICState.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

#ifdef UNICODE
#include "OpenSHC/Global.func.hpp"
#endif

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D0820
    // FUNCTION: STRONGHOLDCRUSADER 0x004D05D0
    void AICState::shareGoldAmongTeamMembers(int playerID, int gold)
    {
        int candidateCount = 0;
        int candidates[9];
        for (int i = 1; i < 9; i++) {
            if ((DAT_GameSynchronyState.currentAIArray[i] != 0
                    || DAT_GameSynchronyState.currentPlayerFullIDArray[i] != -1)
                && i != playerID
                && DAT_GameState.mapAndTime.playerTeams[i] == DAT_GameState.mapAndTime.playerTeams[playerID]
                && DAT_GameState.playerDataArray[i].lordKilledByPlayerID == 0) {
                candidates[candidateCount] = i;
                candidateCount++;
            }
        }

        if (candidateCount == 0) {
            return;
        }

        int const goldPerPlayer = gold / candidateCount;
        if (goldPerPlayer == 0) {
            return;
        }

        for (int j = 0; j < candidateCount; j++) {
            int const targetPlayer = candidates[j];
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[targetPlayer] != -1) {
                // "Goods received from ally"
                _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ALLIES2, 1));
                DAT_GameSynchronyState.addChatMessageToDisplayList(targetPlayer, 0);

                // "Gold"
#ifdef UNICODE
                Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage, TEXT(S__D__S___005A7674),
                    goldPerPlayer,
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(
                        DE::SHCDE::TEXT_GOODS, Game::Resources::RT_GOLD));
#else
                OS::_sprintf(DAT_GameSynchronyState.receivedChatMessage, s__d__s___005a7674, goldPerPlayer,
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(
                        DE::SHCDE::TEXT_GOODS, Game::Resources::RT_GOLD));
#endif
                DAT_GameSynchronyState.addChatMessageToDisplayList(targetPlayer, playerID);
            }

            DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD] -= goldPerPlayer;
            DAT_GameState.playerDataArray[targetPlayer].currentResources[Game::Resources::RT_GOLD] += goldPerPlayer;
        }
    }

}
}
