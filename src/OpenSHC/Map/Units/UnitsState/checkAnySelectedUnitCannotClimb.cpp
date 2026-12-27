#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00536D90
        // FUNCTION: STRONGHOLDCRUSADER 0x00536970
        BOOLEnum UnitsState::checkAnySelectedUnitCannotClimb()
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
                    return FALSE;
                }
                if (this->checkUnitHasPropertyBasedOnUnitType(DAT_CurrentUnitSlotID, 1) == 0) {
                    return FALSE;
                }
            }
            return TRUE;
        }

    }
}
}
