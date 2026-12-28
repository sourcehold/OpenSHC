/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/State/MapAndTimeState.hpp'
*/

#pragma once

#include "OpenSHC/AI/Siege/SiegeUnitCounts.hpp"
#include "OpenSHC/Game/Market/BuySellPair.hpp"
#include "OpenSHC/Game/Signpost/SignpostLocation.hpp"
#include "OpenSHC/Game/Skirmish/AttackVector.hpp"
#include "OpenSHC/Map/Location/Point4ShortXY.hpp"
#include "OpenSHC/Map/Navigation/Algorithms/XYPair.hpp"
#include "OpenSHC/Map/Navigation/Algorithms/XYTileObject.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Game {
    namespace State {

        using OpenSHC::AI::Siege::SiegeUnitCounts;
        using OpenSHC::Game::Market::BuySellPair;
        using OpenSHC::Game::Signpost::SignpostLocation;
        using OpenSHC::Game::Skirmish::AttackVector;
        using OpenSHC::Map::Location::Point4ShortXY;
        using OpenSHC::Map::Navigation::Algorithms::XYPair;
        using OpenSHC::Map::Navigation::Algorithms::XYTileObject;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)
        // SIZE: 0x000401D0 with the original's unit limit (OPENSHC_UNIT_LIMIT_IS_ORIGINAL); the offsets below are that
        // limit's too
        typedef struct MapAndTimeState {

            int field_0x0; // 0x00000000 length: 4
            BOOLEnum singlePlayerHasKeepAndGranary; // 0x00000004 length: 4
            int field_0x8[10]; // 0x00000008 length: 40
            int field_0x30[10]; // 0x00000030 length: 40
            int playerKeepTile[10]; // 0x00000058 length: 40
            int field_0x80[10]; // 0x00000080 length: 40
            int hitsDealtToPlayerArray[9]; // 0x000000A8 length: 36
            int emenyHitArray[9]; // 0x000000CC length: 36
            char hintRevealed[8]; // 0x000000F0 length: 8
            int multiplayerUnitSameTileLinkageTimeWindow; // 0x000000F8 length: 4
            dword gameOverTime; // 0x000000FC length: 4
            int drunkenManStatus; // 0x00000100 length: 4
            undefined1 padding_0x104[144]; // 0x00000104 length: 144
            int syncedStateBase; // 0x00000194 length: 4
            int field193_0x198; // 0x00000198 length: 4
            undefined1 padding_0x19c[380]; // 0x0000019C length: 380
            int wasCathedralDestroyed; // 0x00000318 length: 4
            undefined1 padding_0x31c[8]; // 0x0000031C length: 8
            int week; // 0x00000324 length: 4
            int month; // 0x00000328 length: 4
            int year; // 0x0000032C length: 4
            undefined1 padding_0x330[8]; // 0x00000330 length: 8
            int monthChanged; // 0x00000338 length: 4
            int yearChanged; // 0x0000033C length: 4
            int weekChanged; // 0x00000340 length: 4
            int skirmishStrongWalls; // 0x00000344 length: 4
            int skirmishAlliances; // 0x00000348 length: 4
            int counterForUpdatingSeparateAreaTileMaps; // 0x0000034C length: 4
            int totalGameTicks; // 0x00000350 length: 4
            int treeSpreadCounter; // 0x00000354 length: 4
            int newOrganisms; // 0x00000358 length: 4
            int treeSpreadInterval; // 0x0000035C length: 4
            int newOrganismsValue2; // 0x00000360 length: 4
            BOOLEnum startOfDay; // 0x00000364 length: 4
            int skirmishFogOfWar; // 0x00000368 length: 4
            undefined1 padding_0x36c[436]; // 0x0000036C length: 436
            XYPair spacedSearchLocations[40]; // 0x00000520 length: 320
            int startGoods[25]; // 0x00000660 length: 100
            SiegeUnitCounts siegeInformation; // 0x000006C4 length: 80
            int startingPopularity; // 0x00000714 length: 4
            undefined1 padding_0x718[4]; // 0x00000718 length: 4
            int field1363_0x71c; // 0x0000071C length: 4
            int field1364_0x720; // 0x00000720 length: 4
            int traderStayDuration; // 0x00000724 length: 4
            int traderSpawnInterval; // 0x00000728 length: 4
            int traderTimer; // 0x0000072C length: 4
            int traderState; // 0x00000730 length: 4
            int traderVisitsPlayer; // 0x00000734 length: 4
            undefined1 padding_0x738[72]; // 0x00000738 length: 72
            BuySellPair copyOfBuyAndSalesPrice[25]; // 0x00000780 length: 200
            BuySellPair buyAndSalesPriceArray[25]; // 0x00000848 length: 200
            int unknownResouceFlagArray1[25]; // 0x00000910 length: 100
            int unknownResourceFlagArray2[25]; // 0x00000974 length: 100
            int isResourceTradeable[25]; // 0x000009D8 length: 100
            int deerCount; // 0x00000A3C length: 4
            Point4ShortXY deerSpawnLocationsXY[4]; // 0x00000A40 length: 16
            int countUpTo201; // 0x00000A50 length: 4
            undefined1 padding_0xa54[800]; // 0x00000A54 length: 800
            BOOLEnum gameOver; // 0x00000D74 length: 4
            int gameEndCountdown; // 0x00000D78 length: 4
            int euroRecruitable[7]; // 0x00000D7C length: 28
            int euroRecruitableCopy_index_0; // 0x00000D98 length: 4
            int euroRecruitableCopy_index_1_b; // 0x00000D9C length: 4
            int euroRecruitableCopy_index_2; // 0x00000DA0 length: 4
            int euroRecruitableCopy_index_3_b; // 0x00000DA4 length: 4
            int euroRecruitableCopy_index_4; // 0x00000DA8 length: 4
            int euroRecruitableCopy_index_6_a; // 0x00000DAC length: 4
            int euroRecruitableCopy_index_1_a; // 0x00000DB0 length: 4
            int euroRecruitableCopy_index_3_a_and_6_b; // 0x00000DB4 length: 4
            int euroRecruitableCopy_index_6_c; // 0x00000DB8 length: 4
            int playerTeams[9]; // 0x00000DBC length: 36
            int difficulty; // 0x00000DE0 length: 4
            short scenarioRationsSetting; // 0x00000DE4 length: 2
            short scenarioTaxesSetting; // 0x00000DE6 length: 2
            short scenarioGold; // 0x00000DE8 length: 2
            short editScenarioExtraOptions; // 0x00000DEA length: 2
            short eventCountdownRabbitInfestation; // 0x00000DEC length: 2
            short animalSpawnSlotCursor; // 0x00000DEE length: 2
            Point4ShortXY lionLocationsXY[4]; // 0x00000DF0 length: 16
            short isLadyEnabled; // 0x00000E00 length: 2
            short isJesterEnabled; // 0x00000E02 length: 2
            short playerPopulationStatistics[9][300]; // 0x00000E04 length: 5400
            int populationIndex; // 0x0000231C length: 4
            undefined1 padding_0x2320[816]; // 0x00002320 length: 816
            int signpostsMapEdgeDataCounter; // 0x00002650 length: 4
            int scenarioEventTimers[32]; // 0x00002654 length: 128
            int field3124_0x26d4[10]; // 0x000026D4 length: 40
            int field3134_0x26fc[10]; // 0x000026FC length: 40
            int field3144_0x2724[10]; // 0x00002724 length: 40
            int field3154_0x274c[10]; // 0x0000274C length: 40
            int gameEventRelatedCountdown; // 0x00002774 length: 4
            int signpostNoBuildDistance; // 0x00002778 length: 4
            int wildlifeCount; // 0x0000277C length: 4
            short rabbitSpawnXY[4][2]; // 0x00002780 length: 16
            int camelCount; // 0x00002790 length: 4
            Point4ShortXY camelSpawnXY[4]; // 0x00002794 length: 16
            int lionCount; // 0x000027A4 length: 4
            int isInvasionImminent; // 0x000027A8 length: 4
            int cageDogCount; // 0x000027AC length: 4
            int neutralKeepPlayerID; // 0x000027B0 length: 4
            short playerIsAlive[9]; // 0x000027B4 length: 18
            short field3175_0x27c6; // 0x000027C6 length: 2
            int burningTreeCount; // 0x000027C8 length: 4
            int aliveDeerCount; // 0x000027CC length: 4
            int armySizeLimit; // 0x000027D0 length: 4
            short militaryCampaignStage; // 0x000027D4 length: 2
            short militaryCampaignFlags; // 0x000027D6 length: 2
            short yearCopy; // 0x000027D8 length: 2
            short monthCopy; // 0x000027DA length: 2
            short militaryCampaignAttackTauntPlayed; // 0x000027DC length: 2
            short field3184_0x27de; // 0x000027DE length: 2
            int skirmishNoDogs; // 0x000027E0 length: 4
            int skirmishExtremeMode; // 0x000027E4 length: 4
            int skirmishExtremeMode2; // 0x000027E8 length: 4
            int skirmishNoCowThrowing; // 0x000027EC length: 4
            int skirmishNoRushTicks; // 0x000027F0 length: 4
            int skirmishNoRushTicksLeft; // 0x000027F4 length: 4
            int rawDeerCount; // 0x000027F8 length: 4
            undefined1 padding_0x27fc[252]; // 0x000027FC length: 252
            int mercRecruitable[8]; // 0x000028F8 length: 32
            int signpostIDs[16]; // 0x00002918 length: 64
            SignpostLocation signpostEntryData[16]; // 0x00002958 length: 256
            XYTileObject signpostsMapEdge[8][50]; // 0x00002A58 length: 6400
            XYPair unitMoveDestinationXYPairs[8][40]; // 0x00004358 length: 2560
            AttackVector attackVectors[9][50]; // 0x00004D58 length: 7200
            undefined1 padding_0x6978[800]; // 0x00006978 length: 800
            int playerGroupArray[9]; // 0x00006C98 length: 36
            undefined1 padding_0x6cbc[4]; // 0x00006CBC length: 4
            int playerBuildingInfoIndex[9]; // 0x00006CC0 length: 36
            int playerEnemyBuildingIDs[9][2000]; // 0x00006CE4 length: 72000
            int playerEnemyBuildingUID[9][2000]; // 0x00018624 length: 72000
            int playerEnemenyUnitUIDShortList[9][OPENSHC_NOTICED_ENEMY_UID_SLOTS]; // 0x00029F64 length: 90000
            int dayTicks; // 0x0003FEF4 length: 4
            int weekTicks; // 0x0003FEF8 length: 4
            int monthTicks; // 0x0003FEFC length: 4
            byte unused_0x3ff00[80]; // 0x0003FF00 length: 80
            int startingTroops[8][20]; // 0x0003FF50 length: 640

        } MapAndTimeState;
#pragma pack(pop)

        static_assert_cpp98_obj(!OPENSHC_UNIT_LIMIT_IS_ORIGINAL || sizeof(MapAndTimeState) == 262608, MapAndTimeState);
    } // namespace State
} // namespace Game
} // namespace OpenSHC
