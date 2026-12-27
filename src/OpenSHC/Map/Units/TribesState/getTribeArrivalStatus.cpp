#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // Counts the living members still walking a path (movementStatus == 2) against those that have stopped
        // (signed jl at 0x524C7A): 100 if none is walking (also when no member is alive), 50 if at least as many
        // have stopped as are walking, else 1 if some have stopped, 0 if all are walking.
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00525000
        // FUNCTION: STRONGHOLDCRUSADER 0x00524BF0
        int TribesState::getTribeArrivalStatus(int tribeID)
        {
            int const tribeSize = this->tribes[tribeID].size;
            int counts[2]; // [0] walking, [1] stopped
            counts[1] = 0;
            counts[0] = 0;
            for (int unitSelectionIndex = 0; unitSelectionIndex < tribeSize;) {
                int const unitID = this->getUnitIDForIndexInTribe(tribeID, unitSelectionIndex);
                ++unitSelectionIndex;
                if (DAT_UnitsState.units[unitID].logicalState == ULS_NORMAL
                    && DAT_UnitsState.units[unitID].dying == 0) {
                    if (DAT_UnitsState.units[unitID].movementStatus == 2) {
                        ++counts[0];
                    } else {
                        ++counts[1];
                    }
                }
            }
            if (counts[0] == 0) {
                return 100;
            }
            if (counts[1] >= counts[0]) {
                return 50;
            }
            return counts[1] != 0;
        }

    } // namespace Units
} // namespace Map
} // namespace OpenSHC
