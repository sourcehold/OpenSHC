/**
  HAND WRITTEN - not generated. Not in the original: only for builds with OPENSHC_BENCHMARK.

  path: 'OpenSHC/Benchmark/Benchmark.hpp'

  Plays matches between AI players as fast as possible, times every tick and a set of frames, and hashes the game state
  and the pictures, so that two builds can be compared in speed and in result. tools/benchmark/benchmark.py starts the
  game, chooses the matches and reads the output.

  include in: WinMain.cpp
*/

#pragma once

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/FilePackager.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/UI/Actions.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WallAndPitchState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

#include <stdarg.h>

namespace OpenSHC {
namespace Benchmark {

    // What the main thread is doing, for the sampler
    enum Phase {
        PHASE_NONE,
        PHASE_TICK,
        PHASE_MAP,
        PHASE_INTERFACE,
        PHASE_SHOW,
        PHASE_OTHER,
        PHASE_COUNT,
        PHASE_MAP_ZOOMED_OUT = PHASE_COUNT
    };

    static int const MAX_TICKS = 200000;
    static int const MAX_SAMPLES = 400000;
    static int const STACK_WORDS = 48; // possible return addresses kept per sample
    static int const STACK_DEPTH = 1024; // words of the stack that are searched for them
    static int const SOLDIERS_PER_TRIBE = 40;
    static int const MILLISECONDS_PER_TICK = 25;
    static int const MAX_LIVE = 200000;

    struct Sample {
        DWORD phase;
        DWORD address;
        DWORD stack[STACK_WORDS];
    };

    static char folder[400];
    static HANDLE logFile;
    static DWORD fakeTime;
    static bool isClockFake;
    static DWORD(WINAPI* realTimeGetTime)();
    static DWORD tickTimes[MAX_TICKS];
    static Sample* samples;
    static volatile LONG sampleCount;
    static volatile LONG phase;
    static volatile LONG isSampling;
    static HANDLE mainThread;
    static DWORD codeStart;
    static DWORD codeEnd;

    // the live part: the real main loop runs until liveEnd and notes the time of its phases
    static LONGLONG liveEnd;
    static LONGLONG liveMark;
    static DWORD* liveRows; // per round of the loop: ticks, the time of each phase, the game time
    static int liveCount;
    static DWORD liveRow[PHASE_COUNT + 1];

    static LONGLONG clockNow()
    {
        LARGE_INTEGER value;
        QueryPerformanceCounter(&value);
        return value.QuadPart;
    }

    static void say(char const* format, ...)
    {
        char text[1100];
        va_list list;
        va_start(list, format);
        int const length = wvsprintfA(text, format, list);
        va_end(list);
        DWORD written;
        WriteFile(logFile, text, length, &written, NULL);
    }

    static HANDLE createFile(int match, char const* name)
    {
        char path[500];
        wsprintfA(path, "%s\\%d.%s", folder, match, name);
        return CreateFileA(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
    }

    static void save(int match, char const* name, void const* data, int size)
    {
        HANDLE const file = createFile(match, name);
        DWORD written;
        WriteFile(file, data, size, &written, NULL);
        CloseHandle(file);
    }

    static DWORD WINAPI benchmarkTimeGetTime() { return isClockFake ? fakeTime : realTimeGetTime(); }

    // The simulation asks timeGetTime for its rarer sounds, and the renderer for its animations. The game calls it
    // through the import table, so one entry there puts all of it on the benchmark's clock.
    static void replaceClock()
    {
        byte* const base = (byte*)GetModuleHandleA(NULL);
        IMAGE_NT_HEADERS const* const headers = (IMAGE_NT_HEADERS*)(base + ((IMAGE_DOS_HEADER*)base)->e_lfanew);
        codeStart = (DWORD)base + headers->OptionalHeader.BaseOfCode;
        codeEnd = codeStart + headers->OptionalHeader.SizeOfCode;
        void* const wanted = (void*)GetProcAddress(GetModuleHandleA("winmm.dll"), "timeGetTime");
        IMAGE_DATA_DIRECTORY const& table = headers->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
        for (IMAGE_IMPORT_DESCRIPTOR* dll = (IMAGE_IMPORT_DESCRIPTOR*)(base + table.VirtualAddress); dll->Name != 0;
            ++dll) {
            for (void** entry = (void**)(base + dll->FirstThunk); *entry != NULL; ++entry) {
                if (*entry == wanted) {
                    DWORD protection;
                    VirtualProtect(entry, sizeof(*entry), PAGE_READWRITE, &protection);
                    realTimeGetTime = (DWORD(WINAPI*)())wanted;
                    *entry = (void*)benchmarkTimeGetTime;
                    VirtualProtect(entry, sizeof(*entry), protection, &protection);
                    return;
                }
            }
        }
        say("error: timeGetTime is not imported\r\n");
    }

    // Stops the main thread about once a millisecond and notes where it is. The callers are guessed from the stack:
    // every word that points into the code is kept, and benchmark.py drops those that do not follow a call.
    static DWORD WINAPI sampler(void*)
    {
        for (;;) {
            Sleep(1);
            if (!isSampling || sampleCount >= MAX_SAMPLES || phase == PHASE_NONE) {
                continue;
            }
            CONTEXT context;
            context.ContextFlags = CONTEXT_CONTROL;
            SuspendThread(mainThread);
            if (GetThreadContext(mainThread, &context)) {
                Sample& sample = samples[sampleCount];
                sample.phase = phase;
                sample.address = context.Eip;
                DWORD const* const stack = (DWORD const*)context.Esp;
                MEMORY_BASIC_INFORMATION region;
                VirtualQuery(stack, &region, sizeof(region));
                DWORD const* const top = (DWORD const*)((byte*)region.BaseAddress + region.RegionSize);
                int found = 0;
                for (int i = 0; i < STACK_DEPTH && stack + i < top && found < STACK_WORDS; ++i) {
                    if (stack[i] >= codeStart && stack[i] < codeEnd) {
                        sample.stack[found++] = stack[i];
                    }
                }
                while (found < STACK_WORDS) {
                    sample.stack[found++] = 0;
                }
                ++sampleCount;
            }
            ResumeThread(mainThread);
        }
    }

    static DWORD hashOf(DWORD hash, void const* data, int size)
    {
        DWORD const* const words = (DWORD const*)data;
        for (int i = 0; i < size / 4; ++i) {
            hash = (hash ^ words[i]) * 0x01000193;
            hash ^= hash >> 15;
        }
        return hash;
    }

    // One hash per part of the game state. Left out of the map: the two layers with the marks of path searches, and the
    // pointers at the end, which depend on the build.
    static void writeState(HANDLE file, int tick)
    {
        Map::TileMapState& map = DAT_TileMapState;
        byte const* const afterMarks = (byte const*)(map.WalkLayer + countof(map.WalkLayer));
        DWORD mapHash = hashOf(1, &map, (byte const*)map.CertainPathLayer - (byte const*)&map);
        mapHash = hashOf(mapHash, afterMarks, (byte const*)&map.ptr_LogicLayer - afterMarks);
        DWORD const values[] = { hashOf(1, &DAT_UnitsState, sizeof(DAT_UnitsState)),
            hashOf(1, &DAT_BuildingsState, sizeof(DAT_BuildingsState)),
            hashOf(1, &DAT_EntityState, sizeof(DAT_EntityState)),
            hashOf(1, &DAT_LandscapeState, sizeof(DAT_LandscapeState)),
            hashOf(1, &DAT_TribesState, sizeof(DAT_TribesState)), mapHash,
            hashOf(1, &DAT_GameState, sizeof(DAT_GameState)), hashOf(1, &DAT_AICState, sizeof(DAT_AICState)),
            hashOf(1, &DAT_AIVState, sizeof(DAT_AIVState)),
            hashOf(1, &DAT_WallAndPitchState, sizeof(DAT_WallAndPitchState)),
            hashOf(1, &DAT_TroopValueState, sizeof(DAT_TroopValueState)), hashOf(1, &SEC_RNG, sizeof(SEC_RNG)) };
        char text[300];
        int length = wsprintfA(text, "%d", tick);
        for (int i = 0; i < countof(values); ++i) {
            length += wsprintfA(text + length, " %08x", values[i]);
        }
        length += wsprintfA(text + length, "\r\n");
        DWORD written;
        WriteFile(file, text, length, &written, NULL);
    }

    static int livingUnits()
    {
        int count = 0;
        for (int i = 1; i < countof(DAT_UnitsState.units); ++i) {
            if (DAT_UnitsState.units[i].logicalState != 0) {
                ++count;
            }
        }
        return count;
    }

    static void runTick(int index)
    {
        fakeTime += MILLISECONDS_PER_TICK;
        DAT_GameCore.currentMenuViewType = UI::Enums::MVT_BUILD_MENU;
        DAT_GameCore.gamePausedLogical = 0;
        phase = PHASE_TICK;
        LONGLONG const start = clockNow();
        DAT_GameState.processGameTick();
        tickTimes[index] = (DWORD)(clockNow() - start);
        phase = PHASE_NONE;
    }

    // Draws the map, the overlays and the minimap three times from one camera position; the times and the hash of the
    // picture go to the file.
    static void drawView(HANDLE file, int tick, int view, int x, int y, int zoom)
    {
        DAT_ViewportRenderState.resetupViewport(zoom);
        DAT_ViewportRenderState.focusOnTile(DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x);
        for (int repeat = 0; repeat < 3; ++repeat) {
            phase = zoom ? PHASE_MAP_ZOOMED_OUT : PHASE_MAP;
            LONGLONG const start = clockNow();
            DAT_ViewportRenderState.renderMap();
            LONGLONG const mapDone = clockNow();
            phase = PHASE_INTERFACE;
            UI::DisplayElements::RenderActiveDisplayElements();
            DAT_MinimapViewState.needsRedraw = 1;
            DAT_MinimapViewState.renderMinimapMain();
            LONGLONG const end = clockNow();
            phase = PHASE_NONE;
            Rendering::ViewportState const& viewport = DAT_ViewportRenderState.viewportState;
            DWORD hash = 1;
            for (int row = 0; row < DAT_WindowAndDirectDraw.resolutionY - 128; ++row) {
                hash = hashOf(hash,
                    DAT_WindowAndDirectDraw.surfacePointer_mapGame + (row + viewport.currentCameraOffsetY) * 4056
                        + viewport.currentCameraOffsetX,
                    DAT_WindowAndDirectDraw.resolutionX * 2);
            }
            // of the menu only the minimap, as the rest was drawn while the game was loading
            DWORD menuHash = 1;
            for (int row = 0; row < 126; ++row) {
                menuHash = hashOf(menuHash,
                    (byte const*)DAT_WindowAndDirectDraw.surfacePointer_screenMenu
                        + (DAT_MenuHandlerState.y + 465 + row) * DAT_WindowAndDirectDraw.byteSizeOfOneHorizontalLine
                        + (DAT_MenuHandlerState.x + 571) * 2,
                    126 * 2);
            }
            char text[200];
            int const length = wsprintfA(text, "%d %d %d %d %d %08x %08x %d %d %d\r\n", tick, view, repeat,
                (int)(mapDone - start), (int)(end - mapDone), hash, menuHash, viewport.mouseRayUnitID,
                viewport.mouseRayBuildingID, viewport.mouseRayEntityID);
            DWORD written;
            WriteFile(file, text, length, &written, NULL);
        }
    }

    // Three castles and the middle of the map; every castle at both zoom levels
    static void drawFrames(HANDLE file, int tick)
    {
        // the white caps on the sea are placed with rand, which the sound uses as well, depending on the real time
        OS::_srand(tick);
        memset(DAT_ViewportRenderState.landscapeAnimationRandomTileArray, 0,
            sizeof(DAT_ViewportRenderState.landscapeAnimationRandomTileArray));
        int view = 0;
        for (int player = 1; player <= 8; player += 3) {
            int const lord = DAT_GameState.playerDataArray[player].lordID;
            int const x = lord != 0 ? DAT_UnitsState.units[lord].x : 200;
            int const y = lord != 0 ? DAT_UnitsState.units[lord].y : 200;
            drawView(file, tick, view++, x, y, 0);
            drawView(file, tick, view++, x, y, 1);
        }
        drawView(file, tick, view, 200, 200, 1);
    }

    // Puts soldiers around every lord and sends all of them to the reachable place nearest to the middle of the map.
    static void startBattle(int soldiersPerPlayer)
    {
        static int tiles[countof(DAT_TileMapState.WalkLayer)];
        int goalX = -1;
        int goalY = -1;
        for (int player = 1; player <= 8; ++player) {
            int const lord = DAT_GameState.playerDataArray[player].lordID;
            if (lord == 0) {
                continue;
            }
            DAT_PathFindingState.findLinkageBasedPathOrWalkRadius(
                DAT_UnitsState.units[lord].x, DAT_UnitsState.units[lord].y, -1, -1, countof(tiles), FALSE);
            int const count = DAT_PathFindingState.searchQueue.writeIndex;
            int nearest = 1000000;
            for (int i = 0; i < count; ++i) {
                tiles[i] = DAT_PathFindingState.searchQueue.tilesQueue[i];
                int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tiles[i]];
                int const x = tiles[i] - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
                int const distance = (x - 200) * (x - 200) + (y - 200) * (y - 200);
                if (player == 1 && distance < nearest) {
                    nearest = distance;
                    goalX = x;
                    goalY = y;
                }
            }
            int tribe = 0;
            for (int i = 0; i < soldiersPerPlayer && count > 0; ++i) {
                if (i % SOLDIERS_PER_TRIBE == 0) {
                    if (tribe != 0) {
                        DAT_TribesState.giveTribeMoveInstruction(
                            tribe, goalX, goalY, 0, 0, Map::Units::Instructions::UMSE_0);
                    }
                    tribe = DAT_TribesState.createTribeForPlayer(player);
                }
                int const tile = tiles[min(200 + i * 2, count - 1)];
                int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                int const x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
                int const unit = DAT_UnitsState.spawnUnit(player, player, x * 8 + 4, y * 8 + 4,
                    DAT_TileMapState.HeightLayer[tile], i % 2 != 0 ? Map::Units::UT_E_ARCHER : Map::Units::UT_E_SWORD);
                if (unit != 0) {
                    DAT_TribesState.addUnitToTribe(unit, tribe);
                }
            }
            if (tribe != 0) {
                DAT_TribesState.giveTribeMoveInstruction(tribe, goalX, goalY, 0, 0, Map::Units::Instructions::UMSE_0);
            }
        }
        say("battle at %d,%d: %d units\r\n", goalX, goalY, livingUnits());
    }

    static void launch(char const* mapName, int players)
    {
        fakeTime = 1000000;
        SEC_RNG.seed = 12345;
        // what still holds the real time of the start
        DAT_UnitsState.creationTime = fakeTime;
        DAT_BuildingsState.field_0x18e080 = fakeTime;
        DAT_EntityState.classConstructionTime = fakeTime;
        DAT_LandscapeState.creationTime = fakeTime;
        DAT_TribesState.constructorTime = fakeTime;
        DAT_TileMapState.lastTime = fakeTime;
        DAT_TileMapState.cursorAnimationTime = fakeTime;
        DAT_ViewportRenderState.animationFrame16PreviousTime = fakeTime;
        DAT_ViewportRenderState.animationFrame32PreviousTime = fakeTime;
        DAT_ViewportRenderState.animationFrame36PreviousTime = fakeTime;
        DAT_ViewportRenderState.slowAnimationPreviousTime = fakeTime;
        DAT_GameSynchronyState.currentPlayerSlotID = 1;
        DAT_GameSynchronyState.isHost = TRUE;
        for (int i = 0; i < 9; ++i) {
            DAT_GameSynchronyState.currentPlayerFullIDArray[i] = -1;
            *(int*)&DAT_GameSynchronyState.currentAIArray[i] = i >= 1 && i <= players ? i : 0;
            DAT_GameSynchronyState.DAT_PlayerGroupArray[i] = 0;
        }
        for (int i = 0; i < 8; ++i) {
            DAT_GameSynchronyState.playerPositionsArray[i] = i < players ? i : -10;
        }
        DAT_GameSynchronyState.skirmishGameIntensityType = 1;
        DAT_GameSynchronyState.skirmishTechLevel = 3;
        DAT_GameSynchronyState.skirmishDefaultPopularity = 100;
        DAT_GameSynchronyState.currentGameMode = Game::GM_SKIRMISH_SINGLE_PLAYER;
        lstrcpyA(DAT_GameSynchronyState.mapName, mapName);
        char file[300];
        wsprintfA(file, "%s.map", mapName);
        DAT_ResourceManager.resolveResourceFileName(IO::FRT_MAPS, file);
        FilePackagerObj.readMapHeader(TRUE);
        UI::Actions::LaunchSkirmishGame(NULL);
        DAT_GameCore.isTimeHalted = FALSE;
    }

    // Plays the matches of list.txt, one per line: ticks, players, soldiers per player for the battle, its tick, ticks
    // between two state hashes, seconds in the real main loop afterwards, whether to sample, and the map's name. Only
    // returns when the main loop is to go on with the match.
    static void run()
    {
        if (GetEnvironmentVariableA("OPENSHC_BENCHMARK", folder, sizeof(folder)) == 0) {
            return;
        }
        char path[500];
        wsprintfA(path, "%s\\log.txt", folder);
        logFile = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, 0, NULL);
        wsprintfA(path, "%s\\list.txt", folder);
        static char list[20000];
        HANDLE const listFile = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
        DWORD size = 0;
        ReadFile(listFile, list, sizeof(list) - 1, &size, NULL);
        CloseHandle(listFile);

        replaceClock();
        LARGE_INTEGER frequency;
        QueryPerformanceFrequency(&frequency);
        say("frequency %d resolution %d x %d\r\n", (int)frequency.QuadPart, DAT_WindowAndDirectDraw.resolutionX,
            DAT_WindowAndDirectDraw.resolutionY);
        samples = (Sample*)VirtualAlloc(NULL, MAX_SAMPLES * sizeof(Sample), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
        DuplicateHandle(
            GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &mainThread, 0, FALSE, DUPLICATE_SAME_ACCESS);
        SetThreadPriority(CreateThread(NULL, 0, sampler, NULL, 0, NULL), THREAD_PRIORITY_TIME_CRITICAL);
        SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);

        int match = 0;
        for (char* line = strtok(list, "\r\n"); line != NULL; line = strtok(NULL, "\r\n"), ++match) {
            int values[7];
            char* rest = line;
            for (int i = 0; i < countof(values); ++i) {
                values[i] = strtol(rest, &rest, 10);
            }
            int const ticks = min(values[0], MAX_TICKS);
            int const interval = values[4];
            isClockFake = true;
            launch(rest + 1, values[1]);
            DAT_MouseState.screenSpaceX = DAT_WindowAndDirectDraw.resolutionX / 2;
            DAT_MouseState.screenSpaceY = DAT_WindowAndDirectDraw.resolutionY / 3;
            sampleCount = 0;
            isSampling = values[6];
            HANDLE const stateFile = createFile(match, "state.txt");
            HANDLE const frameFile = createFile(match, "frames.txt");
            for (int tick = 0; tick < ticks; ++tick) {
                // the orders plan the paths of all soldiers at once, so they count as part of the tick
                LONGLONG const start = clockNow();
                if (tick == values[3] && values[2] != 0) {
                    phase = PHASE_TICK;
                    startBattle(values[2]);
                }
                DWORD const orders = (DWORD)(clockNow() - start);
                runTick(tick);
                tickTimes[tick] += orders;
                if (interval != 0 && (tick + 1) % interval == 0) {
                    writeState(stateFile, tick + 1);
                    if ((tick + 1) % (interval * 10) == 0) {
                        drawFrames(frameFile, tick + 1);
                    }
                }
            }
            isSampling = FALSE;
            save(match, "map.bin", &DAT_TileMapState, sizeof(DAT_TileMapState));
            CloseHandle(stateFile);
            CloseHandle(frameFile);
            save(match, "ticks.bin", tickTimes, ticks * sizeof(tickTimes[0]));
            save(match, "samples.bin", samples, sampleCount * sizeof(Sample));
            say("match %d: %d ticks, %d units, %d samples\r\n", match, ticks, livingUnits(), sampleCount);
            if (values[5] != 0) {
                sampleCount = 0;
                isSampling = values[6];
                isClockFake = false;
                liveRows
                    = (DWORD*)VirtualAlloc(NULL, MAX_LIVE * sizeof(liveRow), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
                liveMark = clockNow();
                liveEnd = liveMark + values[5] * frequency.QuadPart;
                SetPriorityClass(GetCurrentProcess(), NORMAL_PRIORITY_CLASS);
                return;
            }
        }
        say("done\r\n");
        ExitProcess(0);
    }

    // Called in the real main loop where a phase ends; the time since the last call belongs to that phase.
    static void liveNote(Phase finished, Phase next)
    {
        if (liveRows == NULL) {
            return;
        }
        LONGLONG const now = clockNow();
        liveRow[finished] += (DWORD)(now - liveMark);
        liveMark = now;
        phase = next;
        if (finished != PHASE_SHOW) {
            return;
        }
        liveRow[PHASE_NONE] = DAT_GameCore.gameTicksThisLoop;
        liveRow[PHASE_COUNT] = DAT_GameCore.mapTimeInTicks;
        if (liveCount < MAX_LIVE) {
            memcpy(liveRows + liveCount * countof(liveRow), liveRow, sizeof(liveRow));
            ++liveCount;
        }
        memset(liveRow, 0, sizeof(liveRow));
        if (now >= liveEnd) {
            isSampling = FALSE;
            FILETIME created, exited, kernel, user;
            GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user);
            save(99, "live.bin", liveRows, liveCount * sizeof(liveRow));
            save(99, "samples.bin", samples, sampleCount * sizeof(Sample));
            say("live: %d rounds, foreground %d, %d ms of processor time since the start\r\ndone\r\n", liveCount,
                GetForegroundWindow() == DAT_WindowAndDirectDraw.windowHandle,
                (kernel.dwLowDateTime + user.dwLowDateTime) / 10000);
            ExitProcess(0);
        }
    }

}
}
