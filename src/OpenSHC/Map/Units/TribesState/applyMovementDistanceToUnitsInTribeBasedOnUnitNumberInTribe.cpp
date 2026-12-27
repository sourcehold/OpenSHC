#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005255B0
        // FUNCTION: STRONGHOLDCRUSADER 0x005251A0
        void TribesState::applyMovementDistanceToUnitsInTribeBasedOnUnitNumberInTribe(int tribeID)
        {
            int unitSelectionIndex = 0;
            while (unitSelectionIndex < this->tribes[tribeID].size) {
                int const unitID = this->getUnitIDForIndexInTribe(tribeID, unitSelectionIndex);
                unitSelectionIndex++;
                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                    && !DAT_UnitsState.units[unitID].dying) {
                    DAT_UnitsState.units[unitID].movementDistance = DAT_UnitsState.units[unitID].idInTribe;
                }
            }
        }

    }
}
}
