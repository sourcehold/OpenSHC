#include "../BuildMenu.func.hpp"

#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00b960f0.hpp"
#ifdef OPENSHC_EXTREME
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_MenuModalComposition3.hpp"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#endif

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00431B40
        // FUNCTION: STRONGHOLDCRUSADER 0x00431A90
        void BuildMenu::MenuView_BuildMenu_Prepare()
        {
            DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_CHAT_MESSAGE);
            if (DAT_GameCore.activeMenuTab.tabType != OpenSHC::UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM
                && DAT_GameCore.activeMenuTab.tabType != OpenSHC::UI::Enums::BASMTT_SIEGETENT_SHIELD
                && DAT_GameCore.menuTabToSwitchTo.tabType != OpenSHC::UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM
                && DAT_GameCore.menuTabToSwitchTo.tabType != OpenSHC::UI::Enums::BASMTT_SIEGETENT_SHIELD) {
                DAT_TileMapState.unitSelectionMode = 0;
                DAT_UnitsState.unitCountOfSelection[DAT_GameSynchronyState.currentPlayerSlotID] = 0;
            }
            OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                OpenSHC::UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO, 0);
            DAT_WindowAndDirectDraw.pendingMenuRedraw = TRUE;
            if (DAT_MapPropertiesState.getEventIDForTimeUntilDefeatEventType() >= 0) {
                OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                    OpenSHC::UI::Enums::DEID_TIME_UNTIL_DEFEAT, 1);
            }
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                if (DAT_GameCore.mapU4Int0 != 0) {
                    OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                        OpenSHC::UI::Enums::DEID_KING_OF_THE_HILL_POINTS, 1);
                }
                // the original tests the game mode again after each call
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                    OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                        OpenSHC::UI::Enums::DEID_PLAYER_INFO_ON_HOVER, 1);
                    if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                        && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER
                        && DAT_GameState.mapAndTime.skirmishNoRushTicks != 0) {
                        OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                            OpenSHC::UI::Enums::DEID_NO_RUSH, 1);
                    }
                }
            }
            DAT_MouseState.waitCursorToggle = 0;
            INT_00b960f0 = 0;
#ifdef OPENSHC_EXTREME
            // Crusader Extreme shows the bar of its tactical powers in a skirmish, an Extreme trail and a multiplayer
            // game of the extreme mode, at the top right of the screen
            bool showPowerBar = true;
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL
                || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CUSTOM_MAP) {
                showPowerBar = false;
            }
            if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                || DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION) {
                    DAT_MenuModalComposition3.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                    goto powerBarDone;
                }
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER) {
                    if (DAT_GameCore.isSkirmishTrail != FALSE
                        && (DAT_GameCore.isSkirmishTrail != TRUE
                            || DAT_GameCore.currentTrailType != OpenSHC::Game::TT_EXTREME)) {
                        DAT_MenuModalComposition3.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                        goto powerBarDone;
                    }
                } else if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR) {
                hidePowerBar:
                    DAT_MenuModalComposition3.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                powerBarDone:
                    // Crusader Extreme leaves the hidden bar and the resolutions without a bar through one return
                    // (0x00431C68), apart from the returns of the bars; the barrier keeps it a block of its own
                    _ReadWriteBarrier();
                    return;
                }
            } else if (DAT_GameState.mapAndTime.skirmishExtremeMode == 0) {
                // Crusader Extreme shares the call of the editor's arm
                goto hidePowerBar;
            }
            if (!showPowerBar) {
                DAT_MenuModalComposition3.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                goto powerBarDone;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                DAT_MenuModalComposition3.setExtraActiveModalDialog(UI::Enums::MMT_TACTICAL_POWER_BAR, 745, 50);
                return;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x768) {
                DAT_MenuModalComposition3.setExtraActiveModalDialog(UI::Enums::MMT_TACTICAL_POWER_BAR, 969, 56);
                return;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x1200) {
                goto bar1545;
            }
            // two resolutions with the same place share the call of the second
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x1024) {
                goto bar1225;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x720) {
            bar1225:
                DAT_MenuModalComposition3.setExtraActiveModalDialog(UI::Enums::MMT_TACTICAL_POWER_BAR, 1225, 56);
                return;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1440x900) {
                DAT_MenuModalComposition3.setExtraActiveModalDialog(UI::Enums::MMT_TACTICAL_POWER_BAR, 1385, 56);
                return;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1080) {
                goto bar1865;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1200) {
            bar1865:
                DAT_MenuModalComposition3.setExtraActiveModalDialog(UI::Enums::MMT_TACTICAL_POWER_BAR, 1865, 56);
                return;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1440) {
                goto bar2505;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1600) {
            bar2505:
                DAT_MenuModalComposition3.setExtraActiveModalDialog(UI::Enums::MMT_TACTICAL_POWER_BAR, 2505, 56);
                return;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1366x768) {
                DAT_MenuModalComposition3.setExtraActiveModalDialog(UI::Enums::MMT_TACTICAL_POWER_BAR, 1311, 56);
                return;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1680x1050) {
                DAT_MenuModalComposition3.setExtraActiveModalDialog(UI::Enums::MMT_TACTICAL_POWER_BAR, 1625, 56);
                return;
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x900) {
            bar1545:
                DAT_MenuModalComposition3.setExtraActiveModalDialog(UI::Enums::MMT_TACTICAL_POWER_BAR, 1545, 56);
                return;
            }
            goto powerBarDone;
#endif
        }

    }
}
}
