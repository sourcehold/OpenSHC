#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Rendering/Bink.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/AiLordSelect.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00b960dc.hpp"
#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x00440E50
        void LobbyMenu::MenuItemActionHandler_LobbyMenu_PlayerListAndNpcButtons(int buttonID, ...)
        {
            if (DAT_00b960dc != 0 || DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_ROUNDTABLE
                || buttonID >= 0) {
                return;
            }
            // -1 to -9: the rows of the player list; a click on one's own row toggles it
            // fixme: -9 reads one past the order array (index 9 of 9), as the original does
            if (buttonID > -10) {
                if (DAT_GameSynchronyState.DAT_RoundTableOrderArray[-buttonID]
                        == DAT_GameSynchronyState.currentPlayerSlotID
                    && DAT_GameSynchronyState.flag_0x7aad8
                    && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    DAT_GameSynchronyState.DAT_PlayerSlotArraySomeValue[DAT_GameSynchronyState.currentPlayerSlotID]
                        ^= 1;
                    DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_HOST_ANNOUNCE_TEAMS_AND_POSITIONS);
                }
                return;
            }
            if (buttonID == -101) {
                if (!DAT_GameSynchronyState.isHost) {
                    return;
                }
                OpenSHC::UI::MenuItems::AiLordSelect::ClearLobbyHoveredAI();
                if (DAT_GameCore.numOfAIsWithCastleUnk <= 8) {
                    DAT_MenuModalComposition1.setExtraActiveModalDialog(OpenSHC::UI::Enums::MMT_BASIC_AI_LORD_SELECT,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 4,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 205);
                } else {
                    DAT_MenuModalComposition1.setExtraActiveModalDialog(OpenSHC::UI::Enums::MMT_EXTENDED_AI_LORD_SELECT,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 4,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 205);
                }
                if (DAT_GameCore.genieVoiceActive) {
                    // "Choose your adversary"
                    DAT_SFXState.playWAVSFX(SFX_ChooseYourAdversary);
                }
                return;
            }
            if (buttonID == -102) {
                if (!DAT_GameSynchronyState.isHost) {
                    return;
                }
                if (DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_NONE) {
                    if (DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_BASIC_AI_LORD_SELECT
                        && DAT_MenuModalComposition1.activeModalDialogID
                            != OpenSHC::UI::Enums::MMT_EXTENDED_AI_LORD_SELECT) {
                        return;
                    }
                    DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                }
                OpenSHC::UI::MenuItems::AiLordSelect::SyncPlayerGroupArrays();
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_ROUNDTABLE, FALSE);
                DAT_GameSynchronyState.reorderTeamsAndPositions();
                if (DAT_GameCore.genieVoiceActive) {
                    // "The round table"
                    DAT_SFXState.playWAVSFX(SFX_TheRoundTable);
                }
                return;
            }
            if (buttonID == -103) {
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    return;
                }
                if (!DAT_GameSynchronyState.isHost) {
                    return;
                }
                if (DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_NONE) {
                    return;
                }
                DAT_SFXState.setUpSFXToPlayUnk(OpenSHC::Audio::SFX::SEID_UNKNOWN_0xFC);
                DAT_MenuModalComposition1.activateModalDialog(
                    OpenSHC::UI::Enums::MMT_CHOOSE_RANDOM_NUMBER_OF_ENEMIES, FALSE);
                DAT_MenuHandlerState.currentMenu->hoveredItem = NULL;
                DAT_BottomLeftTextDisplayState.currentlyDisplayedTextIsDisplayedUnk = 0;
                return;
            }
            // -201 down: the buttons beside each slot of the round table
            if (!DAT_GameSynchronyState.isHost) {
                return;
            }
            // -201 is the round table's first row. The slot is read twice through row, as the original reads it:
            // read once into a local, the -200 goes into the array's address and every register after it differs.
            int const row = -buttonID - 200;
            if (DAT_GameSynchronyState.DAT_RoundTableOrderArray[row] <= 0) {
                return;
            }
            int const playerID = DAT_GameSynchronyState.DAT_RoundTableOrderArray[row];
            if (playerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                return;
            }
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1) {
                if (!DAT_GameSynchronyState.slotActionPending[playerID]) {
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = playerID;
                    DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_UNKNOWN_85);
                    DAT_SFXState.scheduleSFXVariation(OpenSHC::Audio::SFX::SEID_UNKNOWN_0x60, 2);
                    DAT_GameSynchronyState.slotActionPending[playerID] = 1;
                }
                return;
            }
            if (DAT_GameSynchronyState.currentAIArray[playerID] == OpenSHC::AI::AITA_NULL) {
                return;
            }
            // message 21: the lord's line when he is taken out of the lobby (22 is the one when he joins)
            OpenSHC::Rendering::Bink::PlayAMessageFromAI(DAT_GameSynchronyState.currentAIArray[playerID], 21);
            DAT_GameSynchronyState.currentAIArray[playerID] = OpenSHC::AI::AITA_NULL;
            OpenSHC::UI::MenuItems::LobbyMenu::RemovePositionOfPlayer(playerID);
            DAT_GameSynchronyState.reorderTeamsAndPositions();
            DAT_GameSynchronyState.reparseMaps = TRUE;
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                DAT_GameSynchronyState.DAT_GameCommandParam0 = playerID;
                DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_HOST_REMOVE_PLAYER_BY_SLOT);
            }
        }

    }
}
}
