/**
  Game balance constants used by Commands (Synchrony/Commands/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Synchrony {
    namespace Commands {

        // ClickDestroy: an erased wall tile that stands at most LOW_WALL_MAX_HEIGHT above the ground refunds its stone
        // percentage divided by LOW_WALL_REFUND_DIVISOR
        typedef enum ErasedWallRefund {
            EWRF_LOW_WALL_MAX_HEIGHT = 60,
            EWRF_LOW_WALL_REFUND_DIVISOR = 2
        } ErasedWallRefund;

        // RemoveTowerSiegeEngine: percentage of its price refunded when a tower's mangonel or ballista is removed
        typedef enum TowerEngineRemovalRefund {
            TERR_TOWER_MANGONEL_PERCENTAGE = 100,
            TERR_TOWER_BALLISTA_PERCENTAGE = 100
        } TowerEngineRemovalRefund;

        // ClickPlaceSiegeTent: ticks before a tower that just received a mangonel or ballista rescans the units on top
        // of it
        typedef enum TowerEngineScanDelay { TESD_TICKS_AFTER_ENGINE_PLACED = 100 } TowerEngineScanDelay;

    }
}
}
