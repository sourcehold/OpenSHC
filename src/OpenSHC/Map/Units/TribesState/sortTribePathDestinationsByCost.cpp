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
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00524D40
        // FUNCTION: STRONGHOLDCRUSADER 0x00524930
        void TribesState::sortTribePathDestinationsByCost(int tribeID, int horseAndRamCount)
        {
            BOOLEnum const allAssassins = this->isTribeAllAssassins(tribeID);
            int const selectionTargetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            if (horseAndRamCount != 0) {
                DAT_PathFindingState.calculatePathKeepAndWallsGatesNotAllowed(
                    DAT_UnitsState.units[selectionTargetUnitID].x, DAT_UnitsState.units[selectionTargetUnitID].y, -1,
                    -1, 100000);
            } else if (allAssassins) {
                DAT_PathFindingState.pathFindingWithBuildingsIncluded(DAT_UnitsState.units[selectionTargetUnitID].x,
                    DAT_UnitsState.units[selectionTargetUnitID].y, -1, -1, 100000, 0);
            } else {
                DAT_PathFindingState.findLinkageBasedPathOrWalkRadius(DAT_UnitsState.units[selectionTargetUnitID].x,
                    DAT_UnitsState.units[selectionTargetUnitID].y, -1, -1, 100000, FALSE);
            }
            for (int i = 0; DAT_PathFindingState.searchQueue.destinationsArray[i].tile1 != 0; ++i) {
                if (DAT_TileMapState.WalkLayer[DAT_PathFindingState.searchQueue.destinationsArray[i].tile1]
                    == DAT_PathFindingState.searchGeneration) {
                    DAT_PathFindingState.searchQueue.destinationsArray[i].tile3OrAnotherHelper
                        = DAT_TileMapState
                              .CertainPathLayer[DAT_PathFindingState.searchQueue.destinationsArray[i].tile1];
                } else {
                    DAT_PathFindingState.searchQueue.destinationsArray[i].tile3OrAnotherHelper = 10000000;
                }
            }
            // The entries are read in place: the tests and the swap share the loaded values, only tile1 of the
            // current entry is read in the swap itself (0x524A5E).
            BOOLEnum swapped;
            do {
                // zeroed before the flag, as in the original (declared in the for, the two stores swap)
                int sortIndex = 0;
                swapped = FALSE;
                for (; DAT_PathFindingState.searchQueue.destinationsArray[sortIndex].tile1 != 0; ++sortIndex) {
                    if (DAT_PathFindingState.searchQueue.destinationsArray[sortIndex].tile2OrAHelper == 0
                        || DAT_PathFindingState.searchQueue.destinationsArray[sortIndex + 1].tile1 == 0
                        || DAT_PathFindingState.searchQueue.destinationsArray[sortIndex + 1].tile2OrAHelper == 0) {
                        break;
                    }
                    if (DAT_PathFindingState.searchQueue.destinationsArray[sortIndex].tile3OrAnotherHelper
                        > DAT_PathFindingState.searchQueue.destinationsArray[sortIndex + 1].tile3OrAnotherHelper) {
                        swapped = TRUE;
                        int const tile1 = DAT_PathFindingState.searchQueue.destinationsArray[sortIndex].tile1;
                        DAT_PathFindingState.searchQueue.destinationsArray[sortIndex].tile1
                            = DAT_PathFindingState.searchQueue.destinationsArray[sortIndex + 1].tile1;
                        DAT_PathFindingState.searchQueue.destinationsArray[sortIndex + 1].tile1 = tile1;
                        int const tile2 = DAT_PathFindingState.searchQueue.destinationsArray[sortIndex].tile2OrAHelper;
                        DAT_PathFindingState.searchQueue.destinationsArray[sortIndex].tile2OrAHelper
                            = DAT_PathFindingState.searchQueue.destinationsArray[sortIndex + 1].tile2OrAHelper;
                        DAT_PathFindingState.searchQueue.destinationsArray[sortIndex + 1].tile2OrAHelper = tile2;
                        int const cost
                            = DAT_PathFindingState.searchQueue.destinationsArray[sortIndex].tile3OrAnotherHelper;
                        DAT_PathFindingState.searchQueue.destinationsArray[sortIndex].tile3OrAnotherHelper
                            = DAT_PathFindingState.searchQueue.destinationsArray[sortIndex + 1].tile3OrAnotherHelper;
                        DAT_PathFindingState.searchQueue.destinationsArray[sortIndex + 1].tile3OrAnotherHelper = cost;
                    }
                }
            } while (swapped);
            // The read index is declared before the write index: the original zeroes the write index first
            // (0x524AB6) and tests the first entry against it.
            int i = 0;
            int outCount = 0;
            for (; DAT_PathFindingState.searchQueue.destinationsArray[i].tile1 != 0; ++i) {
                if (DAT_PathFindingState.searchQueue.destinationsArray[i].tile3OrAnotherHelper != 10000000) {
                    if (i != outCount) {
                        DAT_PathFindingState.searchQueue.destinationsArray[outCount].tile1
                            = DAT_PathFindingState.searchQueue.destinationsArray[i].tile1;
                        DAT_PathFindingState.searchQueue.destinationsArray[outCount].tile2OrAHelper
                            = DAT_PathFindingState.searchQueue.destinationsArray[i].tile2OrAHelper;
                        DAT_PathFindingState.searchQueue.destinationsArray[outCount].tile3OrAnotherHelper
                            = DAT_PathFindingState.searchQueue.destinationsArray[i].tile3OrAnotherHelper;
                    }
                    ++outCount;
                }
            }
            DAT_PathFindingState.searchQueue.destinationsArray[outCount].tile1 = 0;
        }

    }
}
}
