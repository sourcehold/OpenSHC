#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {
        // A bubble-sort pass ends at the first entry whose tile2 is 0 or whose successor has tile1 or tile2 0
        // (0x524A30..0x524A4C); unreached entries (cost 10000000) are compacted out afterwards.
        // FUNCTION: STRONGHOLDCRUSADER 0x00524930
        void TribesState::sortTribePathDestinationsByCost(int tribeIDThenSortIdx, int horseAndRamCount)
        {
            BOOLEnum const allAssassins = MACRO_CALL_MEMBER(
                OpenSHC::Map::Units::TribesState_Func::isTribeAllAssassins, this)(tribeIDThenSortIdx);
            int const selectionTargetUnitID = this->tribes[tribeIDThenSortIdx].selectionTargetUnitID;
            if (horseAndRamCount != 0) {
                MACRO_CALL_MEMBER(Navigation::PathFindingState_Func::calculatePathKeepAndWallsGatesNotAllowed,
                    DAT_PathFindingState::ptr)(DAT_UnitsState::instance.units[selectionTargetUnitID].x,
                    DAT_UnitsState::instance.units[selectionTargetUnitID].y, -1, -1, 100000);
            } else if (allAssassins != FALSE) {
                MACRO_CALL_MEMBER(Navigation::PathFindingState_Func::pathFindingWithBuildingsIncluded,
                    DAT_PathFindingState::ptr)(DAT_UnitsState::instance.units[selectionTargetUnitID].x,
                    DAT_UnitsState::instance.units[selectionTargetUnitID].y, -1, -1, 100000, 0);
            } else {
                MACRO_CALL_MEMBER(Navigation::PathFindingState_Func::findLinkageBasedPathOrWalkRadius,
                    DAT_PathFindingState::ptr)(DAT_UnitsState::instance.units[selectionTargetUnitID].x,
                    DAT_UnitsState::instance.units[selectionTargetUnitID].y, -1, -1, 100000, FALSE);
            }
            for (int i = 0; DAT_PathFindingState::instance.searchQueue.destinationsArray[i].tile1 != 0; ++i) {
                if (DAT_TileMapState::instance
                        .WalkLayer[DAT_PathFindingState::instance.searchQueue.destinationsArray[i].tile1]
                    == DAT_PathFindingState::instance.searchGeneration) {
                    DAT_PathFindingState::instance.searchQueue.destinationsArray[i].tile3OrAnotherHelper
                        = DAT_TileMapState::instance
                              .CertainPathLayer[DAT_PathFindingState::instance.searchQueue.destinationsArray[i].tile1];
                } else {
                    DAT_PathFindingState::instance.searchQueue.destinationsArray[i].tile3OrAnotherHelper = 10000000;
                }
            }
            // The entries are read in place: the tests and the swap share the loaded values, only tile1 of the
            // current entry is read in the swap itself (0x524A5E).
            int swapped;
            do {
                tribeIDThenSortIdx = 0;
                swapped = 0;
                for (; DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx].tile1 != 0;
                    ++tribeIDThenSortIdx) {
                    if (DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx].tile2OrAHelper
                            == 0
                        || DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx + 1].tile1
                            == 0
                        || DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx + 1]
                                .tile2OrAHelper
                            == 0) {
                        break;
                    }
                    if (DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx]
                            .tile3OrAnotherHelper
                        > DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx + 1]
                            .tile3OrAnotherHelper) {
                        swapped = 1;
                        int const tile1
                            = DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx].tile1;
                        DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx].tile1
                            = DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx + 1]
                                  .tile1;
                        DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx + 1].tile1
                            = tile1;
                        int const tile2
                            = DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx]
                                  .tile2OrAHelper;
                        DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx].tile2OrAHelper
                            = DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx + 1]
                                  .tile2OrAHelper;
                        DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx + 1]
                            .tile2OrAHelper = tile2;
                        int const cost
                            = DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx]
                                  .tile3OrAnotherHelper;
                        DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx]
                            .tile3OrAnotherHelper
                            = DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx + 1]
                                  .tile3OrAnotherHelper;
                        DAT_PathFindingState::instance.searchQueue.destinationsArray[tribeIDThenSortIdx + 1]
                            .tile3OrAnotherHelper = cost;
                    }
                }
            } while (swapped != 0);
            // The read index is declared before the write index: the original zeroes the write index first
            // (0x524AB6) and tests the first entry against it.
            int i = 0;
            int outCount = 0;
            for (; DAT_PathFindingState::instance.searchQueue.destinationsArray[i].tile1 != 0; ++i) {
                if (DAT_PathFindingState::instance.searchQueue.destinationsArray[i].tile3OrAnotherHelper != 10000000) {
                    if (i != outCount) {
                        DAT_PathFindingState::instance.searchQueue.destinationsArray[outCount].tile1
                            = DAT_PathFindingState::instance.searchQueue.destinationsArray[i].tile1;
                        DAT_PathFindingState::instance.searchQueue.destinationsArray[outCount].tile2OrAHelper
                            = DAT_PathFindingState::instance.searchQueue.destinationsArray[i].tile2OrAHelper;
                        DAT_PathFindingState::instance.searchQueue.destinationsArray[outCount].tile3OrAnotherHelper
                            = DAT_PathFindingState::instance.searchQueue.destinationsArray[i].tile3OrAnotherHelper;
                    }
                    ++outCount;
                }
            }
            DAT_PathFindingState::instance.searchQueue.destinationsArray[outCount].tile1 = 0;
        }

    }
}
}
