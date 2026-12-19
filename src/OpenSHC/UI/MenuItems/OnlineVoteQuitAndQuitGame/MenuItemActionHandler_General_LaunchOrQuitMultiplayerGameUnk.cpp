// disable deprecation warnings for strcat
#pragma warning(disable : 4996)

#include "../OnlineVoteQuitAndQuitGame.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/Skirmish.func.hpp"
#include "OpenSHC/Game/Skirmish/SkirmishLobbySetupStructure.func.hpp"
#include "OpenSHC/IO/FilePackager.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/Actions.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/WindowAndDirectDraw.func.hpp"
#include "OpenSHC/UI/MenuItems/CustomScenarios.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MenuItems/HistoricCampaignSelect.func.hpp"
#include "OpenSHC/UI/MenuItems/MainMenu.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuModals/ProgressBarBox.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/DE/SHCDE/eMusicIDs.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/GameModeInt.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition3.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"
#include "OpenSHC/Globals/SEC_SkirmishLobbySetupStructure.hpp"
#include "OpenSHC/Globals/UI_MissionModeIntent.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x00494950
        void OnlineVoteQuitAndQuitGame::MenuItemActionHandler_General_LaunchOrQuitMultiplayerGameUnk(int button, ...)
        {
            switch (button) {
            // 22 carries out what the open dialog asks (DAT_MenuOptionsActionParameter), 23 declines it
            case 22:
                // (int): -7 is a case (on the unsigned field the dispatch has no entry for it)
                switch ((int)DAT_MenuTextInputState.DAT_MenuOptionsActionParameter) {
                // the player colours back to their defaults, then on into 7's and 1000's code
                case -7:
                    for (int i = 0; i < countof(DAT_BlendingDefinedData.PlayerSlotUnitColor); ++i) {
                        DAT_BlendingDefinedData.PlayerSlotUnitColor[i]
                            = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[i];
                    }
                // leave the game: a multiplayer game for its lobby, the others for the menu they came from
                case 7:
                case 1000: {
                    // a local, read after this test (before it, two registers swap; without a local the match is lost)
                    if (DAT_GameSynchronyState.currentGameMode == Game::GM_MULTIPLAYER) {
                        DAT_GameSynchronyState.initMultiplayerLobbyState();
                        return;
                    }
                    Game::GameModeInt const gameMode = DAT_GameSynchronyState.currentGameMode;
                    DAT_GameSynchronyState.disconnectDPlay();
                    DAT_MouseState.resetMouseState2();
                    DAT_VideoBikQueue.storedMessages_0x924 = 0;
                    DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                    DAT_MenuModalComposition2.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                    DAT_MenuModalComposition3.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                    DAT_SoundSystemState.stopAllActiveSounds();
                    DAT_GameCore.currentlyInGameUnk_0xa4 = FALSE;
                    if (DAT_GameCore.field_0x6c) {
                        DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 31;
                        DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_PROGRESS_BAR_BOX, FALSE);
                        DAT_MenuModalComposition1.renderMenuModal();
                        DAT_WindowAndDirectDraw.pendingBltMode = 1;
                        DAT_WindowAndDirectDraw.renderBltAndFlip(0);
                        // "auto_backup_map.map"
                        DAT_ResourceManager.resolveResourceFileName(IO::FRT_MAPS, STR_AUTOBACKUPMAP);
                        FilePackagerObj.loadAndSaveBarFunc
                            = OpenSHC::UI::MenuModals::ProgressBarBox::RenderLoadAndSaveBar;
                        FilePackagerObj.readMapOrSavFile(DAT_MapDefinedData.MapSectionAddressArray);
                        DAT_TileMapState.prepareMap();
                        DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                        DAT_GameCore.switchToMenuView(UI::Enums::MVT_MAP_EDITOR_PROPERTIES, 0);
                        DAT_GameCore.field_0x6c = FALSE;
                    } else if (UI_MissionModeIntent) {
                        if (DAT_GameCore.gameMode_2 == Game::GM_CAMPAIGN_MISSION) {
                            DAT_GameCore.switchToMenuView(UI::Enums::MVT_HISTORIC_MISSION_SELECT, 0);
                        } else {
                            DAT_GameCore.switchToMenuView(UI::Enums::MVT_UNUSED_ECONOMIC_MISSION_SELECTUnk, 0);
                        }
                    } else if (DAT_MenuTextInputState.DAT_MenuOptionsActionParameter == 7) {
                        if (gameMode == Game::GM_SOLITARY) {
                            if (DAT_GameCore.gameMode_2 == Game::GM_BUILDERUnk) {
                                if (DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_INVASION) {
                                    UI::MenuItems::CustomScenarios::MenuItemActionHandler_CustomScenarios_Main(4);
                                } else {
                                    UI::MenuItems::MainMenu::MenuItemActionHandler_MainMenu_Main(3);
                                }
                            } else {
                                DAT_GameCore.switchToMenuView(UI::Enums::MVT_MAIN_MENU, 0);
                            }
                        } else if (gameMode == Game::GM_SKIRMISH_SINGLE_PLAYER) {
                            if (DAT_GameCore.gameMode_2 == Game::GM_CAMPAIGN_MISSION) {
                                UI::MenuItems::HistoricCampaignSelect::
                                    MenuItemActionHandler_HistoricCampaignSelect_Main(4);
                            } else if (!DAT_GameCore.isSkirmishTrail) {
                                DAT_GameCore.switchToMenuView(UI::Enums::MVT_UNKNOWN_61_RETURN_TO_SKIRMISH_MENUUnk, 0);
                            } else {
                                DAT_GameCore.gameSuspended = 0;
                                DAT_GameCore.switchToMenuView(UI::Enums::MVT_CRUSADE_MAP, 0);
                            }
                        } else {
                            DAT_GameSynchronyState.nextModalDialog = UI::Enums::MMT_CHOOSE_NETWORK_SERVICE_PROVIDER;
                            DAT_GameCore.gameMode_2 = Game::GM_SKIRMISH_AND_MULTIPLAYER;
                            DAT_GameCore.xbowProducible_logic = 1;
                            DAT_GameCore.pikeProducible_logic = 1;
                            DAT_GameCore.swordProducible_logic = 1;
                            DAT_GameCore.bowProducible_logic = 1;
                            DAT_GameCore.spearProducible_logic = 1;
                            DAT_GameCore.maceProducible_logic = 1;
                            DAT_GameCore.switchToMenuView(UI::Enums::MVT_MP_CONNECTION, 0);
                            for (int i = 0; i < countof(DAT_BlendingDefinedData.PlayerSlotUnitColor); ++i) {
                                DAT_BlendingDefinedData.PlayerSlotUnitColor[i]
                                    = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[i];
                            }
                        }
                    } else {
                        DAT_GameCore.switchToMenuView(UI::Enums::MVT_SINGLEPLAYER_MAP_CHOICE, 0);
                    }
                    if (DAT_MenuTextInputState.currentModalDialog != UI::Enums::MMT_NO_MENU) {
                        DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                    } else {
                        DAT_MenuTextInputState.closeAllModalDialogs();
                    }
                    break;
                }
                case 9:
                    DAT_GameSynchronyState.disconnectDPlay();
                    DAT_WindowAndDirectDraw.postWindowCloseMessage = 1;
                    DAT_GameCore.currentlyInGameUnk_0xa4 = FALSE;
                    break;
                // one if / else, one break (with an early break the currentModalDialog test shares this call, not 43's)
                case 30:
                    if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
                        && DAT_GameSynchronyState.currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER) {
                        DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_GameCore.mapTimeInTicks;
                        DAT_GameSynchronyState.DAT_GameCommandParam1
                            = DAT_GameSynchronyState.computeSomeHashOnUnitArray();
                        DAT_GameSynchronyState.DAT_GameCommandParam2 = 0;
                        DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SAVE);
                        DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                    } else {
                        DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 32;
                        DAT_MenuTextInputState.activateModalDialogAndClearText(UI::Enums::MMT_PROGRESS_BAR_BOX);
                    }
                    break;
                case 43:
                    DAT_GameCore.isTimeHalted2 = 0;
                    DAT_GameCore.switchToMenuView(UI::Enums::MVT_CUSTOM_SCENARIOS, 0);
                    DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                    break;
                // restart the game
                case 44:
                    DAT_MouseState.resetMouseState2();
                    DAT_VideoBikQueue.storedMessages_0x924 = 0;
                    DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                    DAT_MenuModalComposition2.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                    DAT_MenuModalComposition3.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                    DAT_SoundSystemState.stopAllActiveSounds();
                    DAT_SoundEffectsHelperData1.SEC_Section1079.musicState = 1;
                    DAT_SoundSystemState.setSomeSoundTime();
                    DAT_SoundSystemState.setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_NARR1);
                    DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                    if (DAT_GameSynchronyState.currentGameMode == Game::GM_SKIRMISH_SINGLE_PLAYER) {
                        if (DAT_GameCore.gameMode_2 != Game::GM_CAMPAIGN_MISSION) {
                            // compared with TRUE, as the original does (a truth test changes the compare)
                            if (DAT_GameCore.isSkirmishTrail == TRUE) {
                                if (DAT_GameCore.currentTrailType == Game::TT_EXTREME) {
                                    if (DAT_GameCore.extremeTrailProgress < 20) {
                                        Game::Skirmish::SetupSkirmishMode(DAT_GameCore.extremeTrailProgress);
                                    }
                                } else if (DAT_GameCore.currentTrailType == Game::TT_WARCHEST) {
                                    if (DAT_GameCore.warchestTrailProgress < 30) {
                                        Game::Skirmish::SetupSkirmishMode(DAT_GameCore.warchestTrailProgress);
                                    }
                                } else if (DAT_GameCore.skirmishTrailProgress < 50) {
                                    Game::Skirmish::SetupSkirmishMode(DAT_GameCore.skirmishTrailProgress);
                                }
                                break;
                            }
                            SEC_SkirmishLobbySetupStructure.restoreSkirmishLobbySetup();
                            UI::Actions::LaunchSkirmishGame(0);
                            DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0);
                            break;
                        }
                    } else {
                        if (DAT_GameCore.gameMode_2 == Game::GM_BUILDERUnk) {
                            DAT_GameCore.currentMenuViewType = UI::Enums::MVT_UNKNOWN_49_DOES_NOTHINGUnk;
                            OpenSHC::UI::MenuItems::General::ResetSomeValuesFunctionUnk();
                            DAT_PencilRenderCore.drawColorBox(0, 0, DAT_WindowAndDirectDraw.resolutionX,
                                DAT_WindowAndDirectDraw.resolutionY, COL_BLACK.shortValue);
                            UI::Actions::LaunchSinglePlayerGameUnk(1);
                            break;
                        }
                        if (DAT_GameCore.gameMode_2 == Game::GM_CAMPAIGN_MISSION) {
                            DAT_GameCore.removeJesterAndLadyUnitsInCertainMissions();
                        }
                        if (DAT_GameCore.gameMode_2 == Game::GM_ECONOMIC_CAMPAIGN_SH1) {
                            DAT_GameCore.removeLadyAndJester();
                        }
                    }
                    DAT_GameCore.gameSuspended = 0;
                    DAT_GameCore.switchToMenuView(UI::Enums::MVT_SCENARIO_DESCRIPTION, 0);
                    break;
                case 47:
                    DAT_GameCore.switchToMenuView(UI::Enums::MVT_MISSION_FINISHED_TRANSITION, 0);
                    DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                    DAT_GameCore.section1095 = 0;
                    break;
                case 49:
                    DAT_MapPropertiesState.spawnInvasionEventAttackWave();
                    DAT_MenuTextInputState.popModalDialog();
                    break;
                case 2000:
                    // ".map"
                    strcat(DAT_GameSynchronyState.unknownMapName_01, S__MAP_005A2294);
                    DAT_ResourceManager.resolveResourceFileName(IO::FRT_MAPS, DAT_GameSynchronyState.unknownMapName_01);
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = 0;
                    DAT_GameSynchronyState.queueCommand(Synchrony::GCT_START_OR_STOP_SEND_MAP_FILEUnk);
                    DAT_MenuTextInputState.popModalDialog();
                    break;
                default:
                    DAT_MenuTextInputState.popModalDialog();
                    break;
                }
                break;
            case 23:
                if (DAT_MenuTextInputState.DAT_MenuOptionsActionParameter == 2000) {
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = 1;
                    DAT_GameSynchronyState.queueCommand(Synchrony::GCT_START_OR_STOP_SEND_MAP_FILEUnk);
                }
                if (DAT_MenuTextInputState.DAT_MenuOptionsActionParameter == 47) {
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].playerDeathRelated = 0;
                    DAT_MapPropertiesState.activateScenarioTypeEvents();
                    DAT_MapPropertiesState.createScenarioEventForNextMonth();
                    DAT_GameCore.section1095 = 2;
                }
                DAT_MenuTextInputState.popModalDialog();
                break;
            }
            // one call for every path (written out in each path, the compiler merges the paths' ends)
            DAT_MouseState.resetMouseState2();
        }

    }
}
}
