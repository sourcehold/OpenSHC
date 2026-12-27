#include "../GameLost.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/Skirmish.func.hpp"
#include "OpenSHC/Game/Skirmish/SkirmishLobbySetupStructure.func.hpp"
#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/MenuItems/CustomScenarios.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MenuItems/MainMenu.func.hpp"
#include "OpenSHC/UI/MenuItems/OnlineVoteQuitAndQuitGame.func.hpp"
#include "OpenSHC/UI/MenuItems/SelectCrusade.func.hpp"
#include "OpenSHC/UI/MenuViews/Campaign.func.hpp"
#include "OpenSHC/Audio/MSS/enums/SHC_SoundStream.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/BOOLEnum_00ed279c.hpp"
#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DWORD_00ed27b4.hpp"
#include "OpenSHC/Globals/SEC_SkirmishLobbySetupStructure.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace GameLost {

            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DCD70
            // FUNCTION: STRONGHOLDCRUSADER 0x004DC9E0
            void MenuView_GameLost_DoEveryFrame()
            {
                // the bink test first (the greatest-lord screen first: quick_diff 0.9221 -> 0.9026)
                if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER) {
                    if (DAT_BinkControlState.binkObjPtrArray[0] == NULL) {
                        DAT_MouseState.draggingStopped = TRUE;
                    }
                } else {
                    OpenSHC::UI::MenuViews::Campaign::RenderGreatestLordScreen();
                }
                // in a campaign mission, leave 5 seconds after the first frame that gets here
                BOOLEnum timedOut = FALSE;
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION
                    && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_END_OF_GAME_SINGLE_PLAYER
                    && DAT_BinkControlState.holdingLastFrame[0] != 0) {
                    if (DWORD_00ed27b4 == 0) {
                        DWORD_00ed27b4 = timeGetTime();
                    } else if (timeGetTime() - DWORD_00ed27b4 > 5000) {
                        timedOut = TRUE;
                    }
                }
                if (!timedOut
                    && (!DAT_MouseState.draggingStopped
                        || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER)
                    && !BOOLEnum_00ed279c) {
                    return;
                }

                // SoundSystem::endSpeechStreamsAndResetLoopFlags (0x00424700), inlined
                DAT_SoundSystemState.streamFlagsAndLoopCount[OpenSHC::Audio::MSS::enums::SND_STR_SPEECH_2] = 0;
                DAT_SoundSystemState.streamFlagsAndLoopCount[OpenSHC::Audio::MSS::enums::SND_STR_SPEECH_1] = 0;
                DAT_SoundSystemState.endSoundStream(OpenSHC::Audio::MSS::enums::SND_STR_SPEECH_1);
                DAT_SoundSystemState.endSoundStream(OpenSHC::Audio::MSS::enums::SND_STR_SPEECH_2);
                DAT_BinkControlState.stopAllBinkPlayback();

                // one shared store at the end, as MSVC copies it into each arm (per arm: quick_diff 0.9221 -> 0.6937)
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER) {
                    if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                        // SKMasters slots: 0 custom skirmish, 1-50 skirmish trail, 51-80 warchest, 81-100 extreme
                        // SelectCrusade_Main: 1 skirmish trail, 2 custom skirmish, 3 warchest, 4 extreme
                        if (!DAT_GameCore.isSkirmishTrail) {
                            if (!DAT_GameCore.skipStoreSKMasters) {
                                OpenSHC::Game::Skirmish::StoreGameIntoSKMasters(0);
                            }
                            OpenSHC::UI::MenuItems::SelectCrusade::MenuItemActionHandler_SelectCrusade_Main(2);
                            SEC_SkirmishLobbySetupStructure.restoreSkirmishLobbySetup();
                        }
                        // compared with 1, as the original does
                        if (DAT_GameCore.isSkirmishTrail == TRUE) {
                            if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                                if (!DAT_GameCore.skipStoreSKMasters) {
                                    OpenSHC::Game::Skirmish::StoreGameIntoSKMasters(
                                        DAT_GameCore.extremeTrailProgress + 81);
                                }
                                OpenSHC::UI::MenuItems::SelectCrusade::MenuItemActionHandler_SelectCrusade_Main(4);
                            } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_WARCHEST) {
                                if (!DAT_GameCore.skipStoreSKMasters) {
                                    OpenSHC::Game::Skirmish::StoreGameIntoSKMasters(
                                        DAT_GameCore.warchestTrailProgress + 51);
                                }
                                OpenSHC::UI::MenuItems::SelectCrusade::MenuItemActionHandler_SelectCrusade_Main(3);
                            } else {
                                if (!DAT_GameCore.skipStoreSKMasters) {
                                    OpenSHC::Game::Skirmish::StoreGameIntoSKMasters(
                                        DAT_GameCore.skirmishTrailProgress + 1);
                                }
                                OpenSHC::UI::MenuItems::SelectCrusade::MenuItemActionHandler_SelectCrusade_Main(1);
                            }
                        }
                    } else if (DAT_GameSynchronyState.currentGameMode
                        == OpenSHC::Game::GM_SKIRMISH_END_OF_GAME_SINGLE_PLAYER) {
                        DAT_GameSynchronyState.currentGameMode = OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER;
                        DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_RANKING_GAMES, 0);
                    } else {
                        // 7 is the "Quit Mission" action
                        DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 7;
                        OpenSHC::UI::MenuItems::OnlineVoteQuitAndQuitGame::
                            MenuItemActionHandler_General_ConfirmationDialogAnswer(22);
                        if (DAT_GameSynchronyState.isHost) {
                            SEC_SkirmishLobbySetupStructure.restoreSkirmishLobbySetup();
                            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_HOST_SHARE_LOBBY_STATE);
                        }
                    }
                } else if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION) {
                    DAT_GameCore.switchToScenarioDescriptionMenuView();
                } else if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_ECONOMIC_CAMPAIGN_SH1) {
                    DAT_GameCore.exitToScenarioDescriptionMenu();
                } else if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CUSTOM_MAP) {
                    // a switch, as the original's sub / je (if / else: quick_diff 0.9221 -> 0.9121)
                    switch (DAT_MapPropertiesState.SEC_U3_MapType2_1) {
                    case OpenSHC::Map::MT_ECONOMIC:
                        OpenSHC::UI::MenuItems::MainMenu::MenuItemActionHandler_MainMenu_Main(3);
                        break;
                    default:
                        OpenSHC::UI::MenuItems::CustomScenarios::MenuItemActionHandler_CustomScenarios_Main(4);
                        break;
                    }
                } else {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAIN_MENU, 0);
                }
                DAT_GameCore.skipStoreSKMasters = 0;
            }

        }
    }
}
}
