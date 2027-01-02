/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/GameCore.hpp'
*/

#pragma once

#include "OpenSHC/Game/GameMode2Int.hpp"
#include "OpenSHC/Game/ScenarioProgress.hpp"
#include "OpenSHC/Game/TrailTypeInt.hpp"
#include "OpenSHC/Map/MapLockStateInt.hpp"
#include "OpenSHC/Map/Navigation/Algorithms/XYPair.hpp"
#include "OpenSHC/Rendering/Enums/DirectDrawStatusInt.hpp"
#include "OpenSHC/UI/ActiveMenuTab.hpp"
#include "OpenSHC/UI/Enums/BuildMenuTabTypeInt.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/UI/Enums/MenuViewTypeInt.hpp"
#include "OpenSHC/UI/MenuItemActionHandler.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"

namespace OpenSHC {
namespace Game {

    using OpenSHC::Game::GameMode2Int;
    using OpenSHC::Game::ScenarioProgress;
    using OpenSHC::Game::TrailTypeInt;
    using OpenSHC::Map::MapLockStateInt;
    using OpenSHC::Map::Navigation::Algorithms::XYPair;
    using OpenSHC::Rendering::Enums::DirectDrawStatusInt;
    using OpenSHC::UI::ActiveMenuTab;
    using OpenSHC::UI::MenuItemActionHandler;
    using OpenSHC::UI::Enums::BuildMenuTabTypeInt;
    using OpenSHC::UI::Enums::MenuViewType;
    using OpenSHC::UI::Enums::MenuViewTypeInt;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)

    // SIZE: 0x00002380
    class GameCore {
    public:
        DirectDrawStatusInt directDrawStatus; // 0x00000000 length: 4
        int menuSwitchDelay; // 0x00000004 length: 4
        dword menuRenderMoment; // 0x00000008 length: 4
        MenuViewTypeInt currentMenuViewType; // 0x0000000C length: 4
        ActiveMenuTab activeMenuTab; // 0x00000010 length: 4
        dword activeMenuOptionValue; // 0x00000014 length: 4
        MenuViewTypeInt menuViewToSwitchTo; // 0x00000018 length: 4
        ActiveMenuTab menuTabToSwitchTo; // 0x0000001C length: 4
        dword field_0x20; // 0x00000020 length: 4
        ActiveMenuTab buildmenuMenuTabToSwitchTo; // 0x00000024 length: 4
        dword buildingandstatusmenuMenuTabToSwitchTo; // 0x00000028 length: 4
        ActiveMenuTab landscapingmenuMenuTabToSwitchTo; // 0x0000002C length: 4
        dword buildMenuReturnTabType; // 0x00000030 length: 4
        ActiveMenuTab secondaryActiveMenuTabToSwitchTo; // 0x00000034 length: 4
        BuildMenuTabTypeInt tabTypeSiegeSubset; // 0x00000038 length: 4
        int historicCampaignNumber; // 0x0000003C length: 4
        int missionNumber1to20; // 0x00000040 length: 4
        ScenarioProgress scenarioProgress; // 0x00000044 length: 16
        int furthestMission; // 0x00000054 length: 4
        BOOLEnum unlockAllHistoricalCampaigns; // 0x00000058 length: 4
        dword unused1; // 0x0000005C length: 4
        dword section1066; // 0x00000060 length: 4
        dword gameSuspended; // 0x00000064 length: 4
        GameMode2Int gameMode_2; // 0x00000068 length: 4
        int isTestingEditorMap; // 0x0000006C length: 4
        dword specialMultiplayerState; // 0x00000070 length: 4
        dword isMissionSelectedFromMenu; // 0x00000074 length: 4
        int mapU4Int1; // 0x00000078 length: 4
        int mapU4Int1_2; // 0x0000007C length: 4
        int viewedKeepIndex; // 0x00000080 length: 4
        int battleLevel; // 0x00000084 length: 4
        dword battleIntensityAccumulator; // 0x00000088 length: 4
        int lastBattleLevelUpdateTick; // 0x0000008C length: 4
        dword jesterSelectCount; // 0x00000090 length: 4
        int battleLevel2; // 0x00000094 length: 4
        uint mapTimeInTicks; // 0x00000098 length: 4
        dword section1127; // 0x0000009C length: 4
        dword mapTimeInTicksAtLoad; // 0x000000A0 length: 4
        BOOLEnum isInGame; // 0x000000A4 length: 4
        int gameSpeedMultiplicator; // 0x000000A8 length: 4
        dword performedGameTicksThisLoop; // 0x000000AC length: 4
        dword gameTicksThisLoop; // 0x000000B0 length: 4
        dword gameTicksLastLoop; // 0x000000B4 length: 4
        int averageTimePerGameTick; // 0x000000B8 length: 4
        dword timeBeforeRunningGameTicksThisLoop; // 0x000000BC length: 4
        int countdown; // 0x000000C0 length: 4
        int uniqueGameObjectTracker; // 0x000000C4 length: 4
        int gameSpeedLevel; // 0x000000C8 length: 4
        dword settingBubbleHelp; // 0x000000CC length: 4
        BOOLEnum isTimeHalted; // 0x000000D0 length: 4
        dword section1076; // 0x000000D4 length: 4
        dword isTimeHalted2; // 0x000000D8 length: 4
        dword field_0xdc; // 0x000000DC length: 4
        int missionDifficulty; // 0x000000E0 length: 4
        int missionDifficulty2; // 0x000000E4 length: 4
        int missionDifficulty_2; // 0x000000E8 length: 4
        int missionDifficulty_3; // 0x000000EC length: 4
        int missionDifficulty_1; // 0x000000F0 length: 4
        int missionDifficulty_0; // 0x000000F4 length: 4
        dword field_0xf8; // 0x000000F8 length: 4
        BOOLEnum solitaryAllBuildingsAreFree; // 0x000000FC length: 4
        int lastMarketMenuTabType; // 0x00000100 length: 4
        dword field_0x104; // 0x00000104 length: 4
        dword showMissingWorkerIcons; // 0x00000108 length: 4
        dword forceCurrentPlayerWin; // 0x0000010C length: 4
        dword jokeChickenSpam; // 0x00000110 length: 4
        int showTextMessageInsteadOfEdit; // 0x00000114 length: 4
        BOOLEnum isNameEntryActive; // 0x00000118 length: 4
        DWORD nameEntryStartTime; // 0x0000011C length: 4
        byte unused_0x120[8]; // 0x00000120 length: 8
        int scribeAnimationFrameCopy; // 0x00000128 length: 4
        int scribeAnimationSequence; // 0x0000012C length: 4
        int scribeAnimationPhase; // 0x00000130 length: 4
        int scribeAnimationFrame; // 0x00000134 length: 4
        int scribeAnimationFrame2; // 0x00000138 length: 4
        int scribeAnimationStepTime; // 0x0000013C length: 4
        byte unused_0x140[4]; // 0x00000140 length: 4
        int popularityMessagePage; // 0x00000144 length: 4
        int popularityMessagePageCount; // 0x00000148 length: 4
        BOOLEnum isBinkVideoPlaying; // 0x0000014C length: 4
        dword section1095; // 0x00000150 length: 4
        dword newPlayerID; // 0x00000154 length: 4
        dword isMenuFading; // 0x00000158 length: 4
        dword isRightClickViewChanged; // 0x0000015C length: 4
        int xbowProducible_logic; // 0x00000160 length: 4
        int pikeProducible_logic; // 0x00000164 length: 4
        int swordProducible_logic; // 0x00000168 length: 4
        int bowProducible_logic; // 0x0000016C length: 4
        int spearProducible_logic; // 0x00000170 length: 4
        int maceProducible_logic; // 0x00000174 length: 4
        byte unused_0x178[2024]; // 0x00000178 length: 2024
        BOOLEnum cheatModeFlag; // 0x00000960 length: 4
        BOOLEnum solitaryAltUDungeon; // 0x00000964 length: 4
        BOOLEnum descriptionUseStringTable; // 0x00000968 length: 4
        dword descriptionStringTableIndex; // 0x0000096C length: 4
        // the language versions (UNICODE) keep these texts wide: the buffer's 1000 bytes hold 500 characters, and the
        // file name takes 1001 characters, with its narrow form for the map files behind it. The English versions have
        // the room for that second name as well and do not use it. The bytes behind it align the next int (the class is
        // packed)
#ifdef UNICODE
        TCHAR temporaryTextBufferOfSize1000[500]; // 0x00000970 length: 1000
        TCHAR standaloneFilename[1001]; // 0x00000D58 length: 2002
        char standaloneFilenameMultiByte[1001]; // 0x0000152A length: 1001
        byte unused_0x1913[1]; // 0x00001913 length: 1
#else
        TCHAR temporaryTextBufferOfSize1000[1000]; // 0x00000970 length: 1000
        char standaloneFilename[1001]; // 0x00000D58 length: 1001
        byte unused_0x1141[1003]; // 0x00001141 length: 1003
#endif
        int mapU4Int0; // 0x0000152C length: 4
        int mapU4Int0_2; // 0x00001530 length: 4
        int U2_mapType_singleOrMulti; // 0x00001534 length: 4
        dword mapU2MiddleBytes[5]; // 0x00001538 length: 20
        int mapU2PlayersCount; // 0x0000154C length: 4
        int mapU4Int3_balanced; // 0x00001550 length: 4
        int mapDescUseStringTable; // 0x00001554 length: 4
        int mapDescUseStringTableIndex; // 0x00001558 length: 4
        TCHAR mapDescription[1000]; // 0x0000155C length: 1000
#ifdef UNICODE
        byte unused_0x2114[1002]; // 0x00002114 length: 1002
        // the narrow file name read by readMapHeader, which converts standaloneFilenameMultiByte instead
        char standaloneFilenameOfHeader[1002]; // 0x000024FE length: 1002
#else
        byte unused_0x1944[1004]; // 0x00001944 length: 1004
#endif
        int mapType; // 0x00001D30 length: 4
        int sh1MapKeeps[5]; // 0x00001D34 length: 20
        int mapPlayerCount; // 0x00001D48 length: 4
        XYPair keepPositions[8]; // 0x00001D4C length: 64
        int savedMapBalance; // 0x00001D8C length: 4
        MapLockStateInt U3_mapLockedState; // 0x00001D90 length: 4
        MapLockStateInt savedMapLocked; // 0x00001D94 length: 4
        BOOLEnum mapLoadedForEditor; // 0x00001D98 length: 4
        int mapU3EndInt; // 0x00001D9C length: 4
        int savedMapEndInt2; // 0x00001DA0 length: 4
        int canBeginMainLoop; // 0x00001DA4 length: 4
        int twohundred; // 0x00001DA8 length: 4
        byte unused_0x1dac[4]; // 0x00001DAC length: 4
        MenuItemActionHandler* menuSwitchHandler; // 0x00001DB0 length: 4
        int numberOfAIsWithAIV; // 0x00001DB4 length: 4
        int aiIDsWithAIV[16]; // 0x00001DB8 length: 64
        int furthestSkirmishTrailMission; // 0x00001DF8 length: 4
        int skirmishTrailMonthsTakenOrChicken[50]; // 0x00001DFC length: 200
        int skirmishTrailStartDateInMonths[50]; // 0x00001EC4 length: 200
        dword skirmishTrailYearReached; // 0x00001F8C length: 4
        int skirmishTrailStartDateMonths; // 0x00001F90 length: 4
        BOOLEnum isSkirmishTrail; // 0x00001F94 length: 4
        int skirmishTrailProgress; // 0x00001F98 length: 4
        TrailTypeInt currentTrailType; // 0x00001F9C length: 4
        int furthestWarchestTrailMission; // 0x00001FA0 length: 4
        int warchestTrailMonthsTakenOrChicken[50]; // 0x00001FA4 length: 200
        int warchestTrailStartDatesInMonths[50]; // 0x0000206C length: 200
        dword warchestTrailYearReached; // 0x00002134 length: 4
        int warchestTrailStartDateMonths; // 0x00002138 length: 4
        dword field_0x213c; // 0x0000213C length: 4
        int warchestTrailProgress; // 0x00002140 length: 4
        int furthestExtremeTrailMission; // 0x00002144 length: 4
        int extremeTrailMonthsTakenOrChicken[50]; // 0x00002148 length: 200
        int extremeTrailStartDatesInMonths[50]; // 0x00002210 length: 200
        dword extremeTrailYearReached; // 0x000022D8 length: 4
        int extremeTrailStartDateMonths; // 0x000022DC length: 4
        dword field_0x22e0; // 0x000022E0 length: 4
        int extremeTrailProgress; // 0x000022E4 length: 4
        int lordIcon; // 0x000022E8 length: 4
        int lordIcons[9]; // 0x000022EC length: 36
        byte unused_0x2310[4]; // 0x00002310 length: 4
        int selectedLordType; // 0x00002314 length: 4
        int missionLordType; // 0x00002318 length: 4
        int selectedLordTypes[9]; // 0x0000231C length: 36
        dword field_0x2340; // 0x00002340 length: 4
        dword gamePausedLogical; // 0x00002344 length: 4
        int viewportFocusBeforeBarracksHotkey; // 0x00002348 length: 4
        int viewportFocusBeforeMercenaryHotkey; // 0x0000234C length: 4
        int viewportFocusBeforeGranaryHotkey; // 0x00002350 length: 4
        int viewportFocusBeforeMarketHotkey; // 0x00002354 length: 4
        int viewportFocusBeforeKeepHotkey; // 0x00002358 length: 4
        int viewportFocusBeforeArmoryHotkey; // 0x0000235C length: 4
        int viewportFocusBeforeEngineersGuildHotkey; // 0x00002360 length: 4
        int viewportFocusBeforeTunnelersGuildHotkey; // 0x00002364 length: 4
        BOOLEnum genieVoiceActive; // 0x00002368 length: 4
        uint timeSum_2; // 0x0000236C length: 4
        dword gameDuration; // 0x00002370 length: 4
        byte tacticalPowersDisplayFlag; // 0x00002374 length: 1
        byte unusedOption1; // 0x00002375 length: 1
        byte isVictoryPending; // 0x00002376 length: 1
        byte skipStoreSKMasters; // 0x00002377 length: 1
        byte altRToggleMinimapHideWildlife; // 0x00002378 length: 1
        byte unused_0x2379[3]; // 0x00002379 length: 3
        dword forty; // 0x0000237C length: 4

    private:
        GameCore(GameCore const&);
        void operator=(GameCore const&);

    public:
        GameCore();

        ~GameCore();

        void setTabToSwitchTo();

        void swapBuildMenuTab();

        void switchToMenuView(MenuViewType menuID, int delay);

        void processMenuViewSwitch();

        void updateMenuRedrawCountdown();

        BOOLEnum getAreWeInAInGameMenu();

        BOOLEnum isInBuildingTab();

        void removeJesterAndLadyUnitsInCertainMissions();

        void removeLadyAndJester();

        BOOLEnum isGameHaltingMenuOpen();

        void recomputeTrailMissionStartDates(int param_1);

        void incrementMissionProgress();

        void switchToScenarioDescriptionMenuView();

        void incrementMission();

        void exitToScenarioDescriptionMenu();

        void hideOrUnhideUI();
    };

#ifdef UNICODE
    static_assert_cpp98_obj(sizeof(GameCore) == 12088, GameCore);
#else
    static_assert_cpp98_obj(sizeof(GameCore) == 9088, GameCore);
#endif

#pragma pack(pop)

} // namespace Game
} // namespace OpenSHC
