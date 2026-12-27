#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00523910
        // FUNCTION: STRONGHOLDCRUSADER 0x00523590
        void TribesState::updateAnimalHerdBehaviorState(int tribeID)
        {
            // A scare tick counter (0..800), not a flag: the original tests it for non-zero (> 0 loses the match)
            if (tribeID <= 0 || this->tribes[tribeID].predatorNearby != 0) {
                return;
            }
            for (int unitSelectionIndex = 0; unitSelectionIndex < this->tribes[tribeID].size;) {
                int const unitID = this->getUnitIDForIndexInTribe(tribeID, unitSelectionIndex);
                // Stepped here, right after the call (in the loop's header, the match is lost).
                ++unitSelectionIndex;
                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                    && !DAT_UnitsState.units[unitID].dying && DAT_UnitsState.units[unitID].antelopeBasedRngValue == 2) {
                    int rngBucket = DAT_UnitsState.units[unitID].fixedRng & 7;
                    if (rngBucket <= 1) {
                        DAT_UnitsState.units[unitID].antelopeBasedRngValue = 0;
                    } else if (rngBucket <= 5) {
                        DAT_UnitsState.units[unitID].antelopeBasedRngValue = 1;
                    } else {
                        DAT_UnitsState.units[unitID].antelopeBasedRngValue = 2;
                    }
                }
            }
        }

    }
}
}
