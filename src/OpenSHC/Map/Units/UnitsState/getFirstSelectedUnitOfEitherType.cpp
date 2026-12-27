#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00536710
        // FUNCTION: STRONGHOLDCRUSADER 0x005362F0
        uint UnitsState::getFirstSelectedUnitOfEitherType(int unitType_1, int unitType_2)
        {
            int _currentPlayerSlotID = DAT_GameSynchronyState.currentPlayerSlotID;
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                if (this->units[DAT_CurrentUnitSlotID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].dying) {
                    continue;
                }
                if (!this->units[DAT_CurrentUnitSlotID].isSelected) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].owner != _currentPlayerSlotID) {
                    return 0;
                }
                if (this->units[DAT_CurrentUnitSlotID].unitType == unitType_1) {
                    return DAT_CurrentUnitSlotID;
                }
                if (this->units[DAT_CurrentUnitSlotID].unitType == unitType_2) {
                    return DAT_CurrentUnitSlotID;
                }
            }
            return 0;
        }

    }
}
}
