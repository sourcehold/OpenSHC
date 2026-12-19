/**
  Game balance constants used by GameCore (Game/GameCore/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Game {

    // recomputeTrailMissionStartDates: the year in which each skirmish trail starts
    typedef enum TrailStartYear {
        TRSY_SKIRMISH_TRAIL = 1100,
        TRSY_WARCHEST_TRAIL = 1130,
        TRSY_EXTREME_TRAIL = 1130
    } TrailStartYear;

    // recomputeTrailMissionStartDates: months added to the trail date for a mission the player chickened out of; the
    // mission's months taken are stored as minus this value to mark it
    typedef enum TrailChicken { TRCH_PENALTY_MONTHS = 1200 } TrailChicken;

} // namespace Game
} // namespace OpenSHC
