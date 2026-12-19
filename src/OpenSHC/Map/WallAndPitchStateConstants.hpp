/**
  Game balance constants used by WallAndPitchState (Map/WallAndPitchState/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {

    // startBuildingDestructionConfirmation, startEntityDestructionConfirmation, startUnitDestructionConfirmation,
    // resetWallAndPitchState, resetWallPlacementInfo, placePitchDitch, confirmAndQueueDestructionCommand: deleting
    // what was just placed, within QDRF_WINDOW_TICKS and before it is damaged or used, refunds QDRF_REFUND_PERCENT of
    // its cost
    typedef enum QuickDeleteRefund { QDRF_WINDOW_TICKS = 400, QDRF_REFUND_PERCENT = 100 } QuickDeleteRefund;

    // destroyPitch: a deleted pitch ditch gives back this fraction (1 / PDRF_DIVISOR) of the pitch amount
    typedef enum PitchDitchRefund { PDRF_DIVISOR = 4 } PitchDitchRefund;

} // namespace Map
} // namespace OpenSHC
