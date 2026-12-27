#include "../ScenarioDescription.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextEditorState.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/BuildMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00ed2794.hpp"
#include "OpenSHC/Globals/DAT_00ed2798.hpp"
#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapMissionType.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TextEditorState.hpp"
#include "OpenSHC/Globals/INT_00eb0b24.hpp"
#include "OpenSHC/Globals/INT_00ed27bc.hpp"
#include "OpenSHC/Globals/INT_00ed27c4.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D8900
        // FUNCTION: STRONGHOLDCRUSADER 0x004D8570
        void ScenarioDescription::MenuItemActionHandler_ScenarioDescription_Main(int button)
        {
            if (DAT_MenuTextInputState.currentModalDialog != OpenSHC::UI::Enums::MMT_NO_MENU) {
                return;
            }
            switch (button) {
            case 10:
                // start the mission
                DAT_TextEditorState.closeHelpDialogAndReturnToMenu();
                if (DAT_GameCore.gameSuspended == 1) {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILD_MENU, 0);
                    return;
                }
                if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_CUSTOM_MAP) {
                    if (DAT_GameCore.missionNumber1to20 <= 0) {
                        DAT_GameCore.missionNumber1to20 = 1;
                    }
                    DAT_GameCore.section1066 = 1;
                    DAT_GameCore.landscapingmenuMenuTabToSwitchTo.buildMenuTab = 231;
                    DAT_MapPropertiesState.loadMissionMapAndSetLord(DAT_GameCore.missionNumber1to20);
                    DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ASK_FOR_SLOT_ASSIGNMENT);
                    OpenSHC::UI::MenuItems::LobbyMenu::SetAIPlayerNickNames();
                    if (DAT_GameCore.missionNumber1to20 >= 16) {
                        DAT_GameSynchronyState.initializeFinalResultsForActivePlayers();
                    }
                }
                DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab = OpenSHC::UI::Enums::BMTT_CASTLE;
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILD_MENU, 0);
                DAT_MenuTextInputState.clearPreviousModalDialogs();
                DAT_00ed2794 = 0;
                DAT_SoundSystemState.endSpeechStreamsAndResetLoopFlags();
                DAT_MouseState.resetMouseButtonStates();
                return;
            case 12:
            case 13:
                // in the builder: back to the map choice, or ask first while a game is suspended
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CUSTOM_MAP) {
                    // the map choice's mission type: 0 just build, 1 economic, 2 siege, 3 invasion
                    switch (DAT_MapPropertiesState.SEC_U3_MapType2_1) {
                    case OpenSHC::Map::MT_SIEGE:
                        DAT_MapMissionType = 2;
                        break;
                    case OpenSHC::Map::MT_INVASION:
                        DAT_MapMissionType = 3;
                        break;
                    case OpenSHC::Map::MT_ECONOMIC:
                        DAT_MapMissionType = 1;
                        break;
                    case OpenSHC::Map::MT_JUST_BUILD:
                        DAT_MapMissionType = 0;
                        break;
                    }
                    if (!DAT_GameCore.gameSuspended) {
                        for (int i = 0; i < countof(DAT_BlendingDefinedData.PlayerSlotUnitColor); ++i) {
                            DAT_BlendingDefinedData.PlayerSlotUnitColor[i]
                                = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[i];
                        }
                        DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_SINGLEPLAYER_MAP_CHOICE, 0);
                        return;
                    }
                    DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = -7;
                    DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_YES_NO_DIALOG);
                    return;
                }
                // otherwise as 11
            case 11:
                if (INT_00ed27bc == 1) {
                    INT_00ed27bc = 0;
                    return;
                }
                DAT_TextEditorState.closeHelpDialogAndReturnToMenu();
                DAT_SoundSystemState.endSpeechStreamsAndResetLoopFlags();
                if (!DAT_GameCore.gameSuspended) {
                    if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION) {
                        DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_HISTORIC_MISSION_SELECT, 0);
                        return;
                    }
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_UNUSED_ECONOMIC_MISSION_SELECT, 0);
                    return;
                }
                DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 1000;
                DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_YES_NO_DIALOG);
                return;
            case 6:
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION
                    || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_ECONOMIC_CAMPAIGN_SH1) {
                    DAT_00ed2798 = 0;
                    DAT_TextEditorState.closeHelpDialogAndReturnToMenu();
                }
                return;
            case 8:
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION
                    || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_ECONOMIC_CAMPAIGN_SH1) {
                    DAT_00ed2798 = 2;
                    DAT_TextEditorState.closeHelpDialogAndReturnToMenu();
                }
                return;
            case 9:
                // the mission's help page
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION
                    || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_ECONOMIC_CAMPAIGN_SH1) {
                    DAT_00ed2798 = 3;
                    char helpSectionName[100];
                    // "mission%d.hlp"
                    OpenSHC::OS::_sprintf(helpSectionName, s_mission_d_hlp_005aaf7c, DAT_GameCore.missionNumber1to20);
                    DAT_TextEditorState.openScenarioHelpDialog(
                        DAT_TextEditorState.findOrAddHelpSectionName(helpSectionName));
                }
                return;
            case -1:
                // "Difficulty": from 0 to 3 and round again
                if (DAT_00ed2798 == 0
                    && (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION
                        || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_ECONOMIC_CAMPAIGN_SH1)
                    && !DAT_GameCore.gameSuspended) {
                    ++DAT_GameState.mapAndTime.difficulty;
                    if (DAT_GameState.mapAndTime.difficulty > 3) {
                        DAT_GameState.mapAndTime.difficulty = 0;
                    }
                    if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION) {
                        DAT_GameCore.missionDifficulty = DAT_GameState.mapAndTime.difficulty;
                        OpenSHC::UI::MenuItems::ScenarioDescription::LoadMissionObjectivesFromWinEvent();
                        return;
                    }
                    DAT_GameCore.missionDifficulty2 = DAT_GameState.mapAndTime.difficulty;
                    OpenSHC::UI::MenuItems::ScenarioDescription::LoadMissionObjectivesFromWinEvent();
                }
                return;
            case -2: // "View Briefing"
                INT_00ed27bc = 1;
                return;
            case -3: // "Restart Mission", asked first
                DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 44;
                DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_YES_NO_DIALOG);
                return;
            case -4: // "Next": the next description page
                ++INT_00eb0b24;
                if (INT_00eb0b24 >= INT_00ed27c4) {
                    INT_00eb0b24 = 0;
                }
                return;
            }
        }

    }
}
}
