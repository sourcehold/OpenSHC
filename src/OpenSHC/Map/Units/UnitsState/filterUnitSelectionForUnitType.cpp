#include "../UnitsState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00535620
        // FUNCTION: STRONGHOLDCRUSADER 0x00535200
        void UnitsState::filterUnitSelectionForUnitType(int unitType)
        {
            for (int unitID = 1; unitID < this->maxUnitCount; ++unitID) {
                if (this->units[unitID].isSelected && this->units[unitID].unitType != unitType) {
                    this->units[unitID].isSelected = 0;
                    this->totalUnitsInSelection -= 1;
                }
            }
        }

    }
}
}
