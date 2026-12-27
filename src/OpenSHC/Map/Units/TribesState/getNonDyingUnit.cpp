#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005239B0
        // FUNCTION: STRONGHOLDCRUSADER 0x00523630
        int TribesState::getNonDyingUnit(int tribeID)
        {
            int unitID;
            if (tribeID <= 0) {
                return 0;
            }
            int unitSelectionIndex = 0;
            int const _size = this->tribes[tribeID].size;
            do {
                if (unitSelectionIndex >= _size) {
                    return 0;
                }
                unitID = this->getUnitIDForIndexInTribe(tribeID, unitSelectionIndex);
                unitSelectionIndex++;
            } while (((DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_NORMAL)
                         || (DAT_UnitsState.units[unitID].dying != 0))
                || (DAT_UnitsState.units[unitID].antelopeBasedRngValue != 1));
            return unitID;
        }

    }
}
}
