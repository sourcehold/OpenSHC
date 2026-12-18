#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/Actions.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MenuItems/OnlineVoteQuitAndQuitGame.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_00b960dc.hpp"
#include "OpenSHC/Globals/DAT_00b960f4.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00b95960.hpp"
#include "OpenSHC/Globals/INT_00b95b74.hpp"
#include "OpenSHC/Globals/INT_00b95f64.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x00442640
        void LobbyMenu::MenuItemActionHandler_LobbyMenu_LobbyscreenStartButtonClick(int action, ...)
        {
            if (DAT_00b960dc != 0) {
                return;
            }
            if (DAT_MenuTextInputState.currentModalDialog != OpenSHC::UI::Enums::MMT_NO_MENU) {
                return;
            }
            // case 105's index, declared here: declared in its case, the two loads of case 4's sum swap
            int mapIndex = 0;
            switch (action) {
            case -1:
                // chat scroll up
                if (DAT_GameSynchronyState.chatScrollOffset < 15) {
                    ++DAT_GameSynchronyState.chatScrollOffset;
                }
                break;
            case -2:
                // chat scroll down
                if (DAT_GameSynchronyState.chatScrollOffset > 0) {
                    --DAT_GameSynchronyState.chatScrollOffset;
                }
                break;
            case 1:
                // load game: only when every occupied slot is ready
                if (!DAT_GameSynchronyState.isHost) {
                    break;
                }
                for (int player = 1; player < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++player) {
                    if (DAT_GameSynchronyState.currentPlayerFullIDArray[player] != -1
                        && DAT_GameSynchronyState.DAT_PlayerSlotArraySomeValue[player] == 0) {
                        return;
                    }
                }
                if (DAT_GameSynchronyState.checkPlayerSetValid() >= 2) {
                    DAT_MenuTextInputState.field_0x9c = 1;
                    DAT_MenuTextInputState.loadOrSaveGame(9);
                    DAT_GameSynchronyState.reparseMaps = TRUE;
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                }
                break;
            case 2:
                // leave the lobby
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    DAT_UserTextHandlerState.resetToTextIndex(9);
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAIN_MENU, 0);
                    if (DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_ROUNDTABLE
                        || DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_BASIC_AI_LORD_SELECT
                        || DAT_MenuModalComposition1.activeModalDialogID
                            == OpenSHC::UI::Enums::MMT_EXTENDED_AI_LORD_SELECT) {
                        DAT_MenuModalComposition1.activeModalDialogID = OpenSHC::UI::Enums::MMT_NONE;
                    }
                } else {
                    DAT_GameSynchronyState.currentGameMode = OpenSHC::Game::GM_MULTIPLAYER_END_OF_GAME;
                    DAT_UserTextHandlerState.resetToTextIndex(9);
                    DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 7;
                    OpenSHC::UI::MenuItems::OnlineVoteQuitAndQuitGame::
                        MenuItemActionHandler_General_LaunchOrQuitMultiplayerGameUnk(22);
                    if (DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_ROUNDTABLE
                        || DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_BASIC_AI_LORD_SELECT
                        || DAT_MenuModalComposition1.activeModalDialogID
                            == OpenSHC::UI::Enums::MMT_EXTENDED_AI_LORD_SELECT) {
                        DAT_MenuModalComposition1.activeModalDialogID = OpenSHC::UI::Enums::MMT_NONE;
                        DAT_GameSynchronyState.reorderTeamsAndPositions();
                    }
                }
                break;
            case -20:
            case 3:
                // ready button
                if (DAT_GameSynchronyState.flag_0x7aad8 && DAT_GameSynchronyState.DAT_TwoIfNotHost == 2) {
                    DAT_GameSynchronyState.DAT_PlayerSlotArraySomeValue[DAT_GameSynchronyState.currentPlayerSlotID]
                        ^= 1;
                    DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_HOST_ANNOUNCE_TEAMS_AND_POSITIONS);
                }
                if (DAT_GameSynchronyState.isHost
                    && DAT_GameSynchronyState.DAT_PlayerSlotArraySomeValue[DAT_GameSynchronyState.currentPlayerSlotID]
                        != 0) {
                    DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_CHANGE_GAME_INTENSITY_OR_BALANCE);
                }
                break;
            case 4:
                // start the game: only when every occupied slot is ready
                if (!DAT_GameSynchronyState.isHost) {
                    break;
                }
                for (int player = 1; player < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++player) {
                    if (DAT_GameSynchronyState.currentPlayerFullIDArray[player] != -1
                        && DAT_GameSynchronyState.DAT_PlayerSlotArraySomeValue[player] == 0) {
                        return;
                    }
                }
                if (DAT_GameSynchronyState.checkPlayerSetValid() >= 2
                    && DAT_GameSynchronyState.DAT_MapSelectionScrollOffset
                            + DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected
                        >= 0
                    && DAT_GameSynchronyState.unknownMapRelatedReceivedDataArray[DAT_MenuTextInputState
                               .DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionScrollOffset
                                   + DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected]]
                        > 0) {
                    SEC_RNG.setTimeBasedSeed();
                    DAT_UserTextHandlerState.resetToTextIndex(9);
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = 0;
                    DAT_GameSynchronyState.queueCommand(
                        OpenSHC::Synchrony::GCT_TRIGGER_LOBBY_PLAYER_INFORMATION_REFRESH);
                    DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_CHANGE_GAME_INTENSITY_OR_BALANCE);
                    if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                        DAT_GameCore.isSkirmishTrail = FALSE;
                        OpenSHC::UI::Actions::LaunchSkirmishGame(0);
                    } else {
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_START_MULTIPLAYER_GAME);
                    }
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                }
                break;
            case -10:
                // map list scroll up
                if (DAT_GameSynchronyState.DAT_MapSelectionScrollOffset > 0) {
                    --DAT_GameSynchronyState.DAT_MapSelectionScrollOffset;
                    if (DAT_GameSynchronyState.isHost) {
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_CHANGE_MAP_SELECTION);
                    }
                }
                break;
            case -11:
                // map list scroll down
                if (DAT_GameSynchronyState.DAT_MapSelectionScrollOffset
                    < DAT_GameSynchronyState.DAT_MapSelectionTotalNumber - 8) {
                    ++DAT_GameSynchronyState.DAT_MapSelectionScrollOffset;
                    if (DAT_GameSynchronyState.isHost) {
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_CHANGE_MAP_SELECTION);
                    }
                }
                break;
            case -100:
                // map description scroll up
                DAT_00b960f4 -= 14;
                if (DAT_00b960f4 < -19) {
                    DAT_00b960f4 = -19;
                }
                break;
            case -101: {
                // map description scroll down
                int const limit = INT_00b95b74 - 114;
                if (DAT_00b960f4 < limit) {
                    DAT_00b960f4 += 14;
                    if (DAT_00b960f4 > limit) {
                        DAT_00b960f4 = limit;
                    }
                }
                break;
            }
            case -200:
                // pick up the keep position under the mouse
                if (!DAT_GameSynchronyState.isHost) {
                    break;
                }
                for (int position = 0; position < countof(DAT_GameCore.keepPositions); ++position) {
                    if (DAT_GameCore.keepPositions[position].x < 0
                        || DAT_MouseState.screenSpaceX
                            < DAT_GameCore.keepPositions[position].x + DAT_WindowAndDirectDraw.mainMenuBorderWidth + 572
                        || DAT_MouseState.screenSpaceX > DAT_GameCore.keepPositions[position].x
                                + DAT_WindowAndDirectDraw.mainMenuBorderWidth + 595) {
                        continue;
                    }
                    int const y = DAT_GameCore.keepPositions[position].y + DAT_WindowAndDirectDraw.mainMenuBorderHeight;
                    if (DAT_MouseState.screenSpaceY < y + 3 || DAT_MouseState.screenSpaceY > y + 35) {
                        continue;
                    }
                    INT_00b95960 = DAT_GameSynchronyState.playerPositionsArray[position];
                    INT_00b95f64 = position;
                    return;
                }
                break;
            case -201:
                // drop it on the keep position under the mouse: swap the two players' positions
                if (!DAT_GameSynchronyState.isHost) {
                    break;
                }
                if (INT_00b95960 >= 0) {
                    for (int position = 0; position < countof(DAT_GameCore.keepPositions); ++position) {
                        if (DAT_GameCore.keepPositions[position].x < 0
                            || DAT_MouseState.screenSpaceX < DAT_GameCore.keepPositions[position].x
                                    + DAT_WindowAndDirectDraw.mainMenuBorderWidth + 572
                            || DAT_MouseState.screenSpaceX > DAT_GameCore.keepPositions[position].x
                                    + DAT_WindowAndDirectDraw.mainMenuBorderWidth + 595) {
                            continue;
                        }
                        int const y
                            = DAT_GameCore.keepPositions[position].y + DAT_WindowAndDirectDraw.mainMenuBorderHeight;
                        if (DAT_MouseState.screenSpaceY < y + 3 || DAT_MouseState.screenSpaceY > y + 35) {
                            continue;
                        }
                        int const dragged = DAT_GameSynchronyState.playerPositionsArray[INT_00b95f64];
                        DAT_GameSynchronyState.playerPositionsArray[INT_00b95f64]
                            = DAT_GameSynchronyState.playerPositionsArray[position];
                        DAT_GameSynchronyState.playerPositionsArray[position] = dragged;
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_HOST_ANNOUNCE_TEAMS_AND_POSITIONS);
                        break;
                    }
                }
                INT_00b95960 = -1;
                break;
            case 105:
                mapIndex = DAT_GameSynchronyState.DAT_MapSelectionScrollOffset
                    + DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected;
                DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[mapIndex];
                DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_UNKNOWN_103);
                break;
            case 413:
                DAT_SFXState.setUpSFXToPlayUnk(OpenSHC::Audio::SFX::SEID_UNKNOWN_0xFD);
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_RANKING_GAMES, 0);
                break;
            }
        }

    }
}
}
