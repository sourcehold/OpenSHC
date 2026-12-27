#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00536680
        // FUNCTION: STRONGHOLDCRUSADER 0x00536260
        BOOLEnum UnitsState::selectionHasMovableNonSiegeUnit()
        {
            int _currentPlayerSlotID = DAT_GameSynchronyState.currentPlayerSlotID;
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                if (this->units[DAT_CurrentUnitSlotID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].dying) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].isSelected == 0) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].owner != _currentPlayerSlotID) {
                    return FALSE;
                }
                int _unitType = this->units[DAT_CurrentUnitSlotID].unitType;
                if (_unitType < UT_S_TREBUCHET) {
                    return TRUE;
                }
                if (_unitType > UT_S_MANGONEL && _unitType != UT_S_BALLISTA) {
                    return TRUE;
                }
            }
            return FALSE;
        }

    }
}
}
