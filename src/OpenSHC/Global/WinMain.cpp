#include "../Global.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/AI/AIVState.func.hpp"
#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Game/Skirmish.func.hpp"
#include "OpenSHC/IO.func.hpp"
#include "OpenSHC/IO/BitMapState.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/IO/SettingsFileState.func.hpp"
#include "OpenSHC/Input/ModifierKeyState.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/WindowAndDirectDraw.func.hpp"
#include "OpenSHC/UI/HoveredState.func.hpp"
#include "OpenSHC/UI/Menu.func.hpp"
#include "OpenSHC/UI/MenuHandlerState.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MenuItems/TacticalPowerBar.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuViews.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/UI/ScrollingHandler.func.hpp"
#include "OpenSHC/Util/Timing/Stopwatch.func.hpp"
#include "OpenSHC/DE/SHCDE/eMusicIDs.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuItemHandleState.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/UI/Menu.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_BitMapState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameLoopStopwatch.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_HoveredState.hpp"
#include "OpenSHC/Globals/DAT_MapDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition3.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_ModifierKeyState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderMiniMapOrBinkFlag.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_ScrollingHandler.hpp"
#include "OpenSHC/Globals/DAT_SettingsFileState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/FLAG_JokeAIMessageArray.hpp"
#include "OpenSHC/Globals/TIME_2.hpp"
#include "OpenSHC/Globals/TIME_ReceivedMessage_1.hpp"
#include "OpenSHC/Globals/TIME_ReceivedMessage_2.hpp"
#include "OpenSHC/Globals/TIME_Sum_1.hpp"

#ifdef OPENSHC_BENCHMARK
#include "OpenSHC/Benchmark/Benchmark.hpp"
#define BENCHMARK_NOTE(finished, next) OpenSHC::Benchmark::liveNote(finished, next)
#else
#define BENCHMARK_NOTE(finished, next)
#endif

namespace OpenSHC {

using OpenSHC::DE::SHCDE::eMusicIDs;
using OpenSHC::Game::GameMode;
using OpenSHC::Game::GameMode2;
using OpenSHC::Rendering::ScreenResolutionEnum;
using OpenSHC::UI::Menu;
using OpenSHC::UI::Enums::BuildingsAndStatusMenuTabType;
using OpenSHC::UI::Enums::MenuItemHandleState;
using OpenSHC::UI::Enums::MenuViewType;
using OpenSHC::WindowsHelper::Enums::BOOLEnum;

inline static void renderCurrentMenu(Menu* menu)
{
    menu->handleMenuItems(OpenSHC::UI::Enums::MIHS_PREPARE_AND_RENDER);
    menu->renderConstructionMenu();
}

// FUNCTION: STRONGHOLDCRUSADER 0x0057BE10
int __stdcall Global::WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    CHAR executablePath[260];

    GetModuleFileNameA(NULL, executablePath, 260);
    // Cut the executable name off, leaving the directory
    for (int separatorIndex = (int)(strlen(executablePath) - 1); separatorIndex >= 0; separatorIndex--) {
        if (executablePath[separatorIndex] == '\\') {
            executablePath[separatorIndex] = '\0';
            break;
        }
    }
#ifdef OPENSHC_EXTREME
    // Crusader Extreme runs in the directory of the executable, which the original only works out
    SetCurrentDirectoryA(executablePath);
#endif
    DAT_ResourceManager.loadConfigPathTxt();
    if (DAT_TextureRenderCoreObject.allocationFailure_0x0) {
        return -1;
    }

    void* singleInstanceMutex = CreateMutexA(NULL, 0, S_GLOBAL_FIREFLYSTRONGHOLDCRUSADER_005ABF6C);
    // Only go here if Crusader is already running
    if (singleInstanceMutex && (GetLastError() == 183)) {
        CloseHandle(singleInstanceMutex);
        MessageBoxA(NULL, S_STRONGHOLD_CRUSADER_IS_ALREADY_R_005ABF28, S_STRONGHOLD_CRUSADER_ERROR_005ABF50, 0);
        return -1;
    }

    DAT_TextManagerObject.loadCRTex();
    DAT_GameCore.directDrawStatus = OpenSHC::Global::DetectDXVersionByLoadingDDRAW();
    UINT timerResolution;
    BOOL timerResolutionSet = 0;
    TIMECAPS timerCaps;
    if (!timeGetDevCaps(&timerCaps, 8)) {
        timerResolutionSet = 1;
        timerResolution = min(max(timerCaps.wPeriodMin, 1), timerCaps.wPeriodMax);
        timeBeginPeriod(timerResolution);
    }
    DAT_SettingsFileState.readUserConfig();
    OpenSHC::Game::Skirmish::ReadSkMasters2();
    DAT_WindowAndDirectDraw.createCrusaderWindow(hInstance, S_CRUSADER_005A22B8, 101);
    DAT_MouseState.waitCursorToggle = 1;
    OpenSHC::UI::MenuItems::General::SetCursorDependingOnProgramState();
    DAT_WindowAndDirectDraw.setDisplayModeAndReinitializeDirectDraw(
        TRUE, (ScreenResolutionEnum)DAT_WindowAndDirectDraw.currentGameResolution);
    DAT_SoundSystemState.initMiles();
    DAT_BitMapState.loadFacesBMP();
    DAT_AIVState.setAvailableAIV();
    DAT_MouseState.loadAndSetCursor(104, 105, 114, 0, 0, 0, 0, 0);
    DAT_GameCore.canBeginMainLoop = 0;
    DAT_MenuHandlerState.initializeUI(DAT_RenderingDefinedData.MenuViewIDMenuMapping,
        (OpenSHC::UI::UC*)DAT_RenderingDefinedData.UCArray, (char*)S_STRONGHOLD_UC_005AB8E4);
    DAT_MenuHandlerState.setupBuildMenuState(17, 516);
    /*
      setup the load menu
     */

    DAT_MenuHandlerState.setupMenuForRendering(OpenSHC::UI::Enums::MVT_INTRO_LOGOS);
    DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
#ifdef OPENSHC_EXTREME
    DAT_TextureRenderCoreObject.loadGfxFile(S_FRONTEND_LOADING_EX_TGX_005ABF60);
#else
    DAT_TextureRenderCoreObject.loadGfxFile(S_FRONTEND_LOADING_TGX_005ABF10);
#endif
#ifdef OPENSHC_EXTREME
    DAT_AICState.loadExtremeTrailCsv();
#else
    // The Extreme trail's loader, which is empty in the original: the original passes the AICState as this to the
    // empty function
    ((void(__fastcall*)(OpenSHC::AI::AICState*))OpenSHC::Global::DoNothing)(&DAT_AICState);
#endif
    int mainMenuBorderHeight = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
    int mainMenuBorderWidth = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
    Menu* loadingMenu = DAT_MenuHandlerState.currentMenu;
    loadingMenu->yPosition = mainMenuBorderHeight;
    loadingMenu->xPosition = mainMenuBorderWidth;
    DAT_MenuHandlerState.y = mainMenuBorderHeight;
    DAT_MenuHandlerState.x = mainMenuBorderWidth;
    DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0,
        (DAT_WindowAndDirectDraw.resolutionX - DAT_TextureRenderCoreObject.loadedGfxArray[0].width) / 2,
        (DAT_WindowAndDirectDraw.resolutionY - DAT_TextureRenderCoreObject.loadedGfxArray[0].height) / 2);
    DAT_PencilRenderCore.drawBlendedBlackBox(DAT_MenuHandlerState.x + 231, DAT_MenuHandlerState.y + 566,
        DAT_MenuHandlerState.x + 569, DAT_MenuHandlerState.y + 584, 20);
    DAT_PencilRenderCore.drawBorderBox(DAT_MenuHandlerState.x + 231, DAT_MenuHandlerState.y + 566,
        DAT_MenuHandlerState.x + 569, DAT_MenuHandlerState.y + 584, COL_BLACK.shortValue);
    DAT_WindowAndDirectDraw.renderBltAndFlip(0);
    DAT_SoundSystemState.setupVolumeAndSoundID(OpenSHC::DE::SHCDE::MUSIC_TUNE_CHOIR2);
    DAT_SoundSystemState.playRandomAmbientMusic();
    DAT_TextureRenderCoreObject.loadGmFiles(DAT_MapDefinedData.GMNameArray[0]);
    DAT_TextManagerObject.setupFontSizeClassObjects();
    DAT_GameCore.missionNumber1to20 = 1000;
    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_INTRO_LOGOS, 0);
    DAT_GameSynchronyState.handleCommandLineArguments(lpCmdLine);
    DAT_SFXState.loadSFX(0);
    DAT_ResourceManager.loadMapHeaders(TRUE);
    if (!DAT_GameSynchronyState.useTCPIP) {
        DAT_TileMapState.setupAllMapSections();
    }
    DAT_TileMapState.mapSize = OpenSHC::Map::MC_MAP_XY_LIMIT;
    DAT_TileMapState.resetHeightAndMapBorders(400);
    DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
    DAT_PathFindingState.updatePathLinkageLayerForEachBuildingAtEachTile();
    DAT_PathFindingState.updateSeparateAreaTileMap(1);
    DAT_BuildingsState.updatePathLinkageLayerForAllBuildings();
    DAT_TileMapState.forceFullTileMapRedraw();
    DAT_MinimapViewState.setTileColorsDependingOnMapSize(0, 100);
    DAT_MinimapViewState.setMapPropertyDependingOnMapSize(0, 100);
    DAT_ViewportRenderState.setViewportBasedOnMapSize();
    TIME_Sum_1 = timeGetTime();
    TIME_2 = TIME_Sum_1;
    for (int messageIndex = 0; messageIndex < 17; messageIndex++) {
        FLAG_JokeAIMessageArray[messageIndex] = FALSE;
    }
    DAT_BuildingsState.initBuildingCosts();
    DAT_GameCore.canBeginMainLoop = 1;
    DAT_MouseState.waitCursorToggle = 0;
#ifdef OPENSHC_BENCHMARK
    OpenSHC::Benchmark::run();
#endif
    if (!DAT_WindowAndDirectDraw.postWindowCloseMessage) {
        for (;;) {
            /*
              game loop start
             */
            tagMSG windowMessage;
            if (PeekMessageA(&windowMessage, NULL, 0, 0, 0)) {
                if (!GetMessageA(&windowMessage, NULL, 0, 0))
                    break; // Break the game loop
                TranslateMessage(&windowMessage);
                DispatchMessageA(&windowMessage);
            } else {
                if ((!DAT_WindowAndDirectDraw.isNotProcessingInputEvents && DAT_WindowAndDirectDraw.gameFocused)
                    || (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                        && (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER))) {
                    OpenSHC::Global::PlayJokeVideoBasedOnCurrentTimeAndPlayTime();
                    DAT_AICState.sendAITauntResponse();
                    DAT_GameLoopStopwatch.start();
                    DAT_ModifierKeyState.updateCtrlShiftAltKeyStateMemory();
                    DAT_GameCore.processMenuViewSwitch();
                    DAT_SoundSystemState.playRandomAmbientMusic();
                    /*
                      receive commands when in multiplayer
                     */

                    DAT_GameSynchronyState.receiveAllTransmittedCommands();
                    if (!DAT_WindowAndDirectDraw.isNotProcessingInputEvents && DAT_WindowAndDirectDraw.gameFocused) {
                        DAT_MouseState.updateMouseStateBasedOnCursorAndTime();
                        OpenSHC::UI::MenuItems::General::SetCursorDependingOnProgramState();
                    }
                    DAT_GameCore.gameTicksLastLoop = DAT_GameCore.gameTicksThisLoop;
                    DAT_GameCore.gameTicksThisLoop = DAT_GameSynchronyState.determineGameTicksToPerform(
                        DAT_GameSynchronyState.currentPlayerSlotID);
                    DAT_GameSynchronyState.queueSynchronizedAutosaveProtocol();
                    DAT_GameCore.updateMenuRedrawCountdown();
                    BENCHMARK_NOTE(OpenSHC::Benchmark::PHASE_OTHER, OpenSHC::Benchmark::PHASE_TICK);
                    if (DAT_GameCore.gameTicksThisLoop) {
                        DAT_GameCore.timeBeforeRunningGameTicksThisLoop = timeGetTime();
                    }
                    for (DAT_GameCore.performedGameTicksThisLoop = 0;
                        (int)DAT_GameCore.performedGameTicksThisLoop < (int)DAT_GameCore.gameTicksThisLoop;
                        DAT_GameCore.performedGameTicksThisLoop++) {
                        DAT_GameSynchronyState.processWaitingCommands();
                        /*
                          game ticks are done here
                         */

                        DAT_GameState.processGameTick();
                        DAT_GameSynchronyState.receiveAllTransmittedCommands();
                        DAT_BinkControlState.processBinkFrames();
                        OpenSHC::UI::MenuItems::TacticalPowerBar::TacticalPowersFill();
                        if (DAT_GameSynchronyState.DAT_GameHalted) {
                            break;
                        }
                    }
                    if (DAT_GameCore.gameTicksThisLoop) {
                        DAT_GameCore.averageTimePerGameTick
                            = (timeGetTime() - DAT_GameCore.timeBeforeRunningGameTicksThisLoop)
                            / DAT_GameCore.gameTicksThisLoop;
                    }
                    BENCHMARK_NOTE(OpenSHC::Benchmark::PHASE_TICK, OpenSHC::Benchmark::PHASE_MAP);
                    if (DAT_GameCore.getAreWeInAInGameMenu()) {
                        DAT_GameSynchronyState.checkMultiplayerLaggingPlayers();
                    }
                    if (!DAT_WindowAndDirectDraw.isNotProcessingInputEvents && DAT_WindowAndDirectDraw.gameFocused) {
                        DAT_ScrollingHandler.handleScrolling();
                        DAT_MenuModalComposition2.update();
                        if (!DAT_MenuModalComposition2.capturesInput
                            && (DAT_MenuModalComposition3.update(), !DAT_MenuModalComposition3.capturesInput)) {
                            DAT_MenuModalComposition1.update();
                        }
                        if ((((!DAT_MenuModalComposition1.capturesInput && !DAT_MenuModalComposition2.capturesInput)
                                 && !DAT_MenuModalComposition3.capturesInput)
                                && !DAT_GameCore.isMenuFading)
                            || DAT_BinkControlState.playbackFinished[1]) {
                            DAT_MenuHandlerState.currentMenu->updateMenuButtons();
                        }
                        DAT_HoveredState.calculateHoveredTile();
                        if (DAT_GameCore.getAreWeInAInGameMenu()) {
                            if (((DAT_GameCore.activeMenuTab.tabType != OpenSHC::UI::Enums::BASMTT_SIEGETENT_SIEGETOWER)
                                    && (DAT_GameCore.activeMenuTab.tabType
                                        != OpenSHC::UI::Enums::BASMTT_SIEGETENT_SHIELD))
                                || (DAT_WindowAndDirectDraw.pendingBltMode = 2,
                                    DAT_GameCore.currentMenuViewType
                                        == OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU)) {
                                DAT_WindowAndDirectDraw.pendingBltMode = 1;
                            }
                            DAT_GameCore.isInGame = TRUE;
                            DAT_ViewportRenderState.renderMap();
                            BENCHMARK_NOTE(OpenSHC::Benchmark::PHASE_MAP, OpenSHC::Benchmark::PHASE_INTERFACE);
                            OpenSHC::UI::DisplayElements::RenderActiveDisplayElements();
                            DAT_ViewportRenderState.updateBuildingPreviewPosition(
                                DAT_MouseState.screenSpaceX, ((DAT_MouseState.screenSpaceY)));
                            DAT_MouseState.drawMouseBasedBox();
                            DAT_MouseState.renderPreviewAtMouseLocation();
                        }
                        DAT_BinkControlState.processBinkFrames();
                        DAT_GameCore.isMenuFading = 0;
                        if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL || DAT_GameCore.countdown
                            || DAT_UIDragDropDefinedData.MenuView_TriggerInitial
                            || !DAT_GameCore.getAreWeInAInGameMenu()
                            || DAT_MenuHandlerState.isBuildMenuTransitioning_0x18
                            || DAT_GameState.mapAndTime.weekChanged || DAT_GameCore.isInBuildingTab()) {
                            if (DAT_GameCore.getAreWeInAInGameMenu()) {
                                DAT_WindowAndDirectDraw.menuOverlayBltMode = 2;
                            }
                            DAT_BinkControlState.copyBinkToVideoBuffer(2);
                            OpenSHC::UI::MenuViews::RenderCurrentMenuView();
                            DAT_BinkControlState.copyBinkToVideoBuffer(1);
                            renderCurrentMenu(DAT_MenuHandlerState.currentMenu);
                        } else if (DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                            if (DAT_GameCore.activeMenuTab.tabType != OpenSHC::UI::Enums::BASMTT_SIEGETENT_SIEGETOWER) {
                                DAT_MinimapViewState.needsRedraw = 1;
                                DAT_MinimapViewState.renderMinimapLandscaping(
                                    DAT_MenuHandlerState.x + 664, ((DAT_MenuHandlerState.y + 464)), ((128)), ((128)));
                                DAT_WindowAndDirectDraw.menuOverlayBltMode = 4;
                            }
                        } else if (((DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILD_MENU)
                                       && (DAT_GameCore.activeMenuTab.tabType
                                           != OpenSHC::UI::Enums::BASMTT_SIEGETENT_SIEGETOWER)
                                       && (DAT_GameCore.activeMenuTab.tabType
                                           != OpenSHC::UI::Enums::BASMTT_SIEGETENT_SHIELD))
                            || DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU) {
                            if (!DAT_BinkControlState.binkObjPtrArray[0]
                                && (!DAT_BinkControlState.binkObjPtrArray[1] && !DAT_GameCore.isBinkVideoPlaying)) {
                                DAT_RenderMiniMapOrBinkFlag ^= TRUE;
                                if (DAT_RenderMiniMapOrBinkFlag) {
                                    DAT_MinimapViewState.needsRedraw = 1;
                                    DAT_MinimapViewState.renderMinimapMain();
                                    DAT_WindowAndDirectDraw.menuOverlayBltMode = 3;
                                }
                            } else {
                                DAT_BinkControlState.copyBinkToVideoBuffer(1);
                                DAT_WindowAndDirectDraw.menuOverlayBltMode = 3;
                                DAT_RenderMiniMapOrBinkFlag = FALSE;
                            }
                        }
                        DAT_MenuHandlerState.currentMenu->handleMenuItems(
                            OpenSHC::UI::Enums::MIHS_PREPARE_AND_RENDER_FOR_FLAG_0X800000);
                        /*
                          draw modal dialogs
                         */

                        DAT_MenuModalComposition1.renderMenuModal();
                        DAT_MenuModalComposition3.renderMenuModal();
                        DAT_MenuModalComposition2.renderMenuModal();
                        DAT_BinkControlState.copyBinkToVideoBuffer(0);
                        DAT_TextureRenderCoreObject.moveOverlappingMenuPartsToMapSurface();
                        BENCHMARK_NOTE(OpenSHC::Benchmark::PHASE_INTERFACE, OpenSHC::Benchmark::PHASE_OTHER);
                        DAT_SFXState.updateAudioFrame();
                        BENCHMARK_NOTE(OpenSHC::Benchmark::PHASE_OTHER, OpenSHC::Benchmark::PHASE_SHOW);
                        DAT_WindowAndDirectDraw.renderBltAndFlip(0);
                        BENCHMARK_NOTE(OpenSHC::Benchmark::PHASE_SHOW, OpenSHC::Benchmark::PHASE_OTHER);
                    }
                    DAT_GameLoopStopwatch.stop();
                    if (!DAT_GameCore.gamePausedLogical && !DAT_GameCore.isGameHaltingMenuOpen()
                        && DAT_GameCore.getAreWeInAInGameMenu()) {
                        if (TIME_ReceivedMessage_2) {
                            int pausedDuration = timeGetTime() - TIME_ReceivedMessage_2;
                            TIME_ReceivedMessage_2 = 0;
                            DAT_GameCore.timeSum_2 += pausedDuration;
                        }
                    } else if (!TIME_ReceivedMessage_2) {
                        TIME_ReceivedMessage_2 = timeGetTime();
                    }
                    if (TIME_ReceivedMessage_1) {
                        int unfocusedDuration = timeGetTime() - TIME_ReceivedMessage_1;
                        TIME_ReceivedMessage_1 = 0;
                        TIME_Sum_1 += unfocusedDuration;
                    }
                } else {
                    DAT_SFXState.updateAudioFrame();
                    DAT_GameSynchronyState.receiveAllTransmittedCommands();
                    WaitMessage();
                    if (!TIME_ReceivedMessage_1) {
                        TIME_ReceivedMessage_1 = timeGetTime();
                    }
                    if (!TIME_ReceivedMessage_2) {
                        TIME_ReceivedMessage_2 = timeGetTime();
                    }
                }
            }
            if (DAT_WindowAndDirectDraw.postWindowCloseMessage == 1) {
                PostMessageA(DAT_WindowAndDirectDraw.windowHandle, WM_CLOSE, 0, 0);
                DAT_WindowAndDirectDraw.postWindowCloseMessage = 0;
            }
        }
    }

    /*
      game loop end
     */

    if (timerResolutionSet == 1) {
        timeEndPeriod(timerResolution);
    }
    DAT_GameSynchronyState.disconnectDPlay();
    DAT_SettingsFileState.writeUserConfig();
    OpenSHC::Game::Skirmish::WriteSkMasters2();
    DAT_SoundSystemState.shutdownSoundSystem();
    DAT_WindowAndDirectDraw.finalizeDirectDrawShutdown();
    if (DAT_GameSynchronyState.openOnClose) {
        ShellExecuteA(
            NULL, S_OPEN_005ABEF4, DAT_GameSynchronyState.shellExecuteTarget, S__SVC_STRONGHOLDCE_005ABEFC, NULL, 1);
    }
    // _exit is declared noreturn, so there is no stack cleanup and no epilogue after the call
    OpenSHC::OS::_exit(0);
    __assume(0);
}

}
