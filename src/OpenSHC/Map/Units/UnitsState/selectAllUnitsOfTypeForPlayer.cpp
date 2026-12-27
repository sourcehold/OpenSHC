#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005354D0
        // FUNCTION: STRONGHOLDCRUSADER 0x005350B0
        void UnitsState::selectAllUnitsOfTypeForPlayer(int playerID, int unitType)
        {
            this->totalUnitsInSelection = 0;
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                if (this->units[DAT_CurrentUnitSlotID].logicalState == OpenSHC::Map::Units::ULS_NORMAL
                    && !this->units[DAT_CurrentUnitSlotID].dying && !this->units[DAT_CurrentUnitSlotID].isHidden
                    && this->units[DAT_CurrentUnitSlotID].state.generic
                        != OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT
                    && this->units[DAT_CurrentUnitSlotID].unitType == unitType
                    && this->units[DAT_CurrentUnitSlotID].drawX != 0
                    && this->units[DAT_CurrentUnitSlotID].owner == playerID) {
                    this->units[DAT_CurrentUnitSlotID].isSelected = 1;
                    this->totalUnitsInSelection += 1;
                }
            }
        }

    }
}
}
