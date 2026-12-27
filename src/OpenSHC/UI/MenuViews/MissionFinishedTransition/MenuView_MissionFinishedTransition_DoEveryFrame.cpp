#include "../MissionFinishedTransition.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/Skirmish.func.hpp"
#include "OpenSHC/Game/Skirmish/SkirmishLobbySetupStructure.func.hpp"
#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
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
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/DWORD_00ed27b4.hpp"
#include "OpenSHC/Globals/SEC_SkirmishLobbySetupStructure.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DC890
        // FUNCTION: STRONGHOLDCRUSADER 0x004DC500
        void MissionFinishedTransition::MenuView_MissionFinishedTransition_DoEveryFrame()
        {
            if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER) {
                if (DAT_BinkControlState.binkObjPtrArray[0] == NULL) {
                    DAT_MouseState.draggingStopped = TRUE;
                }
            } else {
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_END_OF_GAME_SINGLE_PLAYER) {
                    DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0,
                        (DAT_WindowAndDirectDraw.resolutionX - DAT_TextureRenderCoreObject.loadedGfxArray[0].width) / 2,
                        (DAT_WindowAndDirectDraw.resolutionY - DAT_TextureRenderCoreObject.loadedGfxArray[0].height)
                            / 2);
                }
                OpenSHC::UI::MenuViews::Campaign::RenderGreatestLordScreen();
            }
            // a flag, not a goto: the timed-out path skips the return below
            BOOLEnum waitedLongEnough = FALSE;
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION
                && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_END_OF_GAME_SINGLE_PLAYER
                && DAT_BinkControlState.holdingLastFrame[0] != 0) {
                if (DWORD_00ed27b4 == 0) {
                    DWORD_00ed27b4 = timeGetTime();
                } else if (timeGetTime() - DWORD_00ed27b4 > 5000) {
                    waitedLongEnough = TRUE;
                }
            }
            if (!waitedLongEnough
                && (!DAT_MouseState.draggingStopped
                    || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER)
                && !BOOLEnum_00ed279c) {
                return;
            }
            // endSpeechStreamsAndResetLoopFlags, written out inline
            DAT_SoundSystemState.streamFlagsAndLoopCount[OpenSHC::Audio::MSS::enums::SND_STR_SPEECH_2] = 0;
            DAT_SoundSystemState.streamFlagsAndLoopCount[OpenSHC::Audio::MSS::enums::SND_STR_SPEECH_1] = 0;
            DAT_SoundSystemState.endSoundStream(OpenSHC::Audio::MSS::enums::SND_STR_SPEECH_1);
            DAT_SoundSystemState.endSoundStream(OpenSHC::Audio::MSS::enums::SND_STR_SPEECH_2);
            DAT_BinkControlState.stopAllBinkPlayback();
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER) {
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    if (!DAT_GameCore.isSkirmishTrail) {
                        if (!DAT_GameCore.skipStoreSKMasters) {
                            OpenSHC::Game::Skirmish::StoreGameIntoSKMasters(0);
                        }
                        OpenSHC::UI::MenuItems::SelectCrusade::MenuItemActionHandler_SelectCrusade_Main(2);
                        SEC_SkirmishLobbySetupStructure.restoreSkirmishLobbySetup();
                    }
                    // compared with TRUE, as the original does
                    if (DAT_GameCore.isSkirmishTrail == TRUE) {
                        if (!DAT_GameCore.skipStoreSKMasters) {
                            if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                                OpenSHC::Game::Skirmish::StoreGameIntoSKMasters(DAT_GameCore.extremeTrailProgress + 81);
                            } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_WARCHEST) {
                                OpenSHC::Game::Skirmish::StoreGameIntoSKMasters(
                                    DAT_GameCore.warchestTrailProgress + 51);
                            } else {
                                OpenSHC::Game::Skirmish::StoreGameIntoSKMasters(DAT_GameCore.skirmishTrailProgress + 1);
                            }
                        }
                        int progressBefore = DAT_GameCore.skirmishTrailProgress;
                        if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                            progressBefore = DAT_GameCore.extremeTrailProgress;
                        } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_WARCHEST) {
                            progressBefore = DAT_GameCore.warchestTrailProgress;
                        }
                        if (DAT_GameState.mapAndTime.playerIsAlive[DAT_GameSynchronyState.currentPlayerSlotID] != 0) {
                            int const months = DAT_GameState.mapAndTime.month + DAT_GameState.mapAndTime.year * 12;
                            if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                                if (months - DAT_GameCore.extremeTrailStartDateMonths < DAT_GameCore
                                            .extremeTrailMonthsTakenOrChicken[DAT_GameCore.extremeTrailProgress]
                                    || DAT_GameCore.extremeTrailMonthsTakenOrChicken[DAT_GameCore.extremeTrailProgress]
                                        < 0) {
                                    DAT_GameCore.extremeTrailMonthsTakenOrChicken[DAT_GameCore.extremeTrailProgress]
                                        = months - DAT_GameCore.extremeTrailStartDateMonths;
                                    DAT_GameCore.recomputeTrailMissionStartDates(3);
                                }
                            } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_WARCHEST) {
                                if (months - DAT_GameCore.warchestTrailStartDateMonths < DAT_GameCore
                                            .warchestTrailMonthsTakenOrChicken[DAT_GameCore.warchestTrailProgress]
                                    || DAT_GameCore
                                            .warchestTrailMonthsTakenOrChicken[DAT_GameCore.warchestTrailProgress]
                                        < 0) {
                                    DAT_GameCore.warchestTrailMonthsTakenOrChicken[DAT_GameCore.warchestTrailProgress]
                                        = months - DAT_GameCore.warchestTrailStartDateMonths;
                                    DAT_GameCore.recomputeTrailMissionStartDates(2);
                                }
                            } else {
                                if (months - DAT_GameCore.skirmishTrailStartDateMonths < DAT_GameCore
                                            .skirmishTrailMonthsTakenOrChicken[DAT_GameCore.skirmishTrailProgress]
                                    || DAT_GameCore
                                            .skirmishTrailMonthsTakenOrChicken[DAT_GameCore.skirmishTrailProgress]
                                        < 0) {
                                    DAT_GameCore.skirmishTrailMonthsTakenOrChicken[DAT_GameCore.skirmishTrailProgress]
                                        = months - DAT_GameCore.skirmishTrailStartDateMonths;
                                    DAT_GameCore.recomputeTrailMissionStartDates(1);
                                }
                            }
                        }
                        // each trail's step nested like this, as the original lays out the three trails
                        if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                            if (DAT_GameState.mapAndTime.playerIsAlive[DAT_GameSynchronyState.currentPlayerSlotID] != 0
                                && DAT_GameCore.extremeTrailProgress >= DAT_GameCore.furthestExtremeTrailMission) {
                                DAT_GameCore.furthestExtremeTrailMission = DAT_GameCore.extremeTrailProgress + 1;
                                if (DAT_GameCore.extremeTrailProgress < 19) {
                                    ++DAT_GameCore.extremeTrailProgress;
                                }
                            } else if (DAT_GameState.mapAndTime
                                           .playerIsAlive[DAT_GameSynchronyState.currentPlayerSlotID]
                                    != 0
                                && DAT_GameCore.extremeTrailProgress < 19) {
                                ++DAT_GameCore.extremeTrailProgress;
                            }
                            if (DAT_GameState.mapAndTime.playerIsAlive[DAT_GameSynchronyState.currentPlayerSlotID] != 0
                                && DAT_GameCore.extremeTrailProgress == 19
                                && progressBefore == DAT_GameCore.extremeTrailProgress) {
                                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_CRUSADE_ENDSCREEN, 0);
                            } else {
                                OpenSHC::UI::MenuItems::SelectCrusade::MenuItemActionHandler_SelectCrusade_Main(4);
                            }
                        } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_WARCHEST) {
                            if (DAT_GameState.mapAndTime.playerIsAlive[DAT_GameSynchronyState.currentPlayerSlotID] != 0
                                && DAT_GameCore.warchestTrailProgress >= DAT_GameCore.furthestWarchestTrailMission) {
                                DAT_GameCore.furthestWarchestTrailMission = DAT_GameCore.warchestTrailProgress + 1;
                                if (DAT_GameCore.warchestTrailProgress < 29) {
                                    ++DAT_GameCore.warchestTrailProgress;
                                }
                            } else if (DAT_GameState.mapAndTime
                                           .playerIsAlive[DAT_GameSynchronyState.currentPlayerSlotID]
                                    != 0
                                && DAT_GameCore.warchestTrailProgress < 29) {
                                ++DAT_GameCore.warchestTrailProgress;
                            }
                            if (DAT_GameState.mapAndTime.playerIsAlive[DAT_GameSynchronyState.currentPlayerSlotID] != 0
                                && DAT_GameCore.warchestTrailProgress == 29
                                && progressBefore == DAT_GameCore.warchestTrailProgress) {
                                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_CRUSADE_ENDSCREEN, 0);
                            } else {
                                OpenSHC::UI::MenuItems::SelectCrusade::MenuItemActionHandler_SelectCrusade_Main(3);
                            }
                        } else {
                            if (DAT_GameState.mapAndTime.playerIsAlive[DAT_GameSynchronyState.currentPlayerSlotID] != 0
                                && DAT_GameCore.skirmishTrailProgress >= DAT_GameCore.furthestSkirmishTrailMission) {
                                DAT_GameCore.furthestSkirmishTrailMission = DAT_GameCore.skirmishTrailProgress + 1;
                                if (DAT_GameCore.skirmishTrailProgress < 49) {
                                    ++DAT_GameCore.skirmishTrailProgress;
                                }
                            } else if (DAT_GameState.mapAndTime
                                           .playerIsAlive[DAT_GameSynchronyState.currentPlayerSlotID]
                                    != 0
                                && DAT_GameCore.skirmishTrailProgress < 49) {
                                ++DAT_GameCore.skirmishTrailProgress;
                            }
                            if (DAT_GameState.mapAndTime.playerIsAlive[DAT_GameSynchronyState.currentPlayerSlotID] != 0
                                && DAT_GameCore.skirmishTrailProgress == 49
                                && progressBefore == DAT_GameCore.skirmishTrailProgress) {
                                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_CRUSADE_ENDSCREEN, 0);
                            } else {
                                OpenSHC::UI::MenuItems::SelectCrusade::MenuItemActionHandler_SelectCrusade_Main(1);
                            }
                        }
                    }
                } else if (DAT_GameSynchronyState.currentGameMode
                    == OpenSHC::Game::GM_SKIRMISH_END_OF_GAME_SINGLE_PLAYER) {
                    DAT_GameSynchronyState.currentGameMode = OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER;
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_RANKING_GAMES, 0);
                } else {
                    DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 7;
                    OpenSHC::UI::MenuItems::OnlineVoteQuitAndQuitGame::
                        MenuItemActionHandler_General_ConfirmationDialogAnswer(22);
                    if (DAT_GameSynchronyState.isHost) {
                        SEC_SkirmishLobbySetupStructure.restoreSkirmishLobbySetup();
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_HOST_SHARE_LOBBY_STATE);
                    }
                }
            } else if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION) {
                DAT_GameCore.gameSuspended = 0;
                if (DAT_GameCore.missionNumber1to20 > DAT_GameCore.historicCampaignNumber * 5) {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_HISTORIC_CAMPAIGN_OUTRO, 0);
                } else {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_HISTORIC_MISSION_PICTURE, 0);
                }
            } else if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_ECONOMIC_CAMPAIGN_SH1) {
                DAT_GameCore.gameSuspended = 0;
                if (DAT_GameCore.missionNumber1to20 > 37) {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAIN_MENU, 0);
                } else {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_SCENARIO_DESCRIPTION, 0);
                }
            } else if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CUSTOM_MAP) {
                // a switch on the map type, as the original dispatches it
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
