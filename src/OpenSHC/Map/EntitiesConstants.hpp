/**
  Game balance constants used by the Entities functions (Map/Entities/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // UpdateFireEntity: a fire weakens to FBR_WEAKENED_STRENGTH when its burn counter reaches
        // FBR_WEAKEN_AT_BURN_COUNT and burns out once it exceeds FBR_BURN_OUT_ABOVE_BURN_COUNT; a fire on a building
        // that is still burning keeps at least FBR_BURNING_BUILDING_MIN_STRENGTH. A fire spreads to a neighbouring tile
        // only when their heights differ by less than FBR_MAX_SPREAD_HEIGHT_DIFFERENCE.
        typedef enum FireBurning {
            FBR_WEAKEN_AT_BURN_COUNT = 6,
            FBR_WEAKENED_STRENGTH = 2,
            FBR_BURN_OUT_ABOVE_BURN_COUNT = 8,
            FBR_BURNING_BUILDING_MIN_STRENGTH = 3,
            FBR_MAX_SPREAD_HEIGHT_DIFFERENCE = 25
        } FireBurning;

        // UpdateEntity_PoisonCloud: ticks a poison cloud lasts before it starts to fade
        typedef enum PoisonCloudLifetime { PCL_TICKS = 800 } PoisonCloudLifetime;

    } // namespace Entities
} // namespace Map
} // namespace OpenSHC
