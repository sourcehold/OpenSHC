/**
  Game balance constants used by LandscapeState (Map/LandscapeState/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {

    // setTreeSpreadInterval: how many times growing trees seed a new tree before one ages instead, by the number of
    // living trees on the map (up to TSPI_TIER_N_TREE_LIMIT trees gives TSPI_TIER_N_SEEDINGS); more trees than the
    // last limit stops the spreading
    typedef enum TreeSpreadInterval {
        TSPI_TIER_1_TREE_LIMIT = 10,
        TSPI_TIER_1_SEEDINGS = 20,
        TSPI_TIER_2_TREE_LIMIT = 100,
        TSPI_TIER_2_SEEDINGS = 15,
        TSPI_TIER_3_TREE_LIMIT = 200,
        TSPI_TIER_3_SEEDINGS = 10,
        TSPI_TIER_4_TREE_LIMIT = 300,
        TSPI_TIER_4_SEEDINGS = 9,
        TSPI_TIER_5_TREE_LIMIT = 400,
        TSPI_TIER_5_SEEDINGS = 8,
        TSPI_TIER_6_TREE_LIMIT = 600,
        TSPI_TIER_6_SEEDINGS = 7,
        TSPI_TIER_7_TREE_LIMIT = 800,
        TSPI_TIER_7_SEEDINGS = 6,
        TSPI_TIER_8_TREE_LIMIT = 1000,
        TSPI_TIER_8_SEEDINGS = 5,
        TSPI_TIER_9_TREE_LIMIT = 1200,
        TSPI_TIER_9_SEEDINGS = 4,
        TSPI_TIER_10_TREE_LIMIT = 1400,
        TSPI_TIER_10_SEEDINGS = 3,
        TSPI_TIER_11_TREE_LIMIT = 1600,
        TSPI_TIER_11_SEEDINGS = 2,
        TSPI_TIER_12_TREE_LIMIT = 1800,
        TSPI_TIER_12_SEEDINGS = 1
    } TreeSpreadInterval;

    // updateTrees: tree growth stages advance on one tick in every TSTU_TICKS_BETWEEN_UPDATES, the one whose
    // remainder is TSTU_TICK_OFFSET (keep it below the interval)
    typedef enum TreeStageUpdate { TSTU_TICKS_BETWEEN_UPDATES = 8, TSTU_TICK_OFFSET = 4 } TreeStageUpdate;

    // ageFourFifthsOfGrowingTrees: one growing tree in TRAG_SPARED_ONE_IN is left young, the others are aged
    typedef enum TreeAging { TRAG_SPARED_ONE_IN = 5 } TreeAging;

    // setupBabyTreeLocation: a seedling is only placed on a tile at most this much higher or lower than its parent
    typedef enum TreeSeedingHeight { TSDH_MAX_HEIGHT_DIFFERENCE = 64 } TreeSeedingHeight;

    // lightUpTree: tree fires
    typedef enum TreeFire {
        // no further tree catches fire while this many trees are burning
        TRFI_MAX_BURNING_TREES = 20,
        TRFI_BURNING_COUNTDOWN = 20,
        // distance in tiles at which a burning tree sets fire around it
        TRFI_TREE_FIRE_SPREAD_DISTANCE = 2,
        TRFI_APPLE_TREE_FIRE_SPREAD_DISTANCE = 1
    } TreeFire;

    // markNearbyTreesAsCrowTargets, spawnCrowFromNearbyTree: crows flying up from trees
    typedef enum CrowTarget {
        // trees closer than this many tiles get a crow
        CRWT_TREE_RANGE = 4,
        // ticks before a tree can send up another crow: the minimum plus a random part below CRWT_COOLDOWN_RANDOM
        CRWT_COOLDOWN_MIN = 200,
        CRWT_COOLDOWN_RANDOM = 100
    } CrowTarget;

    // selectClosestAppleTree: an apple tree this many tiles away or further is not picked
    typedef enum AppleTreeSearch { APTS_MAX_DISTANCE = 30 } AppleTreeSearch;

} // namespace Map
} // namespace OpenSHC
