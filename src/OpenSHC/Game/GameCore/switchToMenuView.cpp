#include "../GameCore.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/UI/Credits.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/Helpers.func.hpp"
#include "OpenSHC/UI/MenuHandlerState.func.hpp"
#include "OpenSHC/UI/Tutorial.func.hpp"

#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_CurrentMenuID_3.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/INT_00b95954.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADER 0x0046B340
    void GameCore::switchToMenuView(MenuViewType menuID, int delay)
    {
        if (menuID == 23) {
            menuID = UI::Enums::MVT_MAIN_MENU;
        }
        this->menuViewToSwitchTo = menuID;
        this->menuSwitchDelay = delay;
        this->menuRenderMoment = timeGetTime();

        switch (menuID) {
        case UI::Enums::MVT_MAP_EDITOR_LANDSCAPING:
            this->menuTabToSwitchTo = this->landscapingmenuMenuTabToSwitchTo;
            DAT_TileMapState.unknownBrushRelated = (int)DAT_TileMapState.editorActiveBrush >> 1;
            if (this->landscapingmenuMenuTabToSwitchTo.buildMenuTab != UI::Enums::BMTT_MENU_HIDDEN
                && this->activeMenuTab.buildMenuTab != UI::Enums::BMTT_MENU_HIDDEN) {
                DAT_TileMapState.currentMapperCommand = Map::M_MAPPER_NULL;
            }
            break;
        case UI::Enums::MVT_BUILD_MENU:
            this->menuTabToSwitchTo = this->buildmenuMenuTabToSwitchTo;
            DAT_SoundSystemState.setSection1079_28_4_(0);
            if (this->menuTabToSwitchTo.buildMenuTab == 48) {
                break;
            }
            if (DAT_GameCore.gameMode_2 == GM_CRUSADER_TUTORIAL) {
                OpenSHC::UI::Tutorial::SetTutorialBuildingActionState(11, Map::Buildings::BT_HOVEL);
            }
            if (UI::DisplayElements::GetIfDisplayElementStateNotZero(UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER)) {
                this->buildmenuMenuTabToSwitchTo.buildMenuTab = 48;
                this->menuTabToSwitchTo.buildMenuTab = 48;
            } else if (((DAT_GameCore.gameMode_2 == GM_BUILDERUnk || DAT_GameCore.gameMode_2 == GM_CRUSADER_TUTORIAL)
                           && DAT_GameSynchronyState.currentPlayerSlotID == 2)
                || (DAT_GameSynchronyState.currentPlayerSlotID == 1
                    && DAT_GameState.singlePlayerHasKeepAndGranaryCheck() == 0
                    && DAT_UnitsState.getArmySize(DAT_GameSynchronyState.currentPlayerSlotID) != 0)
                || (DAT_GameCore.gameMode_2 == GM_BUILDERUnk
                    && DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_SIEGE)
                || (DAT_GameCore.gameMode_2 == GM_SKIRMISH_AND_MULTIPLAYER
                    && DAT_GameSynchronyState.currentGameMode == GM_SKIRMISH_SINGLE_PLAYER
                    && DAT_GameSynchronyState.currentPlayerSlotID == 0)) {
                // all this is custom code for some single player modes
                if (this->buildmenuMenuTabToSwitchTo.buildMenuTab != UI::Enums::BMTT_MENU_HIDDEN
                    && this->buildmenuMenuTabToSwitchTo.buildMenuTab != UI::Enums::BMTT_SOLDIERS
                    && this->buildmenuMenuTabToSwitchTo.buildMenuTab != 62) {
                    this->buildmenuMenuTabToSwitchTo.buildMenuTab = 48;
                    this->menuTabToSwitchTo.buildMenuTab = 48;
                    DAT_SoundSystemState.setSection1079_28_4_(1);
                }
            } else {
                if (this->currentMenuViewType == UI::Enums::MVT_BUILD_MENU) {
                    if (this->buildmenuMenuTabToSwitchTo.buildMenuTab >= 10
                        && this->buildmenuMenuTabToSwitchTo.buildMenuTab <= 49 && this->activeMenuTab.buildMenuTab >= 10
                        && this->activeMenuTab.buildMenuTab <= 49) {
                        this->menuSwitchDelay = 150;
                        DAT_MenuHandlerState.startBuildMenuTransition(300);
                        if (this->buildmenuMenuTabToSwitchTo.buildMenuTab != 49
                            && this->buildmenuMenuTabToSwitchTo.buildMenuTab != UI::Enums::BMTT_CASTLE_KEEPS) {
                            if (DAT_GameState.singlePlayerHasKeepAndGranaryCheck() == 0) {
                                if (this->buildmenuMenuTabToSwitchTo.buildMenuTab != UI::Enums::BMTT_CASTLE_KEEPS) {
                                    this->buildmenuMenuTabToSwitchTo.buildMenuTab = UI::Enums::BMTT_CASTLE_KEEPS;
                                    this->menuTabToSwitchTo.buildMenuTab = UI::Enums::BMTT_CASTLE_KEEPS;
                                } else {
                                    this->menuSwitchDelay = 0;
                                    DAT_MenuHandlerState.isBuildMenuTransitioning_0x18 = FALSE;
                                }
                            } else if (DAT_GameState.singlePlayerHasKeepAndGranaryCheck() < 0) {
                                if (this->buildmenuMenuTabToSwitchTo.buildMenuTab != 49) {
                                    this->buildmenuMenuTabToSwitchTo.buildMenuTab = 49;
                                    this->menuTabToSwitchTo.buildMenuTab = 49;
                                } else {
                                    this->menuSwitchDelay = 0;
                                    DAT_MenuHandlerState.isBuildMenuTransitioning_0x18 = FALSE;
                                }
                            }
                        }
                        break;
                    }
                    if (this->buildmenuMenuTabToSwitchTo.buildMenuTab < 10
                        || this->buildmenuMenuTabToSwitchTo.buildMenuTab > 49) {
                        break;
                    }
                }
                if (this->buildmenuMenuTabToSwitchTo.buildMenuTab != 49
                    && this->buildmenuMenuTabToSwitchTo.buildMenuTab != UI::Enums::BMTT_CASTLE_KEEPS) {
                    if (DAT_GameState.singlePlayerHasKeepAndGranaryCheck() == 0) {
                        if (this->buildmenuMenuTabToSwitchTo.buildMenuTab != UI::Enums::BMTT_CASTLE_KEEPS) {
                            this->buildmenuMenuTabToSwitchTo.buildMenuTab = UI::Enums::BMTT_CASTLE_KEEPS;
                            this->menuTabToSwitchTo.buildMenuTab = UI::Enums::BMTT_CASTLE_KEEPS;
                        }
                    } else if (DAT_GameState.singlePlayerHasKeepAndGranaryCheck() < 0) {
                        if (this->buildmenuMenuTabToSwitchTo.buildMenuTab != 49) {
                            this->buildmenuMenuTabToSwitchTo.buildMenuTab = 49;
                            this->menuTabToSwitchTo.buildMenuTab = 49;
                        }
                    }
                }
            }
            break;
        case UI::Enums::MVT_BUILDING_AND_STATUS_MENU:
            this->menuTabToSwitchTo.tabType = this->buildingandstatusmenuMenuTabToSwitchTo;
            break;
        default:
            DAT_BinkControlState.stopBinkPlayback(0);
            DAT_BinkControlState.stopBinkPlayback(1);
            break;
        }

        if (menuID == this->currentMenuViewType) {
            return;
        }

        // handle sound
        switch (menuID) {
        case UI::Enums::MVT_MAP_EDITOR_LANDSCAPING:
        case UI::Enums::MVT_MAP_EDITOR_PROPERTIES:
            DAT_SoundSystemState.setupVolumeAndSoundID0xF0_100();
            return;
        case UI::Enums::MVT_BUILD_MENU:
            if (this->currentMenuViewType == UI::Enums::MVT_BUILDING_AND_STATUS_MENU
                || this->currentMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING
                || (this->currentMenuViewType == UI::Enums::MVT_SCENARIO_DESCRIPTION
                    && DAT_GameCore.gameSuspended != 0)) {
                return;
            }
            if (this->gameMode_2 == GM_CRUSADER_TUTORIAL) {
                if (DAT_SoundSystemState.currentSoundID_0x3278 == 9) {
                    return;
                }
                DAT_SoundSystemState.setSomeSoundTime();
                DAT_SoundSystemState.setupVolumeAndSoundIDWithMultiplier(DE::SHCDE::MUSIC_TUNE_TUTORIAL, 70);
                return;
            }
            DAT_SoundSystemState.setSomeSoundTime();
            DAT_SoundSystemState.lastMusicChangeTime = timeGetTime() >> 1;
            DAT_SoundSystemState.currentSoundID_0x3278 = -1;
            return;
        case UI::Enums::MVT_CRUSADE_MAP:
            if (this->currentMenuViewType == UI::Enums::MVT_SELECT_CRUSADE
                || this->currentMenuViewType == UI::Enums::MVT_CRUSADE_MISSION_INTRO
                || this->currentMenuViewType == UI::Enums::MVT_RANKING_GAMES) {
                return;
            }
            DAT_SoundSystemState.setSomeSoundTime();
            DAT_SoundSystemState.setupVolumeAndSoundIDWithMultiplier(DE::SHCDE::MUSIC_TUNE_INTRO, 100);
            return;
        case UI::Enums::MVT_RANKING_GAMES:
            if (this->currentMenuViewType == UI::Enums::MVT_LOBBY_MENU) {
                UI::Credits::SetActiveCreditsSequenceIndex(2);
                DAT_CurrentMenuID_3 = this->currentMenuViewType;
            }
            if (this->currentMenuViewType == UI::Enums::MVT_CRUSADE_MAP) {
                UI::Credits::SetActiveCreditsSequenceIndex(1);
                DAT_CurrentMenuID_3 = this->currentMenuViewType;
            }
            return;
        case UI::Enums::MVT_HISTORIC_MISSION_PICTURE:
            if (this->currentMenuViewType == UI::Enums::MVT_HISTORIC_CAMPAIGN_INTRO) {
                return;
            }
            if (this->currentMenuViewType == UI::Enums::MVT_MISSION_FINISHED_TRANSITION) {
                DAT_SoundSystemState.stopMusicPlayback();
                DAT_SoundSystemState.setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_NARR1);
                return;
            }
            if (DAT_GameCore.missionNumber1to20 == 1000) {
                if (DAT_SoundSystemState.sec_Section1055_0x3274 != 7) {
                    DAT_SoundSystemState.setSomeSoundTime();
                }
                DAT_SoundSystemState.setupVolumeAndSoundIDWithMultiplier(DE::SHCDE::MUSIC_TUNE_CHOIR, 100);
                return;
            }
            if (DAT_SoundSystemState.currentSoundID_0x3278 == 4 || DAT_GameCore.gameSuspended != 0
                || DAT_GameCore.currentlyInGameUnk_0xa4 == TRUE) {
                return;
            }
            DAT_SoundSystemState.setSomeSoundTime();
            DAT_SoundSystemState.setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_NARR1);
            return;
        case UI::Enums::MVT_HISTORIC_CAMPAIGN_INTRO:
            DAT_SoundSystemState.setSomeSoundTime();
            DAT_SoundSystemState.setupVolumeAndSoundID(
                (DE::SHCDE::eMusicIDs)(DAT_GameCore.historicCampaignNumber * 5 + DE::SHCDE::MUSIC_TUNE_WIN1));
            return;
        case UI::Enums::MVT_HISTORIC_CAMPAIGN_OUTRO:
            DAT_SoundSystemState.setSomeSoundTime();
            DAT_SoundSystemState.setupVolumeAndSoundID(
                (DE::SHCDE::eMusicIDs)(DAT_GameCore.historicCampaignNumber + 66));
            return;
        case UI::Enums::MVT_CREDITS:
            DAT_SoundSystemState.setSomeSoundTime();
            if (INT_00b95954 == 0) {
                DAT_SoundSystemState.setupVolumeAndSoundIDWithMultiplier((DE::SHCDE::eMusicIDs)15, 100);
            }
            if (INT_00b95954 == 1) {
                DAT_SoundSystemState.setupVolumeAndSoundIDWithMultiplier((DE::SHCDE::eMusicIDs)38, 100);
                DAT_SoundSystemState.markMusicChangePending();
            }
            return;
        case UI::Enums::MVT_MISSION_FINISHED_TRANSITION:
        case UI::Enums::MVT_GAME_LOSTUnk:
            if (this->currentMenuViewType == UI::Enums::MVT_RANKING_GAMES) {
                return;
            }
            DAT_SoundSystemState.setSomeSoundTime();
            DAT_SoundSystemState.setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_OFF);
            return;
        case UI::Enums::MVT_MP_CONNECTION:
        case UI::Enums::MVT_LOBBY_MENU:
        case UI::Enums::MVT_GAME_START_ENTER_NAME:
        case UI::Enums::MVT_MAIN_MENU:
        case UI::Enums::MVT_HISTORIC_CAMPAIGN_SELECT:
        case UI::Enums::MVT_UNUSED_ECONOMIC_GAMETYPE_SELECT:
        case UI::Enums::MVT_CUSTOM_SCENARIOS:
        case UI::Enums::MVT_UNUSED_SELECT_RANDOM_NUMBER_OF_ENEMIES:
            if (DAT_SoundSystemState.currentSoundID_0x3278 == 3 && DAT_SoundSystemState.musicFadeState == 0) {
                return;
            }
            DAT_SoundSystemState.setSomeSoundTime();
            DAT_SoundSystemState.setupVolumeAndSoundIDWithMultiplier(DE::SHCDE::MUSIC_TUNE_INTRO, 100);
            return;
        case UI::Enums::MVT_UNUSED_EXTREME_AD:
            DAT_SoundSystemState.endSoundStreamsUnk();
            DAT_SoundSystemState.setSomeSoundTime();
            DAT_SoundSystemState.setupVolumeAndSoundIDWithMultiplier(DE::SHCDE::MUSIC_TUNE_TUTORIAL, 50);
            return;
        case UI::Enums::MVT_CRUSADE_ENDSCREEN:
            DAT_SoundSystemState.setSomeSoundTime();
            DAT_SoundSystemState.setupVolumeAndSoundIDWithMultiplier(DE::SHCDE::MUSIC_TUNE_HAPPY2, 50);
            return;
        case UI::Enums::MVT_BUILDING_AND_STATUS_MENU:
        case UI::Enums::MVT_UNKNOWN_21:
        case UI::Enums::MVT_UNUSED_HELP_TEXT_EDITOR:
        case 23:
        case 24:
        case UI::Enums::MVT_UNKNOWN_26_CAMPAIGN_RELATEDUnk:
        case UI::Enums::MVT_UNKNOWN_27_CAMPAIGNUnk:
        case UI::Enums::MVT_SCENARIO_DESCRIPTION:
        case UI::Enums::MVT_NEW_MAP_MAPSIZE:
        case UI::Enums::MVT_UNUSED_CHOOSE_AVAILABLE_KEEPS:
        case UI::Enums::MVT_UNKNOWN_33:
        case UI::Enums::MVT_SINGLEPLAYER_MAP_CHOICE:
        case 36:
        case UI::Enums::MVT_UNUSED_CHOOSE_GAME_TYPE:
        case UI::Enums::MVT_HISTORIC_MISSION_SELECT:
        case UI::Enums::MVT_UNUSED_ECONOMIC_MISSION_SELECTUnk:
        case UI::Enums::MVT_INTRO_VIDEO:
        case UI::Enums::MVT_HISTORIC_MISSION_INTRO:
        case UI::Enums::MVT_SELECT_CRUSADE:
        case UI::Enums::MVT_CRUSADE_MISSION_INTRO:
        case UI::Enums::MVT_EDIT_SCENARIO:
            return;
        default:
            DAT_SoundSystemState.setSomeSoundTime();
            DAT_SoundSystemState.setupVolumeAndSoundIDWithMultiplier(DE::SHCDE::MUSIC_TUNE_INTRO, 100);
            return;
        }
    }

}
}
