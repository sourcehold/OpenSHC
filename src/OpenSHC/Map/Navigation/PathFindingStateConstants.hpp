/**
  Game balance constants used by PathFindingState (Map/Navigation/PathFindingState/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // findMostThreateningEnemyUnitNearby: threat of a visible enemy unit by its type; the distance in tiles plus
        // one is added, and the unit with the highest total is picked (pikemen, swordsmen, knights, assassins and
        // Arabian swordsmen count 0, other types keep the value of the unit before them)
        typedef enum EnemyUnitThreat {
            EUTH_MANGONEL_OR_BALLISTA = 40,
            EUTH_TREBUCHET = 30,
            EUTH_ENGINEER_CATAPULT_OR_FIRETHROWER = 20,
            EUTH_ARCHER_CROSSBOWMAN_OR_FIRE_BALLISTA = 12,
            EUTH_LORD_OR_SLINGER = 8,
            EUTH_SPEARMAN_LADDERMAN_SIEGE_EQUIPMENT_OR_SLAVE = 4,
            EUTH_MACEMAN_OR_MONK = 2
        } EnemyUnitThreat;

        // doMoveFromTileToTile: ticks a unit waits before moving on when fire blocks the next tile
        typedef enum FireBlockedWait { FBWT_WAIT_TICKS = 5 } FireBlockedWait;

        // updateUnitDeathHeatmapIn3SpacesAroundTile: a death adds UDHM_HEAT_BASE minus the distance (1 on the tile
        // itself) to the death heat map up to UDHM_RADIUS tiles away, on tiles still below UDHM_MAX_HEAT
        typedef enum UnitDeathHeat { UDHM_RADIUS = 3, UDHM_MAX_HEAT = 250, UDHM_HEAT_BASE = 4 } UnitDeathHeat;

        // findAccessibleWallAndNearbyFreeTile: a siege tower searches up to STWS_MAX_DISTANCE tiles for a wall more
        // than STWS_MIN_DISTANCE tiles away to dock at
        typedef enum SiegeTowerWallSearch { STWS_MAX_DISTANCE = 12, STWS_MIN_DISTANCE = 3 } SiegeTowerWallSearch;

    } // namespace Navigation
} // namespace Map
} // namespace OpenSHC
