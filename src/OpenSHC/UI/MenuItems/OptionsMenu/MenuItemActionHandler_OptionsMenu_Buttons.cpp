#include "../OptionsMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Text/TextEditorState.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Audio/SFX/SpeechEffectID.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextEditorState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00496CF0
        // FUNCTION: STRONGHOLDCRUSADER 0x00496B80
        void OptionsMenu::MenuItemActionHandler_OptionsMenu_Buttons(int button)
        {
            switch (button) {
            case 39:
                // "Briefing", for campaign missions and for scenarios with a mission type
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                    && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_CRUSADER_TUTORIAL
                    && (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION
                        || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_ECONOMIC_CAMPAIGN_SH1
                        || (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CUSTOM_MAP
                            && DAT_MapPropertiesState.scenarionMissionType != 0))) {
                    DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                    DAT_GameCore.gameSuspended = 1;
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_SCENARIO_DESCRIPTION, 0);
                    DAT_MenuModalComposition2.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                }
                break;
            case 10:
                // "Resume Game"
                DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                break;
            case 2:
                // "Load": always from the main menu; in a game only when playing alone
                if (DAT_GameCore.currentMenuViewType != OpenSHC::UI::Enums::MVT_MAIN_MENU) {
                    if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState
                            != 0) {
                            break;
                        }
                    } else if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                        break;
                    }
                    if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR
                        || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT
                        || DAT_GameCore.isTestingEditorMap != 0
                        || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
                        break;
                    }
                }
                DAT_MenuTextInputState.loadOrSaveGame(OpenSHC::UI::Enums::MMT_LOAD_MAP);
                break;
            case 3:
                // "Save": alone, or online as the host
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState != 0) {
                        break;
                    }
                } else if (!DAT_GameSynchronyState.isHost) {
                    break;
                }
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR
                    || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT || DAT_GameCore.isTestingEditorMap != 0
                    || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
                    break;
                }
                DAT_MenuTextInputState.loadOrSaveGame(OpenSHC::UI::Enums::MMT_SAVE_MAP);
                break;
            case 26:
                // "Help"
                DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                DAT_MenuModalComposition2.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                // section 0 is help_main.hlp, the help's main page
                DAT_TextEditorState.openInGameHelpDialog(0);
                break;
            case 24:
                // "Options"
                DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_PAUSE_MENU_OPTIONS);
                break;
            case 7:
                // "Quit Mission": online it opens the online quit dialog; alone it asks as "Exit Crusader" does
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                    && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                    DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_ONLINE_QUIT_GAME, FALSE);
                    break;
                }
                // falls through
            case 9:
                // "Exit Crusader": the yes/no dialog acts on the button stored here
                DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_GENERAL_QUITGAME);
                DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = button;
                DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_YES_NO_DIALOG);
                break;
            case 44:
                // "Restart Mission", for campaign missions, plain scenarios and skirmishes
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION
                    || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_ECONOMIC_CAMPAIGN_SH1
                    || (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CUSTOM_MAP && DAT_GameCore.isTestingEditorMap == 0)
                    || DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = button;
                    DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_YES_NO_DIALOG);
                }
                break;
            }
            DAT_MouseState.resetMouseButtonStates();
        }

    }
}
}
