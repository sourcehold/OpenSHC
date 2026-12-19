/**
  Game balance constants used by the Buildings functions (Map/Buildings/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // UpdateGranary, UpdateArmory: a storage building holding fewer goods than this clears its owner's
        // granaryIsAlmostFilledUp or isArmouryAlmostFilledUp flag
        typedef enum StorageAlmostFull { SAF_GRANARY_BELOW = 230, SAF_ARMORY_BELOW = 10 } StorageAlmostFull;

        // UpdateBatteringRamBuilding, UpdateCatapultBuilding, UpdateFireBallistaBuilding, UpdateShieldBuilding,
        // UpdateSiegeTowerBuilding, UpdateTrebutchetBuilding: building progress a siege tent needs before the engine
        // is finished. Every tick adds the number of engineers working in the tent.
        typedef enum SiegeEngineBuildTime {
            SEBT_BATTERING_RAM = 640,
            SEBT_CATAPULT = 320,
            SEBT_FIRE_BALLISTA = 320,
            SEBT_PORTABLE_SHIELD = 120,
            SEBT_SIEGE_TOWER = 1280,
            SEBT_TREBUCHET = 640
        } SiegeEngineBuildTime;

        // UpdateWheatFarm, UpdateHopsFarm: ticks between two growth steps of the farm's field
        typedef enum FarmGrowthTicks { FGT_WHEAT = 150, FGT_HOPS = 400 } FarmGrowthTicks;

        // UpdateDairyFarm: a dairy farm with fewer than DFH_MAX_COWS cows brings in a new one every
        // DFH_TICKS_PER_NEW_COW ticks; otherwise it milks one every DFH_TICKS_BETWEEN_MILKINGS ticks while no cheese is
        // waiting
        typedef enum DairyFarmHerd {
            DFH_MAX_COWS = 3,
            DFH_TICKS_PER_NEW_COW = 400,
            DFH_TICKS_BETWEEN_MILKINGS = 400
        } DairyFarmHerd;

        // UpdateStables: a stable breeds a new horse every SHB_TICKS_PER_HORSE ticks, up to SHB_MAX_HORSES
        typedef enum StablesHorseBreeding { SHB_MAX_HORSES = 4, SHB_TICKS_PER_HORSE = 550 } StablesHorseBreeding;

        // UpdateHuntersPost, UpdateIronMine, UpdateQuarry: goods one finished work cycle adds to the workplace's pile
        typedef enum WorkplaceOutput {
            WPO_HUNTERS_POST_MEAT = 1,
            WPO_IRON_MINE_IRON = 1,
            WPO_QUARRY_STONE = 1
        } WorkplaceOutput;

        // UpdateHuntersPost, UpdateIronMine, UpdateQuarry: most goods the workplace's pile can hold
        typedef enum WorkplaceStorage {
            WPS_HUNTERS_POST_MEAT = 6,
            WPS_IRON_MINE_IRON = 8,
            WPS_QUARRY_STONE = 48
        } WorkplaceStorage;

        // UpdateHuntersPost: ticks the hunter's post waits before sending out a new dog after its dog caught fire
        typedef enum HunterDogRespawn { HDR_TICKS_AFTER_BURNING = 400 } HunterDogRespawn;

        // UpdateOxTether: ticks an ox tether with a worker waits before sending out an ox, and before it may do so
        // again after its ox caught fire
        typedef enum OxTetherTiming { OTT_TICKS_BEFORE_NEW_OX = 100, OTT_TICKS_AFTER_OX_BURNED = 300 } OxTetherTiming;

        // UpdateKeepManorHouse, UpdateKeepStoneKeep, UpdateKeepStronghold: the starting gold is moved into the
        // treasury in steps every fourth tick; a step moves KSG_LARGE_STEP while more than KSG_LARGE_STEP_ABOVE gold
        // is pending, KSG_MEDIUM_STEP while more than KSG_MEDIUM_STEP_ABOVE is, and KSG_SMALL_STEP otherwise
        typedef enum KeepStartingGold {
            KSG_LARGE_STEP_ABOVE = 1000,
            KSG_LARGE_STEP = 100,
            KSG_MEDIUM_STEP_ABOVE = 100,
            KSG_MEDIUM_STEP = 10,
            KSG_SMALL_STEP = 1
        } KeepStartingGold;

        // UpdateKillingPit: ticks a sprung killing pit stays on the map before it is removed
        typedef enum KillingPitLifetime { KPL_SPRUNG_PIT_TICKS = 2000 } KillingPitLifetime;

        // UpdateOutpostBuilding: units of the owner within OPAP_RECRUIT_RADIUS tiles of a new outpost join its
        // garrison; a new garrison archer walks to a random tile up to OPAP_DESTINATION_OFFSET tiles from the outpost's
        // centre (OPAP_DESTINATION_RANGE tiles across)
        typedef enum OutpostArcherPlacement {
            OPAP_RECRUIT_RADIUS = 8,
            OPAP_DESTINATION_RANGE = 14,
            OPAP_DESTINATION_OFFSET = 7
        } OutpostArcherPlacement;

        // UpdateOutpostBuilding: the outpost waits OPW_BASE_DELAY ticks (less the reduction its earlier waves earned,
        // but at least OPW_MIN_DELAY, or OPW_MIN_DELAY_MULTIPLAYER in multiplayer) before it starts a new tribe, whose
        // first batch then spawns at once. A batch spawns every interval of the spawn table (at least
        // OPW_MIN_INTERVAL_MULTIPLAYER in multiplayer), shortened by OPW_INTERVAL_PERCENT_PER_SIZE percent per size
        // setting; the timer restarts at a random 0 to OPW_RANDOM_TIMER_START - 1. Every wave sent off shortens the
        // next delay by OPW_DELAY_REDUCTION_PER_WAVE and the interval by OPW_INTERVAL_REDUCTION_PER_WAVE ticks.
        typedef enum OutpostWave {
            OPW_BASE_DELAY = 2000,
            OPW_MIN_DELAY_MULTIPLAYER = 400,
            OPW_MIN_DELAY = 100,
            OPW_FIRST_BATCH_TIMER = 2000,
            OPW_MIN_INTERVAL_MULTIPLAYER = 50,
            OPW_INTERVAL_PERCENT_PER_SIZE = 15,
            OPW_RANDOM_TIMER_START = 40,
            OPW_DELAY_REDUCTION_PER_WAVE = 100,
            OPW_INTERVAL_REDUCTION_PER_WAVE = 4
        } OutpostWave;

        // UpdateTower1, UpdateTower4: ticks between two scans of a tower for units standing on top of it
        typedef enum TowerUnitScan { TUS_TICKS_BETWEEN_SCANS = 100 } TowerUnitScan;

    } // namespace Buildings
} // namespace Map
} // namespace OpenSHC
