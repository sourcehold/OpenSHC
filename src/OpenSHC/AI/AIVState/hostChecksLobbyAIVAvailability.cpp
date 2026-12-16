#include "../AIVState.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/Helpers.func.hpp"
#include "OpenSHC/UI/MenuItems/AiLordSelect.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004ECBC0
    void AIVState::hostChecksLobbyAIVAvailability()
    {
        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
            && DAT_GameSynchronyState.currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER) {
            if (!DAT_GameSynchronyState.isHost) {
                return;
            }
            int const localPlayer = DAT_GameSynchronyState.currentPlayerSlotID;
            DAT_GameCore.numOfAIsWithCastleUnk = 0;
            for (int aiIndex = 0; aiIndex < countof(DAT_GameCore.arrayOfLordIdsWithAIVsUnk); ++aiIndex) {
                // the original walks this entry with its own pointer next to the received array
                int const* const availability = &this->aivFileAvailabilityPerAIArray[aiIndex];
                BOOLEnum available = TRUE;
                for (int player = 1; player < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++player) {
                    if (DAT_GameSynchronyState.currentPlayerFullIDArray[player] == -1) {
                        continue;
                    }
                    if (DAT_GameSynchronyState.DAT_ReceivedAIVFileAvailabilityPerAIArray[player][0] == -1) {
                        // nothing received yet
                        if (player != localPlayer) {
                            continue;
                        }
                        if (*availability == 0) {
                            available = FALSE;
                            break;
                        }
                    } else if (player == localPlayer) {
                        if (*availability == 0) {
                            available = FALSE;
                            break;
                        }
                    } else if (DAT_GameSynchronyState.DAT_ReceivedAIVFileAvailabilityPerAIArray[player][aiIndex] == 0) {
                        available = FALSE;
                        break;
                    }
                }
                if (available) {
                    DAT_GameCore.arrayOfLordIdsWithAIVsUnk[DAT_GameCore.numOfAIsWithCastleUnk] = aiIndex + 1;
                    ++DAT_GameCore.numOfAIsWithCastleUnk;
                }
            }

            BOOLEnum removedPlayer = FALSE;
            for (int player = 1; player < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++player) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[player] != -1
                    || DAT_GameSynchronyState.currentAIArray[player] == 0) {
                    continue;
                }
                // read through an alias: the original loads the AI ID again after the test above
                int const& ai = DAT_GameSynchronyState.currentAIArray[player];
                int const aiID = ai;
                BOOLEnum hasAIV = FALSE;
                for (int i = 0; i < DAT_GameCore.numOfAIsWithCastleUnk; ++i) {
                    if (aiID == DAT_GameCore.arrayOfLordIdsWithAIVsUnk[i]) {
                        hasAIV = TRUE;
                        break;
                    }
                }
                if (hasAIV) {
                    continue;
                }
                DAT_GameSynchronyState.currentAIArray[player] = 0;
                OpenSHC::UI::MenuItems::LobbyMenu::RemovePositionOfPlayer(player);
                removedPlayer = TRUE;
                DAT_GameSynchronyState.DAT_GameCommandParam0 = player;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_HOST_REMOVE_PLAYER_BY_SLOT);
            }
            if (removedPlayer) {
                DAT_GameSynchronyState.reorderTeamsAndPositions();
                DAT_GameSynchronyState.reparseMaps = TRUE;
            }

            // switch between the small and the extended AI selection
            if (DAT_MenuModalComposition1.activeModalDialogID == UI::Enums::MMT_BASIC_AI_LORD_SELECT) {
                if (DAT_GameCore.numOfAIsWithCastleUnk > 8) {
                    OpenSHC::UI::MenuItems::AiLordSelect::ClearLobbyHoveredAI();
                    DAT_MenuModalComposition1.setExtraActiveModalDialog(UI::Enums::MMT_EXTENDED_AI_LORD_SELECT,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 4,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 205);
                }
            } else if (DAT_MenuModalComposition1.activeModalDialogID == UI::Enums::MMT_EXTENDED_AI_LORD_SELECT
                && DAT_GameCore.numOfAIsWithCastleUnk <= 8) {
                OpenSHC::UI::MenuItems::AiLordSelect::ClearLobbyHoveredAI();
                DAT_MenuModalComposition1.setExtraActiveModalDialog(UI::Enums::MMT_BASIC_AI_LORD_SELECT,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 4,
                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + 205);
            }
            return;
        }

        // single player
        DAT_GameCore.numOfAIsWithCastleUnk = this->numberOfAIsWithAIV;
        int count = 0;
        for (int aiIndex = 0; aiIndex < countof(DAT_GameCore.arrayOfLordIdsWithAIVsUnk); ++aiIndex) {
            if (this->aivFileAvailabilityPerAIArray[aiIndex] != 0) {
                DAT_GameCore.arrayOfLordIdsWithAIVsUnk[count] = aiIndex + 1;
                ++count;
            }
        }
    }

}
}
