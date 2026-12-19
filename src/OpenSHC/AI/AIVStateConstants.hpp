/**
  Game balance constants used by AIVState (AI/AIVState/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace AI {

    // aiDecideOnNewBuildings: an AI with more gold than AIVBSP_RICH_ABOVE_GOLD advances its AIV by
    // AIVBSP_RICH_STEP_INCREMENT steps at a time; one with at most AIVBSP_POOR_UP_TO_GOLD only builds every build
    // interval
    typedef enum AIVBuildSpeed {
        AIVBSP_RICH_ABOVE_GOLD = 16000,
        AIVBSP_POOR_UP_TO_GOLD = 5000,
        AIVBSP_RICH_STEP_INCREMENT = 2
    } AIVBuildSpeed;

    // aiPlaceAIVBuilding, executeDefaultCastleAIV, aiPlaceAdditionalOxtether, aiPlaceIronMine, aiPlacePitchrig,
    // aiPlaceQuarryAndOxtether, aiPlaceWoodcuttershut, findSuitableFarmLocationAndPlaceFarm: an AI does not rebuild
    // while an enemy is closer to its lord than AIVBC_ENEMY_TOO_CLOSE_DISTANCE, does not build while fewer than
    // AIVBC_MIN_FREE_BUILDING_SLOTS building slots are free, and requests AIVBC_STONE_TO_REQUEST stone for walls
    typedef enum AIVBuildConditions {
        AIVBC_ENEMY_TOO_CLOSE_DISTANCE = 120,
        AIVBC_MIN_FREE_BUILDING_SLOTS = 20,
        AIVBC_STONE_TO_REQUEST = 5
    } AIVBuildConditions;

    // aiPlaceAIVBuilding, executeDefaultCastleAIV: how many build decisions an AIV step waits after it was placed
    // (or failed) before it is checked again
    typedef enum AIVStepWait {
        AIVSW_MOAT = 50,
        AIVSW_PITCH_DITCH = 200,
        AIVSW_WALL = 20,
        AIVSW_STAIRS = 1,
        AIVSW_STAIRS_FAILED = 4,
        AIVSW_BUILDING_BUILT = 10,
        AIVSW_BUILDING_FAILED = 16
    } AIVStepWait;

    // aiPlaceWoodcuttershut, resetCountdownInHeatMap, findAppropriateGridLocationForResourceTypeBuilding,
    // findAppropriateWoodCutterGridLocation, findSuitableFarmLocationAndPlaceFarm: cooldowns (in heat map updates
    // or search attempts) after a woodcutter was placed in a heat map cell, after a building in a cell was
    // destroyed, and after a search for a resource spot found nothing
    typedef enum AIVCooldown {
        AIVCD_WOODCUTTER_PLACED = 4,
        AIVCD_BUILDING_DESTROYED = 10,
        AIVCD_FAILED_SEARCH = 5
    } AIVCooldown;

    // findAppropriateGridLocationForResourceTypeBuilding, findAppropriateWoodCutterGridLocation,
    // findSuitableFarmLocationAndPlaceFarm, findSuitableGridLocationFittingCriteria,
    // findAppropriateGridLocationForBuilding, recomputeAIAvailableGridTiles: criteria for a 5x5 heat map cell to be
    // a spot for a resource building, and how far (in cells) and through which cells the search spreads
    typedef enum AIVResourceSpot {
        AIVRS_MAX_SEARCH_DISTANCE = 40,
        AIVRS_UNUSABLE_TILES_LIMIT = 16,
        AIVRS_SPREAD_UNUSABLE_TILES_LIMIT = 15,
        AIVRS_IRON_MAX_BLOCKED_TILES = 4,
        AIVRS_WOOD_BLOCKED_TILES_BELOW = 6,
        AIVRS_OIL_TILES_MORE_THAN = 2,
        AIVRS_MIN_MARSH_TILES = 10,
        AIVRS_IRON_TILES_MORE_THAN = 6,
        AIVRS_MIN_BOULDER_TILES = 8,
        AIVRS_MIN_OASIS_SCRUB_TILES = 25,
        AIVRS_MIN_OASIS_THICK_SCRUB_TILES = 14,
        AIVRS_HEIGHT_DIFFERENCE_BELOW = 12,
        AIVRS_QUARRY_HEIGHT_DIFFERENCE_BELOW = 40
    } AIVResourceSpot;

    // findAppropriateWoodCutterGridLocation: a cell scores its trees times AIVWS_TREE_WEIGHT minus its search
    // distance times AIVWS_DISTANCE_WEIGHT, a cell used for a woodcutter recently has its score divided (or a
    // negative score multiplied) by AIVWS_RECENTLY_USED_FACTOR, and the search stops after more than
    // AIVWS_ENOUGH_FOUND cells, more than AIVWS_SOME_FOUND beyond AIVWS_SOME_FOUND_DISTANCE, or any beyond
    // AIVWS_ANY_FOUND_DISTANCE
    typedef enum AIVWoodcutterScore {
        AIVWS_TREE_WEIGHT = 5,
        AIVWS_DISTANCE_WEIGHT = 3,
        AIVWS_RECENTLY_USED_FACTOR = 2,
        AIVWS_ENOUGH_FOUND = 10,
        AIVWS_SOME_FOUND = 5,
        AIVWS_SOME_FOUND_DISTANCE = 20,
        AIVWS_ANY_FOUND_DISTANCE = 30
    } AIVWoodcutterScore;

    // recomputeHeatmaps: a heat map cell is uneven when its heights differ by more than AIVHM_UNEVEN_HEIGHT_DIFFERENCE,
    // and every grown tree counts as AIVHM_WOOD_PER_TREE wood
    typedef enum AIVHeatMap { AIVHM_UNEVEN_HEIGHT_DIFFERENCE = 12, AIVHM_WOOD_PER_TREE = 3 } AIVHeatMap;

    // applyAIV: the pause delay used when the AIV does not set one
    typedef enum AIVPause { AIVP_DEFAULT_PAUSE_DELAY = 100 } AIVPause;

} // namespace AI
} // namespace OpenSHC
