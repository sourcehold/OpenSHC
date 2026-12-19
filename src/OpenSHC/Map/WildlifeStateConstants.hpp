/**
  Game balance constants used by WildlifeState (Map/WildlifeState/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {

    // updateWildlife: strength with which danger (units, buildings, lions) and farmland proximity spread over the grid
    // of 10x10-tile cells; a cell gets the strength minus its distance in cells, so the reach is one cell less than
    // the strength. Wild animals keep away from the danger; buildRallyPointPathForTribe walks the farmland proximity.
    typedef enum WildlifeDanger {
        WLDG_UNIT_STRENGTH = 2,
        WLDG_BUILDING_STRENGTH = 2,
        WLDG_LION_STRENGTH = 3,
        WLDG_FARM_FIELD_STRENGTH = 6
    } WildlifeDanger;

    // updateSection1034Info, floodFillZoneProximityFromCell: the castle zone that AI attack staging points keep away
    // from
    typedef enum CastleProximity {
        // passes that grow the castle extent cell by cell around castle buildings
        CPRX_EXTENT_PASSES = 20,
        // strength with which castle proximity spreads from the castle zone, as in WildlifeDanger
        CPRX_SPREAD_STRENGTH = 6,
        // proximity only spreads into cells with at most this many impassable tiles
        CPRX_MAX_IMPASSABLE_TILES = 10
    } CastleProximity;

    // isAttackStagingCandidateCell: a 10x10-tile cell next to the castle zone can be an AI attack staging point when
    // it has at most ASCL_MAX_IMPASSABLE_TILES impassable tiles, at most ASCL_MAX_TREES trees and at least
    // ASCL_MIN_MAP_TILES tiles on the map
    typedef enum AttackStagingCell {
        ASCL_MAX_IMPASSABLE_TILES = 8,
        ASCL_MAX_TREES = 4,
        ASCL_MIN_MAP_TILES = 50
    } AttackStagingCell;

    // updateNofFpoints: score of an attack staging point, (flood level from the signpost + STPS_FLOOD_LEVEL_OFFSET)
    // * STPS_FLOOD_LEVEL_WEIGHT - average height; the points are sorted by ascending score
    typedef enum StagingPointScore { STPS_FLOOD_LEVEL_OFFSET = 4, STPS_FLOOD_LEVEL_WEIGHT = 50 } StagingPointScore;

} // namespace Map
} // namespace OpenSHC
