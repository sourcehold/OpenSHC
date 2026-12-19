/**
  Game balance constants used by TribesState (Map/Units/TribesState/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {

        // createAnimal: animals in a newly placed herd, before a random extra of 0-3 deer, 0-1 lions, 0-7 rabbits or
        // 0-3 camels
        typedef enum AnimalHerdStartSize {
            AHSS_DEER = 9,
            AHSS_LION = 3,
            AHSS_RABBIT = 14,
            AHSS_CAMEL = 2
        } AnimalHerdStartSize;

        // createAnimal, processDeerMoving, Tribes::UpgradeMapTribesStateTrimHerdSizes: a herd grows back towards its
        // size divided by AHSL_MIN_SIZE_DIVISOR quickly and stops growing at its size times AHSL_MAX_SIZE_MULTIPLIER
        // (lions do not grow past their start size)
        typedef enum AnimalHerdSizeLimit {
            AHSL_MIN_SIZE_DIVISOR = 2,
            AHSL_MAX_SIZE_MULTIPLIER = 2,
            // processDeerMoving (deer herds) and Tribes::UpgradeMapTribesStateTrimHerdSizes (every tribe of a loaded
            // map): a herd larger than this is trimmed to it and gets the fixed limits below
            AHSL_MAX_HERD = 30,
            AHSL_TRIMMED_MIN_SIZE = 15,
            AHSL_TRIMMED_MAX_SIZE = 60
        } AnimalHerdSizeLimit;

        // processDeerMoving, updateLionWolfTribeBehavior, updateRabbitTribeBehavior, updateCamelTribeBehavior,
        // spawnDeerLionOrRabbit: ticks between two attempts of a herd to grow by one animal; a herd below its minimum
        // size divides the interval by HGI_BELOW_MIN_SIZE_DIVISOR
        typedef enum HerdGrowthInterval {
            HGI_DEER = 100,
            HGI_LION = 500,
            HGI_RABBIT = 80,
            HGI_RABBIT_INFESTATION = 3,
            HGI_CAMEL = 1000,
            HGI_BELOW_MIN_SIZE_DIVISOR = 4
        } HerdGrowthInterval;

        // spawnDeerLionOrRabbit, trySpawnAdditionalWildlifeForTribe: a growth attempt fails when a random number
        // 0-127 is below this
        typedef enum HerdGrowthRoll {
            HGR_RABBIT_INFESTATION = 110,
            HGR_BELOW_MIN_SIZE = 25,
            HGR_DEFAULT = 100,
            HGR_CAMEL = 100
        } HerdGrowthRoll;

        // hasAvailableSpawnSlotForWildlifeOrMercs, spawnRabbitAtFirstFreeSpawnPoint, respawnDeer,
        // updateCamelTribeBehavior: how many animals the map may hold
        typedef enum WildlifeLimit {
            WLDL_ANIMALS = 160,
            // respawnDeer: no new deer herd while the map has this many deer
            WLDL_DEER = 6,
            WLDL_CAMELS = 10
        } WildlifeLimit;

        // updateCamelTribeBehavior, updateLionWolfTribeBehavior: the herd's hunger counter falls back to
        // ANH_COUNTER_RESET when it reaches ANH_COUNTER_LIMIT
        typedef enum AnimalHunger {
            ANH_COUNTER_LIMIT = 8000,
            ANH_COUNTER_RESET = 4000,
            // updateCamelTribeBehavior: while the hunger counter is at most this, camels rest only ANRT_CAMEL_EARLY
            ANH_CAMEL_EARLY_HUNGER = 100
        } AnimalHunger;

        // processDeerMoving, updateCamelTribeBehavior, updateLionWolfTribeBehavior: ticks a herd rests after arriving
        // before it looks for a new place to go
        typedef enum AnimalRestTicks {
            ANRT_DEER = 800,
            ANRT_CAMEL = 800,
            ANRT_CAMEL_EARLY = 10,
            ANRT_LION = 300
        } AnimalRestTicks;

        // processDeerMoving, updateRabbitTribeBehavior: ticks between two wanders of a herd; the shorter intervals
        // apply on marsh or where a sector has more than ANWT_ROCKY_TILES_FOR_ROUGH_TERRAIN rocky tiles. A deer herd
        // waits (ANWT_DEER_STEPS - random 0-3) * ANWT_DEER_STEP ticks otherwise.
        typedef enum AnimalWanderTicks {
            ANWT_ROCKY_TILES_FOR_ROUGH_TERRAIN = 20,
            ANWT_DEER_ROUGH_TERRAIN = 200,
            ANWT_DEER_STEPS = 4,
            ANWT_DEER_STEP = 200,
            ANWT_RABBIT_ROUGH_TERRAIN = 20,
            ANWT_RABBIT = 400
        } AnimalWanderTicks;

        // updateLionWolfTribeBehavior, updateRabbitTribeBehavior: ticks after picking a new rally point before the
        // herd walks to it
        typedef enum AnimalDepartureDelay { ANDD_LION = 150, ANDD_RABBIT = 150 } AnimalDepartureDelay;

        // processDeerMoving, updateRabbitTribeBehavior: ticks a herd stays scared after a predator came near
        typedef enum AnimalFleeTicks { ANFT_DEER = 800, ANFT_RABBIT = 3000 } AnimalFleeTicks;

        // giveTribeMoveInstruction, giveTribeAnInstruction: engineers a siege engine needs on board to be moved
        typedef enum SiegeEngineMoveCrew {
            SEMC_CATAPULT = 2,
            SEMC_FIRE_BALLISTA = 2,
            SEMC_SIEGE_TOWER = 4,
            SEMC_BATTERING_RAM = 4,
            SEMC_PORTABLE_SHIELD = 1
        } SiegeEngineMoveCrew;

        // commandUnitsToLocation: a unit this close (in tiles) to the destination is not sent there again
        typedef enum TribeCommandDistance { TCMD_ALREADY_THERE = 4 } TribeCommandDistance;

        // scatterTribeUnitsRandomly: a herd scatters only when the search around it finds at least
        // size * SCTA_TILES_PER_UNIT + SCTA_EXTRA_TILES free tiles; the animals spread from the
        // SCTA_FIRST_QUEUE_INDEX-th tile of that search on
        typedef enum ScatterArea {
            SCTA_FIRST_QUEUE_INDEX = 100,
            SCTA_TILES_PER_UNIT = 16,
            SCTA_EXTRA_TILES = 200
        } ScatterArea;

        // updateTribeCombatStanceBehavior: tribe stances and rallying (micro distances are 8 per tile)
        typedef enum TribeCombatStance {
            // an aggressive tribe attacks an enemy unit closer than this
            TCST_AGGRESSIVE_ENGAGE_MICRO_DISTANCE = 500,
            // ticks between two checks of an aggressive tribe for a building to attack
            TCST_AGGRESSIVE_CHECK_TICKS = 60,
            TCST_AGGRESSIVE_BUILDING_RANGE = 15,
            // ticks between two checks whether a rallying tribe reached its rally point
            TCST_RALLY_CHECK_TICKS = 50,
            // a rallying tribe of archers moves on only while its nearest enemy is further than this
            TCST_RALLY_RANGED_ENEMY_MICRO_DISTANCE = 432,
            // also updateTribeBehaviorBasedOnBehaviorType: the same for every other rallying tribe
            TCST_RALLY_MELEE_ENEMY_MICRO_DISTANCE = 96
        } TribeCombatStance;

        // spawnQueuedReinforcementWaves: reinforcements of campaign missions and skirmish trails
        typedef enum ReinforcementWave {
            // units in one spawned tribe; larger groups are split
            RFW_MAX_UNITS_PER_TRIBE = 9,
            // ticks between two campaign reinforcement waves
            RFW_CAMPAIGN_INTERVAL = 200,
            // ticks between two skirmish trail waves, and on an extreme trail
            RFW_TRAIL_INTERVAL = 200,
            RFW_TRAIL_INTERVAL_EXTREME = 50
        } ReinforcementWave;

        // spawnQueuedReinforcementWaves: percentage of a siege map's armies, by difficulty and by whether the player
        // is the defender (player 1) or the attacker (only outside advanced mode); difficulty 1 keeps them unchanged
        typedef enum SiegeArmyDifficultyPercentage {
            SADP_UNCHANGED = 100,
            SADP_DIFFICULTY_0_AS_DEFENDER = 67,
            SADP_DIFFICULTY_0_AS_ATTACKER = 167,
            SADP_DIFFICULTY_2_AS_DEFENDER = 133,
            SADP_DIFFICULTY_2_AS_ATTACKER = 75,
            SADP_DIFFICULTY_3_AS_DEFENDER = 167,
            SADP_DIFFICULTY_3_AS_ATTACKER = 50
        } SiegeArmyDifficultyPercentage;

    } // namespace Units
} // namespace Map
} // namespace OpenSHC
