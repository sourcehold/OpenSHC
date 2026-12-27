#include "../OnlineVoteQuitAndQuitGame.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004959C0
        // FUNCTION: STRONGHOLDCRUSADER 0x00495860
        void OnlineVoteQuitAndQuitGame::MenuItemActionHandler_OnlineVoteQuitAndQuitGame_Main(int button)
        {
            // the cases in the original's block order
            switch (button) {
            case 1:
                DAT_GameSynchronyState.currentGameMode = OpenSHC::Game::GM_MULTIPLAYER_END_OF_GAME;
                DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 7;
                OpenSHC::UI::MenuItems::OnlineVoteQuitAndQuitGame::
                    MenuItemActionHandler_General_ConfirmationDialogAnswer(22);
                break;
            case 2: {
                // a vote needs someone else to answer it
                int playerCount = 0;
                for (int slot = 1; slot < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++slot) {
                    if (DAT_GameSynchronyState.currentPlayerFullIDArray[slot] != -1) {
                        playerCount++;
                    }
                }
                if (playerCount > 1) {
                    DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                    DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SEND_QUIT_GAME_QUESTION);
                    DAT_GameSynchronyState.quitGameVoteState = 2;
                    // the empty slots count as yes votes, and so does the player asking
                    for (int slot = 1; slot < countof(DAT_GameSynchronyState.quitGameVoteArray); ++slot) {
                        DAT_GameSynchronyState.quitGameVoteArray[slot]
                            = DAT_GameSynchronyState.currentPlayerFullIDArray[slot] == -1;
                    }
                    DAT_GameSynchronyState.quitGameVoteArray[DAT_GameSynchronyState.currentPlayerSlotID] = 1;
                    DAT_GameSynchronyState.quitGameVoteRequestTime = timeGetTime();
                    break;
                }
                // alone in the game, the player quits at once, as with button 1: the code is repeated here rather
                // than falling into case 1, for the match
                DAT_GameSynchronyState.currentGameMode = OpenSHC::Game::GM_MULTIPLAYER_END_OF_GAME;
                DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 7;
                OpenSHC::UI::MenuItems::OnlineVoteQuitAndQuitGame::
                    MenuItemActionHandler_General_ConfirmationDialogAnswer(22);
                break;
            }
            case 4:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = 0;
                DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SEND_QUIT_GAME_VOTE);
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                break;
            case 5:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = 1;
                DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SEND_QUIT_GAME_VOTE);
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                break;
            case 3:
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                break;
            }
            DAT_MouseState.resetMouseButtonStates();
        }

    }
}
}
